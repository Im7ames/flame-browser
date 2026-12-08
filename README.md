# Flame Browser

Flame is built on Servo 0.8.0. The same Rust engine fetches and renders pages on desktop and Android. The desktop shell provides tabs, navigation and bookmarks; the Android host uses Servo through JNI.

The Build Flame with Servo workflow builds Windows x64, macOS Apple silicon, Linux x64 and Android arm64 packages. The Android build verifies the SHA-256 digest of Servo's official precompiled engine library. Desktop builds compile the pinned engine with the Flame patch applied.

See [the engine build notes](engine/README.md) for the source revision and upstream licensing. GitHub Releases rebuild the tag and publish platform downloads and checksums. Android release builds require the permanent Flame signing secrets.
