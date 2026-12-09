# Flame website

The site is plain HTML, CSS and JavaScript in `public/`. Keep `public/logo.png` in sync with `../brand/logo.png` when the brand logo changes.

Open `public/index.html` to preview locally.

In Cloudflare Pages, connect the GitHub repository and use these settings for the production deployment.

| Setting | Value |
| --- | --- |
| Production branch | `main` |
| Framework preset | None |
| Root directory | `website` |
| Build command | Leave blank |
| Build output directory | `public` |

Pages serves the files in `public/` directly. The hero detects Windows, macOS, Linux and Android and points to the corresponding asset in the latest stable GitHub release. The release asset names are shared with the download list in `public/index.html`.
