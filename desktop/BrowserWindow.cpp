#include "BrowserWindow.h"
#include "BrowserTab.h"
#include "Navigation.h"
#include <QApplication>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QMenu>
#include <QPushButton>
#include <QSettings>
#include <QShortcut>
#include <QTabWidget>
#include <QTimer>
#include <QWebEngineHistory>
#include <QWebEngineNewWindowRequest>
#include <QWebEngineView>

BrowserWindow::BrowserWindow(QWebEngineProfile &profile) : profile(profile) {
    setWindowTitle("Flame");
    resize(1100, 760);
    auto *column = new QVBoxLayout(this);
    column->setContentsMargins(0, 0, 0, 0);
    column->setSpacing(0);
    auto *bar = new QHBoxLayout;
    bar->setContentsMargins(6, 4, 6, 4);
    column->addLayout(bar);
    auto button = [&](QString glyph, QString name) {
        auto *b = new QPushButton(glyph);
        b->setToolTip(name);
        b->setAccessibleName(name);
        bar->addWidget(b);
        return b;
    };
    back = button("←", "Back");
    forward = button("→", "Forward");
    auto *reload = button("↻", "Reload");
    address = new QLineEdit;
    address->setClearButtonEnabled(true);
    address->setPlaceholderText("Search or enter address");
    address->setAccessibleName("Address and search");
    bar->addWidget(address, 1);
    auto *saved = button("☆", "Bookmarks");
    auto *menu = new QMenu(saved);
    saved->setMenu(menu);
    connect(menu, &QMenu::aboutToShow, this, [this, menu] { populateBookmarks(menu); });
    auto *add = button("+", "New tab");
    tabs = new QTabWidget;
    tabs->setTabsClosable(true);
    tabs->setMovable(true);
    tabs->setDocumentMode(true);
    tabs->setElideMode(Qt::ElideRight);
    column->addWidget(tabs);
    connect(add, &QPushButton::clicked, this, &BrowserWindow::newTab);
    connect(tabs, &QTabWidget::tabCloseRequested, this, &BrowserWindow::closeTab);
    connect(tabs, &QTabWidget::currentChanged, this, &BrowserWindow::refresh);
    connect(address, &QLineEdit::returnPressed, this, [this] {
        if (!address->text().trimmed().isEmpty()) navigate(destination(address->text()));
    });
    auto action = [this](auto fn) {
        return [this, fn] { if (auto *v = currentTab()->view()) (v->*fn)(); };
    };
    connect(back, &QPushButton::clicked, this, action(&QWebEngineView::back));
    connect(forward, &QPushButton::clicked, this, action(&QWebEngineView::forward));
    connect(reload, &QPushButton::clicked, this, action(&QWebEngineView::reload));
    auto shortcut = [this](QKeySequence key, auto fn) {
        connect(new QShortcut(key, this), &QShortcut::activated, this, fn);
    };
    shortcut(QKeySequence::Refresh, action(&QWebEngineView::reload));
    shortcut(QKeySequence::AddTab, [this] { newTab(); });
    shortcut(QKeySequence::Close, [this] { closeTab(tabs->currentIndex()); });
    shortcut(QKeySequence("Ctrl+L"), [this] { address->setFocus(); address->selectAll(); });
    newTab();
}

BrowserTab *BrowserWindow::currentTab() const {
    return static_cast<BrowserTab *>(tabs->currentWidget());
}
void BrowserWindow::newTab() {
    tabs->setCurrentIndex(tabs->addTab(new BrowserTab(profile), "New tab"));
    address->setFocus();
}
void BrowserWindow::closeTab(int index) {
    auto *page = tabs->widget(index);
    tabs->removeTab(index);
    page->deleteLater();
    if (!tabs->count()) newTab();
}
void BrowserWindow::refresh() {
    auto *v = currentTab() ? currentTab()->view() : nullptr;
    address->setText(v ? v->url().toDisplayString() : QString());
    back->setEnabled(v && v->history()->canGoBack());
    forward->setEnabled(v && v->history()->canGoForward());
}
QWebEngineView *BrowserWindow::ensureView() {
    auto *tab = currentTab();
    if (tab->view()) return tab->view();
    auto *v = tab->ensureView();
    connect(v, &QWebEngineView::titleChanged, this, [this, tab](QString title) {
        tabs->setTabText(tabs->indexOf(tab), title.left(80).replace("&", "&&"));
    });
    connect(v, &QWebEngineView::urlChanged, this, [this, tab] {
        if (tab == currentTab()) refresh();
    });
    connect(v->page(), &QWebEnginePage::newWindowRequested, this,
            [this](QWebEngineNewWindowRequest &request) {
        if (!request.isUserInitiated()) return;
        newTab();
        request.openIn(ensureView()->page());
    });
    return v;
}
void BrowserWindow::navigate(const QUrl &url) {
    auto *v = ensureView();
    v->setFocus();
    v->load(url);
}
void BrowserWindow::populateBookmarks(QMenu *menu) {
    menu->clear();
    const auto list = QSettings().value("bookmarks").toStringList();
    auto *v = currentTab()->view();
    if (v && !v->url().isEmpty()) {
        const QString url = v->url().toString();
        const bool saved = list.contains(url);
        menu->addAction(saved ? "Remove bookmark" : "Bookmark this page", this, [url, saved] {
            QSettings settings;
            auto links = settings.value("bookmarks").toStringList();
            if (saved) links.removeAll(url);
            else if (!links.contains(url)) links.append(url);
            settings.setValue("bookmarks", links);
        });
        menu->addSeparator();
    }
    if (list.isEmpty()) menu->addAction("No saved pages")->setEnabled(false);
    for (const auto &url : list)
        menu->addAction(url.left(80).replace("&", "&&"), this, [this, url] { navigate(QUrl(url)); });
}
void BrowserWindow::smokeTest() {
    auto *v = ensureView();
    connect(v, &QWebEngineView::loadFinished, this, [v](bool ok) {
        QApplication::exit(ok && v->title() == "Flame test" ? 0 : 1);
    });
    QTimer::singleShot(30000, this, [] { QApplication::exit(2); });
    v->setHtml("<title>Flame test</title><p>Rendered by Chromium</p>");
}
