#include <QAction>
#include <QApplication>
#include <QTimer>
#include <QHBoxLayout>
#include <QKeySequence>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QShortcut>
#include <QStackedLayout>
#include <QTabBar>
#include <QUrlQuery>
#include <QVBoxLayout>
#include <QWebEngineNewWindowRequest>
#include <QWebEngineProfile>
#include <QWebEngineSettings>
#include <QWebEngineView>

static QUrl destination(QString input) {
    input = input.trimmed();
    const QUrl url = QUrl::fromUserInput(input);
    if (!input.contains(' ') && (url.scheme() == "https" || url.scheme() == "http") &&
        (input.startsWith("http:", Qt::CaseInsensitive) || input.startsWith("https:", Qt::CaseInsensitive)
         || url.host().contains('.') || url.host().contains(':') || url.host() == "localhost"))
        return url;
    QUrl search("https://duckduckgo.com/");
    QUrlQuery query;
    query.addQueryItem("q", input);
    search.setQuery(query);
    return search;
}

int main(int argc, char **argv) {
    QApplication app(argc, argv);
    app.setApplicationName("Flame");
    QWebEngineProfile profile("Flame");
    QWidget window;
    window.resize(1100, 760);
    window.setWindowTitle("Flame");
    auto *layout = new QVBoxLayout(&window);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    auto *strip = new QHBoxLayout;
    auto *tabs = new QTabBar;
    tabs->setExpanding(false);
    tabs->setElideMode(Qt::ElideRight);
    tabs->setUsesScrollButtons(true);
    tabs->setTabsClosable(true);
    strip->addWidget(tabs);
    auto *add = new QPushButton("+");
    add->setAccessibleName("New tab");
    strip->addWidget(add);
    strip->addStretch();
    layout->addLayout(strip);
    auto *bar = new QHBoxLayout;
    bar->setContentsMargins(8, 5, 8, 6);
    auto button = [&](QString glyph, QString label) {
        auto *b = new QPushButton(glyph);
        b->setToolTip(label);
        b->setAccessibleName(label);
        bar->addWidget(b);
        return b;
    };
    auto *back = button("←", "Back");
    auto *forward = button("→", "Forward");
    auto *reload = button("↻", "Reload");
    auto *address = new QLineEdit;
    address->setClearButtonEnabled(true);
    address->setAccessibleName("Address and search");
    address->setPlaceholderText("Search or enter address");
    bar->addWidget(address, 1);
    layout->addLayout(bar);
    auto *pages = new QStackedLayout;
    layout->addLayout(pages, 1);
    window.setStyleSheet(R"(
      QWidget { background: #e8edf5; color: #202936; }
      QTabBar::tab { padding: 8px 10px; max-width: 170px; border-radius: 8px; }
      QTabBar::tab:selected { background: white; }
      QPushButton { border: none; border-radius: 14px; min-width: 32px; min-height: 32px; font-size: 18px; }
      QPushButton:hover { background: #cfdae8; }
      QPushButton:focus, QLineEdit:focus { border: 2px solid #557bb2; }
      QLineEdit { background: white; border: 2px solid transparent; border-radius: 17px; padding: 5px 12px; }
      QLabel { background: #fafbfd; color: #37465c; font-size: 32px; }
    )");
    auto current = [&] { return qobject_cast<QWebEngineView *>(pages->currentWidget()); };
    auto sync = [&] {
        auto *view = current();
        address->setText(view ? view->url().toDisplayString() : QString());
        back->setEnabled(view && view->pageAction(QWebEnginePage::Back)->isEnabled());
        forward->setEnabled(view && view->pageAction(QWebEnginePage::Forward)->isEnabled());
    };
    auto newTab = [&] {
        auto *home = new QLabel("Flame");
        home->setAlignment(Qt::AlignCenter);
        pages->addWidget(home);
        tabs->setCurrentIndex(tabs->addTab("New tab"));
        address->setFocus();
    };
    QObject::connect(tabs, &QTabBar::currentChanged, &window, [&](int i) {
        pages->setCurrentIndex(i);
        sync();
    });
    auto openView = [&] {
        int i = tabs->currentIndex();
        auto *home = pages->widget(i);
        pages->removeWidget(home);
        home->deleteLater();
        auto *view = new QWebEngineView;
        view->setPage(new QWebEnginePage(&profile, view));
        view->settings()->setAttribute(QWebEngineSettings::JavascriptCanOpenWindows, false);
        pages->insertWidget(i, view);
        pages->setCurrentIndex(i);
        QObject::connect(view, &QWebEngineView::titleChanged, view, [&, view](QString title) {
            tabs->setTabText(pages->indexOf(view), title.left(80).replace("&", "&&"));
        });
        QObject::connect(view, &QWebEngineView::urlChanged, view, [&, view] {
            if (current() == view) sync();
        });
        QObject::connect(view, &QWebEngineView::loadFinished, view, [&, view] {
            if (current() == view && !address->hasFocus()) sync();
        });
        return view;
    };
    QObject::connect(address, &QLineEdit::returnPressed, &window, [&] {
        if (address->text().trimmed().isEmpty()) return;
        const auto url = destination(address->text());
        auto *view = current();
        if (!view) view = openView();
        view->setFocus();
        view->load(url);
    });
    auto closeTab = [&](int i) {
        if (i < 0) return;
        auto *widget = pages->widget(i);
        pages->removeWidget(widget);
        tabs->removeTab(i);
        widget->deleteLater();
        if (!tabs->count()) newTab();
        pages->setCurrentIndex(tabs->currentIndex());
        sync();
    };
    QObject::connect(add, &QPushButton::clicked, &window, newTab);
    QObject::connect(tabs, &QTabBar::tabCloseRequested, &window, closeTab);
    QObject::connect(back, &QPushButton::clicked, &window, [&] { if (current()) current()->back(); });
    QObject::connect(forward, &QPushButton::clicked, &window, [&] { if (current()) current()->forward(); });
    QObject::connect(reload, &QPushButton::clicked, &window, [&] { if (current()) current()->reload(); });
    auto shortcut = [&](QKeySequence key, auto fn) {
        QObject::connect(new QShortcut(key, &window), &QShortcut::activated, &window, fn);
    };
    shortcut(QKeySequence::AddTab, newTab);
    shortcut(QKeySequence::Close, [&] { closeTab(tabs->currentIndex()); });
    shortcut(QKeySequence::Refresh, [&] { if (current()) current()->reload(); });
    shortcut(QKeySequence("Ctrl+L"), [&] { address->setFocus(); address->selectAll(); });
    newTab();
    window.show();
    if (app.arguments().contains("--smoke-test")) {
        auto *view = openView();
        QObject::connect(view, &QWebEngineView::loadFinished, &app, [&](bool ok) {
            app.exit(ok && current()->title() == "Flame test" ? 0 : 1);
        });
        QTimer::singleShot(30000, &app, [&] { app.exit(2); });
        view->setHtml("<title>Flame test</title><p>Rendered by Chromium</p>");
    }
    return app.exec();
}
