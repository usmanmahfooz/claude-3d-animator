"""Original music written in code (no samples) + narrator mixed on top with ducking.

Usage:
  python score.py --dur 21.5 --vo vo.wav --out mix.wav [--accents 10.0,10.8,11.6,12.6]
                  [--beat-on 10.0] [--bpm 73] [--lift 7.0] [--land 16.2] [--music-db -8]

--accents  times (s) that get a chord stab (e.g. each word of "Camera. Light. Motion. Sound.")
--beat-on  a time the beat grid should land on (defaults to the first accent)
--lift     time the full groove comes in; --land  time of the warm landing chord (call to action)
Writes mix.wav (voice + music) and music.wav (music only). Needs numpy + soundfile.
Prints voice vs music levels per second so you can check the narrator stays on top.
"""
import argparse, numpy as np, soundfile as sf
ap = argparse.ArgumentParser()
ap.add_argument('--dur', type=float, required=True); ap.add_argument('--vo', required=True); ap.add_argument('--out', default='mix.wav')
ap.add_argument('--accents', default=''); ap.add_argument('--beat-on', type=float); ap.add_argument('--bpm', type=float, default=73.2)
ap.add_argument('--lift', type=float, default=None); ap.add_argument('--land', type=float, default=None); ap.add_argument('--music-db', type=float, default=-8)
a = ap.parse_args()
SR = 48000; D = a.dur; N = int(D * SR); t = np.arange(N) / SR
f = lambda n: 440 * 2 ** ((n - 69) / 12)
ACC = [float(x) for x in a.accents.split(',') if x.strip()]
BEAT = 60 / a.bpm; ref = a.beat_on if a.beat_on is not None else (ACC[0] if ACC else 0.0)
OFF = ref - np.floor(ref / BEAT) * BEAT; BAR = 4 * BEAT
LIFT = a.lift if a.lift is not None else D * .33; LAND = a.land if a.land is not None else D * .75
PROG = [[53, 57, 60, 64], [57, 60, 64, 67], [50, 53, 57, 60, 64], [46, 50, 53, 57]]   # Fmaj7 Am7 Dm9 Bbmaj7
L = np.zeros(N); R = np.zeros(N)
def add(sig, at, g, pan=.5):
    i = int(max(0, at) * SR)
    if i >= N: return
    s = sig[:N - i] * g; L[i:i + len(s)] += s * np.sqrt(1 - pan); R[i:i + len(s)] += s * np.sqrt(pan)
def epiano(n, dur, bright=1.):
    d = np.arange(int(dur * SR)) / SR
    s = np.sin(2*np.pi*f(n)*d) + .35*bright*np.sin(4*np.pi*f(n)*d)*np.exp(-d*3) + .12*bright*np.sin(2*np.pi*f(n)*3.01*d)*np.exp(-d*6)
    return s * np.exp(-d * 1.6) * np.clip(d / .004, 0, 1) * (1 + .12 * np.sin(2*np.pi*4.5*d))
def pad(n, dur):
    d = np.arange(int(dur * SR)) / SR; s = np.zeros(len(d))
    for det in (-.07, .07):
        for h in range(1, 6): s += np.sin(2*np.pi*f(n+det)*h*d + h) / h**1.4
    return s * np.clip(d / 1.2, 0, 1) * np.clip((dur - d) / 1.2, 0, 1)
def bass(n, dur):
    d = np.arange(int(dur * SR)) / SR
    return (np.sin(2*np.pi*f(n)*d) + .2*np.sin(4*np.pi*f(n)*d)) * np.clip(d/.01, 0, 1) * np.exp(-d * 1.8)
def tick(dur):
    d = np.arange(int(dur * SR)) / SR; n = np.diff(np.concatenate([[0], np.random.default_rng(len(d)).standard_normal(len(d))]))
    return n * np.exp(-d * 90)
