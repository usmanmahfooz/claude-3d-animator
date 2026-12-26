#!/usr/bin/env python3
"""Browse all 630 upstream style recipes offline; install/extract editable C++ on demand."""
import argparse
import gzip
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
REVISION = "21d98c164488e72c8a36d21b4824247d39ea9118"
URL = "https://github.com/petergpt/cpp-3d-styles.git"
UPSTREAM = Path("skills/code-to-video-cpp")
DEFAULT_CACHE = Path(os.environ.get("ANIMATOR_STYLE_CACHE", Path.home() / ".cache" / "claude-3d-animator" / "cpp-3d-styles" / REVISION))
SPARSE_PATHS = [
    "/LICENSE",
    f"/{UPSTREAM}/scripts/styles.py",
    f"/{UPSTREAM}/library/index.sqlite",
    f"/{UPSTREAM}/library/print_study.py",
    f"/{UPSTREAM}/library/recipes/",
    f"/{UPSTREAM}/library/source/",
    f"/{UPSTREAM}/library/stills/",
    f"/{UPSTREAM}/library/second/",
]


def recipes():
    with gzip.open(ROOT / "styles-catalog" / "recipes.json.gz", "rt", encoding="utf-8") as f:
        return json.load(f)


def normalize(text):
    return " ".join(re.findall(r"\w+", text.casefold()))


def select(records, key):
    key = normalize(key)
    if key.startswith("style "):
        key = key[6:]
    if key.isdigit():
        matches = [x for x in records if x["number"] == int(key)]
    else:
        matches = [x for x in records if key in {normalize(x["style"]), normalize(x["id"]), normalize(x["title"])}]
    if len(matches) != 1:
        raise SystemExit("No unique match. Use list or find, then select a numeric upstream ID.")
    return matches[0]


def brief(x):
    return f"{x['number']:>3}  {x['style']} | {x['recipe']['family']} | {x['title']}"


def git(cwd, *args, input=None):
    return subprocess.run(["git", "-C", str(cwd), *args], input=input, text=True, check=True)


def checked(cache):
    script = cache / UPSTREAM / "scripts/styles.py"
    if not script.is_file():
        return False
    try:
        rev = subprocess.check_output(["git", "-C", str(cache), "rev-parse", "HEAD"], text=True).strip()
    except (OSError, subprocess.CalledProcessError):
        return False
    lib = cache / UPSTREAM / "library"
    return rev == REVISION and (cache / "LICENSE").is_file() and (lib / "index.sqlite").is_file() and all(
        (lib / "recipes" / f"{i}.json").is_file() for i in range(1, 631)
    )


def install(cache):
    if checked(cache):
        print(f"Already installed: {cache}")
        return
    if cache.exists() or cache.is_symlink():
        raise SystemExit(f"Cache exists but is incomplete or at the wrong revision: {cache}. Choose a new --cache directory.")
    if not shutil.which("git"):
        raise SystemExit("Install Git before using install.")
    cache.parent.mkdir(parents=True, exist_ok=True)
    # Stage next to the destination. A failed download never replaces an existing cache.
    with tempfile.TemporaryDirectory(prefix="styles-install-", dir=cache.parent) as temp:
        dest = Path(temp) / "source"
        dest.mkdir()
        git(dest, "init", "--quiet")
        git(dest, "remote", "add", "origin", URL)
        git(dest, "config", "remote.origin.promisor", "true")
        git(dest, "config", "remote.origin.partialclonefilter", "blob:none")
        git(dest, "sparse-checkout", "init", "--no-cone")
        git(dest, "sparse-checkout", "set", "--stdin", input="\n".join(SPARSE_PATHS)+"\n")
        git(dest, "fetch", "--depth=1", "--filter=blob:none", "origin", REVISION)
        git(dest, "checkout", "--detach", "FETCH_HEAD")
        if not checked(dest):
            raise SystemExit("Source installation failed validation.")
        dest.rename(cache)
    print(f"Installed 630 style source recipes at {cache}")


def search(records, terms, limit):
    query = normalize(" ".join(terms))
    words = set(query.split())
    if not query:
        raise SystemExit("Enter a visual search, such as: neon rain reflections")
    ranks = []
    for x in records:
        r = x["recipe"]
        primary = normalize(" ".join([x["style"], x["title"], r["family"], r["mood"], *r["tags"]]))
        secondary = normalize(" ".join([x.get("description", ""), r["signature"], r["form"], r["surface"], r["optics"], r["timing"]]))
        score = sum(5*(word in primary.split())+int(word in secondary.split()) for word in words)
        if query in primary:
            score += 10
        if score:
            ranks.append((-score, x["number"], x))
    return [x for _, _, x in sorted(ranks)[:limit]]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cache", type=Path, default=DEFAULT_CACHE, help="Optional external source-cache directory")
    sub = parser.add_subparsers(dest="op", required=True)
    sub.add_parser("list", help="List all 630 upstream style IDs")
    f = sub.add_parser("find", help="Find styles by name, material, light or motion")
    f.add_argument("query", nargs="+")
    f.add_argument("--limit", type=int, choices=range(1,9), default=3)
    for operation in ("show", "code", "extract"):
        p = sub.add_parser(operation)
        p.add_argument("style", help="Upstream style ID (1–630) or exact name")
        if operation == "extract":
            p.add_argument("output", type=Path)
            p.add_argument("--new-subject", action="store_true")
    sub.add_parser("install", help="Download pinned source, recipes and reference stills (no movies)")
    args = parser.parse_args()
    cache = args.cache.expanduser().absolute()
    if args.op == "install":
        install(cache)
        return
    records = recipes()
    if args.op == "list":
        print("\n".join(map(brief, records)))
    elif args.op == "find":
        if checked(cache):
            subprocess.run([sys.executable,str(cache / UPSTREAM / "scripts/styles.py"),"find",*args.query,"--limit",str(args.limit)], check=True)
        else:
            print("\n".join(map(brief, search(records,args.query,args.limit))) or "No matching styles. Try different search terms.")
    else:
        x = select(records,args.style)
        if args.op == "show":
            print(json.dumps(x,ensure_ascii=False,indent=2))
        elif args.op == "code":
            print(json.dumps({"number":x["number"],"id":x["id"],"style":x["style"],"entry":x.get("entry"),"source":x["recipe"]["source"]},ensure_ascii=False,indent=2))
        elif args.op == "extract":
            if not checked(cache):
                raise SystemExit("Run style_catalog.py install first to download the pinned source library (no videos).")
            cmd = [sys.executable,str(cache / UPSTREAM / "scripts/styles.py"),"extract",str(x["number"]),str(args.output.absolute())]
            if args.new_subject:
                cmd.append("--new-subject")
            subprocess.run(cmd,check=True)
            shutil.copyfile(cache / "LICENSE",args.output.absolute() / "LICENSE_cpp-3d-styles.txt")


if __name__ == "__main__":
    try:
        main()
    except subprocess.CalledProcessError as exc:
        raise SystemExit(f"Command failed (exit {exc.returncode}).") from None
