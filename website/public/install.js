function detectDownloadPlatform(browser) {
  const platform = browser.userAgentData?.platform || browser.platform || '';
  const device = `${platform} ${browser.userAgent}`;

  if (/Android/i.test(device)) return 'android';

  // iPads can request the desktop macOS user agent.
  if (/iPhone|iPad|iPod|CrOS|Chrome OS/i.test(device) ||
      (/^Mac/i.test(platform) && browser.maxTouchPoints > 1)) return null;

  if (/Windows|\bWin(?:32|64)\b/i.test(device)) return 'windows';
  if (/macOS|Macintosh|MacIntel|MacPPC/i.test(device)) return 'macos';
  if (/Linux/i.test(device)) return 'linux';
  return null;
}

const platform = detectDownloadPlatform(navigator);
const download = platform && document.getElementById(`${platform}-download`);

if (download) {
  const install = document.getElementById('install');
  install.href = download.href;
  install.textContent = `Install for ${download.querySelector('strong').textContent}`;
}
