# Servo browser port

This port builds Flame on Servo 0.8.0. The pinned engine and servoshell supply layout, networking, JavaScript integration, desktop tabs and platform surfaces. The downstream patch adds Flame identity and desktop bookmarks. On Android the native Rust renderer uses Servo's Kotlin platform host. This port does not use Qt WebEngine or Android System WebView.

To reproduce the CI source tree, clone https://github.com/servo/servo into engine/source, check out 4e136d8ef31b7c4748fbfac606ca463f3efd7537, then run git apply ../flame.patch from that checkout. Follow Servo's platform bootstrap and build commands in the Build Flame workflow. Servo and modifications to its source files retain their upstream MPL-2.0 licensing.

From Flame's repository root, run `uv run --no-project --with Pillow==12.2.0 python engine/prepare_assets.py engine/source` after applying the patch. It derives the platform icons and favicon from `brand/logo.png` and installs `engine/start.html` for desktop and Android. The page opens on new desktop tabs and when the Android app launches without an incoming link.

Desktop window controls live in the tab strip. Launch with `--native-titlebar` to use your operating system's window frame.

The port uses its own bookmark storage. Android bookmark and tab restoration parity and device testing are pending.
