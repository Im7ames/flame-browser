package org.flame.browser;

import android.content.Context;
import android.webkit.*;

final class BrowserTab {
    String url;
    String title = "";
    WebView view;

    BrowserTab(String url) { this.url = url; }

    WebView create(Context context, Runnable changed) {
        if (view != null) return view;
        view = new WebView(context);
        WebSettings settings = view.getSettings();
        settings.setAllowFileAccess(false);
        settings.setAllowContentAccess(false);
        settings.setJavaScriptEnabled(true);
        settings.setDomStorageEnabled(true);
        settings.setSupportZoom(true);
        settings.setBuiltInZoomControls(true);
        settings.setDisplayZoomControls(false);
        settings.setUseWideViewPort(true);
        settings.setLoadWithOverviewMode(true);
        view.setWebViewClient(new WebViewClient() {
            @Override public boolean shouldOverrideUrlLoading(WebView source, WebResourceRequest request) {
                return !Navigation.web(request.getUrl().toString());
            }
            @Override public void doUpdateVisitedHistory(WebView source, String location, boolean reload) {
                if (Navigation.web(location)) url = location;
                changed.run();
            }
        });
        view.setWebChromeClient(new WebChromeClient() {
            @Override public void onReceivedTitle(WebView source, String value) {
                title = value == null ? "" : value;
                changed.run();
            }
        });
        if (Navigation.web(url)) view.loadUrl(url);
        return view;
    }

    void dispose() {
        if (view != null) {
            view.stopLoading();
            view.destroy();
            view = null;
        }
    }
}
