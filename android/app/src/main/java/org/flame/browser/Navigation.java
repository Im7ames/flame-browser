package org.flame.browser;

import android.net.Uri;
import android.util.Patterns;
import java.util.Locale;

final class Navigation {
    static boolean web(String url) {
        if (url == null) return false;
        Uri uri = Uri.parse(url);
        return ("https".equalsIgnoreCase(uri.getScheme()) || "http".equalsIgnoreCase(uri.getScheme()))
                && uri.getHost() != null;
    }
    static String resolve(String input) {
        String text = input.trim();
        if (web(text)) return text;
        if (Patterns.WEB_URL.matcher(text).matches() || text.toLowerCase(Locale.ROOT).matches("localhost(:[0-9]+)?(/.*)?"))
            return "https://" + text;
        return "https://duckduckgo.com/?q=" + Uri.encode(text);
    }
}
