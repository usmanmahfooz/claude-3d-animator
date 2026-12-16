#!/usr/bin/env bash
# build.sh <file.cpp> [out]  - compile a scene with the flags every example uses
set -e
src=$1; out=${2:-${src%.cpp}}
case "$(uname -s)" in MINGW*|MSYS*|CYGWIN*) out=$out.exe; static=-static;; *) static=;; esac
g++ -std=c++20 -O3 -fno-math-errno $static "$src" -o "$out"
echo "built $out"
