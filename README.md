# Flame Browser

Flame is an MIT-licensed browser for desktop and Android. The desktop client uses C++17, Qt Widgets and Qt WebEngine. Chromium handles networking, TLS, JavaScript and page layout. Empty tabs use a native placeholder and allocate their browser view on first navigation. Open tabs share a persistent browser profile. Memory usage depends on the sites you open.

The tab strip scrolls in narrow windows and Qt scales the toolbar to the display. Use the address bar to visit a URL or search DuckDuckGo. Ctrl+L selects the address, and the platform shortcuts for new tab, close tab and reload are supported.

## Build

Install CMake 3.22+, a C++17 compiler and Qt 6.4+ with WebEngineWidgets. On Ubuntu 24.04 install the qt6-webengine-dev, cmake and build-essential packages. For a Qt SDK installation use qt-cmake in place of cmake for the configure step.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
cmake --install build --config Release --prefix package
```

Windows packages launch from bin/Flame.exe, macOS packages contain Flame.app, and Ubuntu packages launch from bin/Flame and require the distribution Qt WebEngine libraries.

## Android

The native Android app uses the installed Android System WebView for rendering. It supports Android 8 and later, HTTP and HTTPS links from other apps, multiple tabs, address search, bookmarks and restoring tab URLs after restart. The tab count opens the switcher. The overflow menu contains navigation and bookmark actions.

Open the android directory in Android Studio, or install JDK 17, Android SDK 35 and Gradle 8.9 and run `gradle :app:assembleDebug` from that directory. Push builds include a debug APK. Publishing a release or running a release preview requires the repository secrets FLAME_ANDROID_KEYSTORE_BASE64, FLAME_ANDROID_STORE_PASSWORD, FLAME_ANDROID_KEY_ALIAS and FLAME_ANDROID_KEY_PASSWORD for stable APK signing.

## Source layout

The desktop window owns navigation and bookmarks, BrowserTab owns the lazy Chromium view, and Navigation resolves address-bar input. The Android activity owns the tab session and toolbar, BrowserTab configures each WebView, and Navigation resolves addresses. Android layouts and desktop styles are separate resources.

## Releases

Pushes and pull requests build desktop archives. Publishing a stable GitHub release such as v0.1.0 rebuilds its tagged commit and attaches the archives and SHA256SUMS. The Publish app release workflow supports a manual dry run. For a manual upload, run it from the existing published release tag.
