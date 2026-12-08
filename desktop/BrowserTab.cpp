#include "BrowserTab.h"
#include <QLabel>
#include <QVBoxLayout>
#include <QWebEnginePage>
#include <QWebEngineProfile>
#include <QWebEngineView>

BrowserTab::BrowserTab(QWebEngineProfile &profile, QWidget *parent)
    : QWidget(parent), profile(profile) {
    auto *column = new QVBoxLayout(this);
    column->setContentsMargins(0, 0, 0, 0);
    auto *home = new QLabel("Flame");
    home->setAlignment(Qt::AlignCenter);
    column->addWidget(home);
}

QWebEngineView *BrowserTab::ensureView() {
    if (!engine) {
        delete layout()->itemAt(0)->widget();
        engine = new QWebEngineView(this);
        engine->setPage(new QWebEnginePage(&profile, engine));
        layout()->addWidget(engine);
    }
    return engine;
}
