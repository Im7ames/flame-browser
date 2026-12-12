"""Create Flame's platform assets in a checked-out Servo source tree."""

import base64
import io
import shutil
import sys
from pathlib import Path

from PIL import Image, ImageChops

project = Path(__file__).resolve().parent.parent
servo = Path(sys.argv[1])
resources = servo / "resources"
android = servo / "support/android/apk/servoapp/src/main"

desktop = servo / "ports/servoshell/desktop"
font = project / "engine/assets/GoogleSans.ttf"
shutil.copyfile(font, desktop / "GoogleSans.ttf")
(android / "res/font").mkdir(exist_ok=True)
shutil.copyfile(font, android / "res/font/google_sans.ttf")
font_license = project / "engine/assets/LICENSE-google-sans.txt"
shutil.copyfile(font_license, resources / font_license.name)
(android / "assets").mkdir(exist_ok=True)
shutil.copyfile(font_license, android / "assets" / font_license.name)
shutil.copyfile(project / "engine/FlameTheme.kt", android / "java/org/servo/servoshell/FlameTheme.kt")
shutil.copyfile(project / "engine/flame_update.rs", desktop / "flame_update.rs")
shutil.copyfile(project / "engine/assets/fa-solid-900.ttf", desktop / "fa-solid-900.ttf")
shutil.copyfile(project / "engine/assets/LICENSE-font-awesome.txt", resources / "LICENSE-font-awesome.txt")
(resources / "resource_protocol/flame-settings.html").write_text(
    '<!doctype html><meta name="color-scheme" content="light dark"><title>Settings</title>', encoding="utf-8"
)

shutil.copyfile(project / "engine/FlameUpdate.kt", android / "java/org/servo/servoshell/FlameUpdate.kt")
(android / "res/xml").mkdir(exist_ok=True)
(android / "res/xml/flame_update_paths.xml").write_text(
    '<paths><cache-path name="flame" path="updates/"/></paths>', encoding="utf-8"
)

with Image.open(project / "brand/logo.png") as source:
    logo = source.convert("RGBA")

# The supplied flat red logo is composited against pure white. Recover
# coverage from the red/green difference so antialiased edges stay smooth.
if logo.getchannel("A").getextrema() == (255, 255):
    contrast = ImageChops.subtract(logo.getchannel("R"), logo.getchannel("G"))
    peak = contrast.getextrema()[1]
    if not peak:
        raise ValueError("Expected a red Flame logo")
    logo = Image.new("RGBA", logo.size, (255, 255 - peak, 255 - peak))
    logo.putalpha(contrast.point([min(255, round(i * 255 / peak)) for i in range(256)]))

# Keep the whole source silhouette and reserve padding for launcher masks.
def square_icon(size, padding=0):
    image = logo.copy()
    image.thumbnail((size - 2 * padding, size - 2 * padding), Image.Resampling.LANCZOS)
    result = Image.new("RGBA", (size, size))
    result.alpha_composite(image, ((size - image.width) // 2, (size - image.height) // 2))
    return result


square_icon(64).save(resources / "servo_64.png")
square_icon(1024).save(resources / "servo_1024.png")
square_icon(1024).save(resources / "servo.icns")
square_icon(256).save(
    resources / "servo.ico", sizes=[(n, n) for n in (16, 24, 32, 48, 64, 128, 256)]
)
for density, size in (("mdpi", 48), ("hdpi", 72), ("xhdpi", 96), ("xxhdpi", 144), ("xxxhdpi", 192)):
    icons = android / "res" / f"mipmap-{density}"
    icons.mkdir(parents=True, exist_ok=True)
    square_icon(size, size // 8).save(icons / "flame.png")

favicon = io.BytesIO()
square_icon(32).save(favicon, format="PNG")
encoded = base64.b64encode(favicon.getvalue()).decode("ascii")
start_page = (project / "engine/start.html").read_text(encoding="utf-8")
web_font = base64.b64encode((project / "engine/assets/google-sans-start.ttf").read_bytes()).decode("ascii")
start_page = start_page.replace("assets/google-sans-start.ttf", "data:font/ttf;base64," + web_font)
start_page = start_page.replace(
    "<title>New Tab</title>",
    f'<title>New Tab</title>\n  <link rel="icon" href="data:image/png;base64,{encoded}">',
    1,
)
(resources / "resource_protocol/newtab.html").write_text(start_page, encoding="utf-8")
assets = android / "assets"
assets.mkdir(exist_ok=True)
(assets / "flame-start.html").write_text(start_page, encoding="utf-8")
