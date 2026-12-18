#pragma once
#include <QObject>
#include <QVariantList>
#include <QUrl>
#include <QVector>
class HistoryStore;
struct BrowserTab { QString id; QUrl url; QString title; bool loading=false; };
class BrowserController final : public QObject {
    Q_OBJECT
    Q_PROPERTY(QVariantList tabs READ tabs NOTIFY tabsChanged)
    Q_PROPERTY(int currentIndex READ currentIndex WRITE setCurrentIndex NOTIFY currentIndexChanged)
public:
    explicit BrowserController(const QString &dataDirectory, QObject *parent=nullptr);
    QVariantList tabs() const;
    int currentIndex() const;
    void setCurrentIndex(int index);
    Q_INVOKABLE QString addTab(const QString &url="about:blank");
    Q_INVOKABLE void closeTab(const QString &id);
    Q_INVOKABLE void navigate(const QString &id, const QString &input);
    Q_INVOKABLE void updateTab(const QString &id,const QString &url,const QString &title,bool loading);
    Q_INVOKABLE void addBookmark(const QString &url,const QString &title);
signals:
    void tabsChanged();
    void currentIndexChanged();
private:
    int indexOf(const QString &id) const;
    static QUrl resolveInput(const QString &input);
    QVector<BrowserTab> m_tabs;
    int m_currentIndex=0;
    HistoryStore *m_history=nullptr;
};
