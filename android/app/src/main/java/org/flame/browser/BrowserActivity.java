package org.flame.browser;

import android.app.*;
import android.os.*;
import android.view.*;
import android.view.inputmethod.*;
import android.widget.*;
import java.util.*;
import org.json.*;

public final class BrowserActivity extends Activity {
    private final ArrayList<BrowserTab> tabs = new ArrayList<>();
    private int selected;
    private EditText address;
    private Button counter;
    private FrameLayout content;
    private BrowserTab tab() { return tabs.get(selected); }

    @Override public void onCreate(Bundle state) {
        super.onCreate(state);
        setContentView(R.layout.browser);
        View root = findViewById(android.R.id.content);
        if (Build.VERSION.SDK_INT >= 35) root.setOnApplyWindowInsetsListener((v, insets) -> {
            android.graphics.Insets bars = insets.getInsets(WindowInsets.Type.systemBars()
                    | WindowInsets.Type.displayCutout() | WindowInsets.Type.ime());
            v.setPadding(bars.left, bars.top, bars.right, bars.bottom);
            return WindowInsets.CONSUMED;
        });
        address = findViewById(R.id.address);
        content = findViewById(R.id.content);
        counter = findViewById(R.id.tabs);
        counter.setOnClickListener(v -> showTabs());
        findViewById(R.id.menu).setOnClickListener(this::showMenu);
        address.setOnEditorActionListener((v, action, event) -> {
            if (action != EditorInfo.IME_ACTION_GO && (event == null
                    || event.getKeyCode() != KeyEvent.KEYCODE_ENTER || event.getAction() != KeyEvent.ACTION_DOWN)) return false;
            String value = address.getText().toString().trim();
            if (!value.isEmpty()) {
                ((InputMethodManager)getSystemService(INPUT_METHOD_SERVICE)).hideSoftInputFromWindow(v.getWindowToken(), 0);
                navigate(Navigation.resolve(value));
            }
            return true;
        });
        try {
            JSONArray urls = new JSONArray(getPreferences(0).getString("session", "[]"));
            for (int i = 0; i < urls.length(); i++) tabs.add(new BrowserTab(urls.optString(i)));
        } catch (JSONException ignored) { }
        selected = Math.max(0, Math.min(tabs.size() - 1, getPreferences(0).getInt("selected", 0)));
        if (state == null && Navigation.web(getIntent().getDataString())) add(getIntent().getDataString());
        else if (tabs.isEmpty()) add("");
        else display();
    }

    private void add(String url) {
        tabs.add(new BrowserTab(url));
        selected = tabs.size() - 1;
        display();
    }

    private void display() {
        content.removeAllViews();
        address.clearFocus();
        BrowserTab current = tab();
        if (current.url.isEmpty() && current.view == null) {
            TextView home = new TextView(this);
            home.setGravity(Gravity.CENTER);
            home.setTextSize(36);
            home.setText("Flame");
            content.addView(home);
        } else {
            content.addView(current.create(this, () -> { if (tab() == current) refresh(); }));
        }
        for (BrowserTab item : tabs) {
            if (item.view == null) continue;
            if (item == current) item.view.onResume();
            else item.view.onPause();
        }
        refresh();
    }
    private void refresh() {
        if (!address.hasFocus()) address.setText(tab().url);
        counter.setText(String.valueOf(tabs.size()));
    }
    private void navigate(String url) {
        if (!Navigation.web(url)) return;
        BrowserTab current = tab();
        current.url = url;
        if (current.view != null) current.view.loadUrl(url);
        display();
    }
    private void showTabs() {
        String[] labels = new String[tabs.size()];
        for (int i = 0; i < labels.length; i++) {
            BrowserTab item = tabs.get(i);
            labels[i] = !item.title.isEmpty() ? item.title : item.url.isEmpty() ? "New tab" : item.url;
        }
        new AlertDialog.Builder(this).setTitle("Tabs")
            .setSingleChoiceItems(labels, selected, (dialog, i) -> { selected = i; dialog.dismiss(); display(); })
            .setPositiveButton("New tab", (dialog, i) -> add(""))
            .setNeutralButton("Close current", (dialog, i) -> close()).show();
    }
    private void close() {
        content.removeAllViews();
        tabs.remove(selected).dispose();
        selected = Math.min(selected, tabs.size() - 1);
        if (tabs.isEmpty()) add("");
        else display();
    }
    private TreeSet<String> bookmarks() {
        return new TreeSet<>(getPreferences(0).getStringSet("bookmarks", Collections.emptySet()));
    }
    private void showMenu(View anchor) {
        PopupMenu menu = new PopupMenu(this, anchor);
        BrowserTab current = tab();
        menu.getMenu().add("New tab").setOnMenuItemClickListener(item -> { add(""); return true; });
        menu.getMenu().add("Back").setEnabled(current.view != null && current.view.canGoBack())
            .setOnMenuItemClickListener(item -> { current.view.goBack(); return true; });
        menu.getMenu().add("Forward").setEnabled(current.view != null && current.view.canGoForward())
            .setOnMenuItemClickListener(item -> { current.view.goForward(); return true; });
        menu.getMenu().add("Reload").setEnabled(current.view != null)
            .setOnMenuItemClickListener(item -> { current.view.reload(); return true; });
        TreeSet<String> saved = bookmarks();
        String url = current.url;
        menu.getMenu().add(saved.contains(url) ? "Remove bookmark" : "Bookmark this page")
            .setEnabled(Navigation.web(url)).setOnMenuItemClickListener(item -> {
                if (!saved.remove(url)) saved.add(url);
                getPreferences(0).edit().putStringSet("bookmarks", saved).apply();
                return true;
            });
        menu.getMenu().add("Bookmarks").setOnMenuItemClickListener(item -> {
            String[] urls = saved.toArray(new String[0]);
            AlertDialog.Builder dialog = new AlertDialog.Builder(this).setTitle("Bookmarks");
            if (urls.length == 0) dialog.setMessage("No saved pages");
            else dialog.setItems(urls, (d, i) -> navigate(urls[i]));
            dialog.setNegativeButton("Close", null).show();
            return true;
        });
        menu.show();
    }
    @Override public void onBackPressed() {
        if (tab().view != null && tab().view.canGoBack()) tab().view.goBack();
        else if (tabs.size() > 1) close();
        else super.onBackPressed();
    }
    @Override protected void onPause() {
        JSONArray urls = new JSONArray();
        for (BrowserTab item : tabs) urls.put(item.url);
        getPreferences(0).edit().putString("session", urls.toString()).putInt("selected", selected).apply();
        if (tab().view != null) tab().view.onPause();
        super.onPause();
    }
    @Override protected void onResume() {
        super.onResume();
        if (!tabs.isEmpty() && tab().view != null) tab().view.onResume();
    }
    @Override protected void onDestroy() {
        content.removeAllViews();
        for (BrowserTab item : tabs) item.dispose();
        super.onDestroy();
    }
}
