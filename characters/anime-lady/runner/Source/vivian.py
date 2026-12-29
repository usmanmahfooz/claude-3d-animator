"""Render new English lines with the installed Qwen3-TTS Vivian preset."""
from pathlib import Path
import argparse, os, tempfile
ap=argparse.ArgumentParser()
ap.add_argument('text')
ap.add_argument('output',type=Path)
ap.add_argument('--style',default='English, clear and warm with a gentle animated delivery.')
ap.add_argument('--model',type=Path,default=Path('D:/new/work/qwentts/models/Qwen3-TTS-12Hz-1.7B-CustomVoice'))
ap.add_argument('--stream-weights',action='store_true',help='Read the trusted local model one tensor at a time on low-memory Windows systems')
args=ap.parse_args()
if args.output.exists():ap.error('Choose a new filename.')
if not args.model.is_dir():ap.error('Local CustomVoice model not found.')
os.environ.update(HF_HUB_OFFLINE='1',NUMBA_DISABLE_JIT='1',OMP_NUM_THREADS='2')
cache=tempfile.TemporaryDirectory()
os.environ.update(NUMBA_CACHE_DIR=cache.name,CUDA_CACHE_PATH=cache.name)
import torch,soundfile as sf
from qwen_tts import Qwen3TTSModel
if args.stream_weights:
    import transformers.modeling_utils as mu
    from low_memory import Reader
    mu.safe_open=Reader
torch.manual_seed(7)
model=Qwen3TTSModel.from_pretrained(str(args.model),device_map='cuda:0',dtype=torch.bfloat16,attn_implementation='sdpa')
w,sr=model.generate_custom_voice(text=args.text,speaker='Vivian',language='English',instruct=args.style,max_new_tokens=480)
sf.write(str(args.output),w[0],sr)
print(args.output,len(w[0])/sr,'seconds')
