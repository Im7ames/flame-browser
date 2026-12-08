#include "desktop/BrowserWindow.h"
#include <QApplication>
#include <QFile>
#include <QWebEngineProfile>

int main(int argc, char **argv) {
    QApplication app(argc, argv);
    app.setOrganizationName("Flame");
    app.setApplicationName("Flame");
    QFile theme(":/desktop/browser.qss");
    if (theme.open(QIODevice::ReadOnly)) app.setStyleSheet(QString::fromUtf8(theme.readAll()));
    QWebEngineProfile profile("Flame");
    BrowserWindow window(profile);
    window.show();
    if (app.arguments().contains("--smoke-test")) window.smokeTest();
    return app.exec();
}
