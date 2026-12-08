#include "Navigation.h"
#include <QUrlQuery>

QUrl destination(QString input) {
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
