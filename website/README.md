# Flame website

The site is plain HTML, CSS and JavaScript in `public/`. Keep `public/logo.png` in sync with `../brand/logo.png` when the brand logo changes.

Open `public/index.html` to preview locally. To deploy to Cloudflare Workers from this directory, sign in to the intended Cloudflare account and run:

```sh
npx wrangler deploy
```

Wrangler prints the deployed URL. The hero detects Windows, macOS, Linux and Android and points to the corresponding asset in the latest stable GitHub release. The release asset names are shared with the download list in `public/index.html`.
