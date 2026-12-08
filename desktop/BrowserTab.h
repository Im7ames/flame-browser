#pragma once
#include <QWidget>
class QWebEngineProfile;
class QWebEngineView;

class BrowserTab final : public QWidget {
public:
    explicit BrowserTab(QWebEngineProfile &profile, QWidget *parent = nullptr);
    QWebEngineView *view() const { return engine; }
    QWebEngineView *ensureView();
private:
    QWebEngineProfile &profile;
    QWebEngineView *engine = nullptr;
};
