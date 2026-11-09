"""Paint one image with Draw Things' HTTP API (Settings > API Server, HTTP, port 7860).

Uses whatever model and LoRA are chosen in Draw Things; the request sets the
strength, steps, guidance, seed and size. For Qwen Image Edit 2511 with the
4-step Lightning LoRA: strength 1, 4 steps, guidance 1.

    python3 -I drawthings.py in.png out.png prompt.txt [seed] [size or WxH]
"""
import base64, json, sys, time, urllib.request

src, out, prompt_file = sys.argv[1:4]
seed = int(sys.argv[4]) if len(sys.argv) > 4 else 1987
size = sys.argv[5] if len(sys.argv) > 5 else "512"
width, height = (int(n) for n in (size.split("x") if "x" in size else (size, size)))
prompt = open(prompt_file).read().strip()
body = {"prompt": prompt, "init_images": [base64.b64encode(open(src, "rb").read()).decode()],
        "denoising_strength": 1.0, "steps": 4, "cfg_scale": 1, "seed": seed,
        "width": width, "height": height}
t = time.time()
req = urllib.request.Request("http://localhost:7860/sdapi/v1/img2img", json.dumps(body).encode(),
                             {"Content-Type": "application/json"})
r = json.load(urllib.request.urlopen(req, timeout=3600))
open(out, "wb").write(base64.b64decode(r["images"][0]))
print(out, round(time.time() - t), "s")
