"""Three RGB test images for the image search examples in CI: red, sky and moon."""
import sys
from pathlib import Path

from PIL import Image, ImageDraw

out = Path(sys.argv[1])
out.mkdir(exist_ok=True)
Image.new("RGB", (320, 240), "red").save(out / "red.png")
sky = Image.new("RGB", (320, 240))
for y in range(240):
    t = y / 239
    ImageDraw.Draw(sky).line([(0, y), (319, y)], fill=(int(135 + 120 * t), int(206 + 49 * t), int(235 + 20 * t)))
sky.save(out / "sky.png")
moon = Image.new("RGB", (320, 240), "black")
ImageDraw.Draw(moon).ellipse([100, 60, 220, 180], fill="white")
moon.save(out / "moon.png")
