"""Optional SVG rasterization and muxing for the C++ animator."""
from pathlib import Path
import argparse, os, shutil, subprocess as sp, tempfile, multiprocessing as mp
import sys
ROOT=Path(__file__).resolve().parent
try:
    import resvg_py
except ModuleNotFoundError:
    if sys.platform != "win32" or sys.version_info[:2] != (3,11) or sys.maxsize < 2**32:
        raise SystemExit("Install the renderer using python -m pip install resvg-py==0.6.0")
    sys.path.insert(0,str(ROOT.parent/"Windows"))
    import resvg_py
def raster(job):
    f,w=job
    return resvg_py.svg_to_bytes(svg_path=str(f),width=w,skip_system_fonts=True)
def render():
    ap=argparse.ArgumentParser()
    ap.add_argument("action",choices=['film','walk','run','wave','reach','wait','chase','idle','side','back','backwalk','backrun','sheet','track','journey','flow','startwalk','cruisewalk','walktorun','cruiserun','runtowalk','walktostop','sequence','runfront','runrear','runleft','runright','views'])
    ap.add_argument("output",type=Path)
    ap.add_argument("--voice",type=Path)
    ap.add_argument("--fps",type=int,default=60)
    ap.add_argument("--width",type=int,default=None)
    ap.add_argument("--jobs",type=int,default=5)
    ap.add_argument("--left",action='store_true')
    ap.add_argument("--png",action='store_true')
    ap.add_argument("--actions",nargs="+",help="For sequence, list Flow clips in playback order.")
    ap.add_argument("--motion-csv",type=Path,help="Save horizontal motion at a reference width of 720 pixels.")
    a=ap.parse_args()
    if bool(a.actions)!=(a.action=="sequence"):ap.error("Supply --actions with sequence only.")
    if a.motion_csv and a.motion_csv.exists():ap.error("Choose a fresh CSV path.")
    if a.output.exists(): ap.error("Choose a new output path.")
    motion=a.action in ("flow","startwalk","cruisewalk","walktorun","cruiserun","runtowalk","walktostop","sequence")
    if a.motion_csv and not motion:ap.error("CSV export is available for Flow actions and sequence.")
    if motion and a.voice: ap.error("The movement clips have fixed timing. Add sound in your editor.")
    sheet=a.action in ("sheet","track","journey","views")
    film=a.action in ("sheet","film","track","journey","views")
    if a.width is None: a.width=1920 if sheet else 1080
    if sheet and (a.left or a.voice): ap.error("The landscape demos are silent and have fixed directions.")
    story=a.action in ("film","chase")
    if a.width%(32 if sheet else 18) or a.width<18: ap.error("Use a width divisible by 32 for landscape, or 18 for vertical video.")
    if not a.png and a.output.suffix.lower()!=('.mp4' if film else '.mov'): ap.error('Use MP4 for film or MOV for cutouts.')
    with tempfile.TemporaryDirectory() as tmp:
        folder=Path(tmp)
        exe=ROOT/('animate.exe' if os.name=='nt' else 'animate')
        sound=a.voice or (ROOT/'Vivian.wav' if story else None)
        pcm=folder/'voice.raw'
        if sound:
            sp.run(['ffmpeg','-loglevel','error','-i',sound,'-vn','-f','s16le','-ac','1','-ar','16000',pcm],check=True)
        if sheet:
            sp.run([ROOT/(("track" if a.action in ("journey","views") else a.action)+(".exe" if os.name=="nt" else "")),folder,str(a.fps),a.action],check=True)
        else:
            sp.run([exe,folder,a.action,str(a.fps),pcm if sound else '-',str(int(a.left)),*(a.actions or [])],check=True)
            if a.motion_csv:shutil.copyfile(folder/"travel.csv",a.motion_csv)
        files=sorted(folder.glob('*.svg'))
        if a.action=="film" and not a.voice:sound=ROOT/'Mix.wav'
        cmd=['ffmpeg','-loglevel','error','-n','-f','image2pipe','-framerate',str(a.fps),'-c:v','png','-i','pipe:0']
        if sound:cmd+=['-i',sound,'-map','0:v','-map','1:a:0','-c:a','aac','-b:a','192k']
        if film:cmd+=['-c:v','libx264','-threads','5','-preset','veryfast','-crf','15','-pix_fmt','yuv420p','-movflags','+faststart']
        else:cmd+=['-c:v','qtrle','-pix_fmt','argb']
        with mp.Pool(a.jobs) as pool:
            frames=pool.imap(raster,((f,a.width) for f in files))
            if a.png:
                a.output.mkdir(parents=True)
                for f,b in zip(files,frames):(a.output/f.with_suffix('.png').name).write_bytes(b)
                return
            with sp.Popen(cmd+[a.output],stdin=sp.PIPE) as proc:
                for i,b in enumerate(frames):
                    proc.stdin.write(b)
                    if i%90==0: print(i,len(files),flush=True)
                proc.stdin.close()
                if proc.wait(): raise RuntimeError('Encoding failed')
if __name__=='__main__':render()


