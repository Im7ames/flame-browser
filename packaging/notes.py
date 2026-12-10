import json
import sys
from pathlib import Path

release = json.loads(Path(sys.argv[1]).read_text(encoding="utf-8"))
urls = {
    asset["name"]: asset.get("browser_download_url") or asset["url"]
    for asset in release["assets"]
}
marker = "<!-- flame-downloads -->"
notes = (release["body"] or "").split(marker, 1)[0].rstrip()
rows = [notes, "", marker, "## Downloads", "", "| Platform | Download |", "| --- | --- |"]
for label, name in [
    ("Windows x64", "Flame.exe" if "Flame.exe" in urls else "Flame-windows.exe"),
    ("Ubuntu 24.04 x64", "Flame-ubuntu.deb"),
    ("macOS", "Flame-macos.dmg"),
    ("Android", "Flame-android.apk"),
    ("Checksums", "SHA256SUMS"),
]:
    rows.append(f"| {label} | [{name}]({urls[name]}) |")
for label, name in [("Windows portable", "Flame-windows.zip"), ("Linux archive", "Flame-linux.tar.gz")]:
    if name in urls:
        rows.append(f"| {label} | [{name}]({urls[name]}) |")
Path(sys.argv[2]).write_text("\n".join(rows) + "\n", encoding="utf-8")