chord_at = lambda x: PROG[int((x - OFF) // BAR) % 4]
env = lambda pts: np.interp(t, *np.array(pts).T)
g_keys = env([(0, .55), (LIFT - .3, .4), (LIFT, .8), (D, .6)])
g_hat = env([(0, 0), (LIFT, 0), (LIFT + .2, .6), (LAND - .2, .9), (LAND, .3), (D, 0)])
g_bass = env([(0, .5), (LIFT - .3, .25), (LIFT, .9), (D, .5)])
x = OFF - BAR
while x < D:
    for j, n in enumerate(chord_at(x + .01)): add(pad(n - 12 if j == 0 else n, BAR + 1.2), x - .3, .018, .3 + .4 * (j % 2))
    x += BAR
x = OFF; i = 0; patt = [0, 2, 1, 3, 2, 1, 3, 2]
while x < D - .3:
    ch = chord_at(x); gi = g_keys[min(N - 1, int(x * SR))] * (1 if i % 2 == 0 else .7)
    add(epiano(ch[patt[i % 8] % len(ch)] + 12, 1.2, .8), x, .10 * gi, .35 + .3 * (i % 2)); x += BEAT / 2; i += 1
x = OFF; i = 0
while x < D - .3:
    if i % 2 == 0: add(bass(chord_at(x)[0] - 24, 1.4), x, .30 * g_bass[min(N - 1, int(x * SR))])
    x += BEAT; i += 1
x = OFF; i = 0
while x < D:
    gh = g_hat[min(N - 1, int(x * SR))]
    if gh > .01: add(tick(.06 if i % 4 == 2 else .03), x, .018 * gh * (1 if i % 4 == 2 else .45), .6)
    x += BEAT / 4; i += 1
for k, at in enumerate(ACC):
    up = [0, 2, 4, 7, 9, 12][k % 6]
    for j, n in enumerate([53, 57, 60, 65]): add(epiano(n + up + 12, 1.6, 1.0), at - .02, .07, .3 + .13 * j)
    add(bass(29 + up, 1.2), at - .02, .25)
for j, n in enumerate([41, 53, 57, 60, 64, 69]): add(pad(n, min(4.6, D - LAND + .5)), LAND, .03, .25 + .1 * j)
mus = np.stack([L, R], 1) * env([(0, 0), (.12, 1), (D - 1.6, 1), (D, 0)])[:, None]
mus /= np.abs(mus).max() + 1e-9
# narrator on top: duck the music about 10 dB under speech
vo, sr = sf.read(a.vo); vo = vo if vo.ndim == 1 else vo.mean(1)
v = np.interp(np.arange(N) * sr / SR, np.arange(len(vo)), vo, right=0); v = v / (np.abs(v).max() + 1e-9) * .9
e = np.abs(v); k = int(.1 * SR); c = np.concatenate([[0], np.cumsum(e)]); idx = np.arange(N)
e = (c[np.minimum(idx + k, N)] - c[np.maximum(idx - k, 0)]) / (2 * k)
sp = np.clip(e / .03, 0, 1)[::240]; hold = 0; out = np.zeros_like(sp)
for j, val in enumerate(sp): hold = max(val, hold * .955); out[j] = hold
duck = 1 - .68 * np.interp(idx, np.arange(len(out)) * 240, out)
music = mus * 10 ** (a.music_db / 20) * duck[:, None]
mix = np.stack([v, v], 1) + music; mix = mix / (np.abs(mix).max() + 1e-9) * .89
sf.write(a.out, mix, SR); sf.write('music.wav', mus * .89, SR)
db = lambda s: 20 * np.log10(np.sqrt(np.mean(s ** 2)) + 1e-9)
print('second  voice  music  (keep music >= 10 dB under the voice)')
for s0 in range(int(D)):
    sl = slice(s0 * SR, (s0 + 1) * SR); print(f'{s0:5d}  {db(v[sl]):6.1f} {db(music[sl, 0]):6.1f}')
print('wrote', a.out, 'and music.wav')
