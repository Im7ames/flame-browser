#pragma once
#include <QWidget>
#include <QUrl>
class BrowserTab;
class QLineEdit;
class QMenu;
class QPushButton;
class QTabWidget;
class QWebEngineProfile;
class QWebEngineView;

class BrowserWindow final : public QWidget {
public:
    explicit BrowserWindow(QWebEngineProfile &profile);
    void smokeTest();
private:
    void newTab();
    void closeTab(int index);
    void navigate(const QUrl &url);
    QWebEngineView *ensureView();
    BrowserTab *currentTab() const;
    void refresh();
    void populateBookmarks(QMenu *menu);
    QWebEngineProfile &profile;
    QTabWidget *tabs;
    QLineEdit *address;
    QPushButton *back;
    QPushButton *forward;
};
