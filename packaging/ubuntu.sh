#!/usr/bin/env bash
set -euo pipefail

archive=$1
version=$2
output=$3
root=$(mktemp -d)
trap 'rm -rf "$root"' EXIT
install -d "$root/DEBIAN" "$root/opt/flame" "$root/usr/bin" "$root/usr/share/applications"
tar -xzf "$archive" --strip-components=1 --no-same-owner -C "$root/opt/flame"
test -x "$root/opt/flame/servoshell"
ln -s /opt/flame/servoshell "$root/usr/bin/flame"
cat > "$root/usr/share/applications/org.flame.browser.desktop" <<'EOF'
[Desktop Entry]
Name=Flame
Exec=flame %u
Icon=/opt/flame/resources/servo_64.png
Type=Application
Categories=Network;WebBrowser;
MimeType=x-scheme-handler/http;x-scheme-handler/https;text/html;
EOF
cat > "$root/DEBIAN/control" <<EOF
Package: flame-browser
Version: ${version#v}
Architecture: amd64
Maintainer: Flame Browser <https://github.com/Im7ames/flame-browser>
Depends: curl, pkexec, libc6, libgcc-s1, libstdc++6, libglib2.0-0t64, libgtk-3-0t64, libegl1, libgl1, libx11-6, libxcb1, libxkbcommon0, libudev1, libgstreamer1.0-0, libgstreamer-plugins-base1.0-0
Recommends: gstreamer1.0-plugins-good
Description: Flame web browser powered by Servo
EOF
chmod 755 "$root"
dpkg-deb --root-owner-group --build "$root" "$output"
dpkg-deb --info "$output"
