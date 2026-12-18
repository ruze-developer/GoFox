#include "BrowserController.h"
#include "HistoryStore.h"
#include <QRegularExpression>
#include <QUuid>
BrowserController::BrowserController(const QString &dir,QObject *parent):QObject(parent),m_history(new HistoryStore(dir+"/gofox.sqlite",this)){ addTab("https://www.google.com"); }
QVariantList BrowserController::tabs() const {
    QVariantList out;
    for(const auto &t:m_tabs) out << QVariantMap{{"id",t.id},{"url",t.url.toString()},{"title",t.title.isEmpty()?QString("Новая вкладка"):t.title},{"loading",t.loading}};
    return out;
}
int BrowserController::currentIndex() const{return m_currentIndex;}
void BrowserController::setCurrentIndex(int i){if(m_tabs.isEmpty())return;int n=qBound(0,i,m_tabs.size()-1);if(n==m_currentIndex)return;m_currentIndex=n;emit currentIndexChanged();}
QString BrowserController::addTab(const QString &url){BrowserTab t;t.id=QUuid::createUuid().toString(QUuid::WithoutBraces);t.url=resolveInput(url);t.title="Новая вкладка";m_tabs.push_back(t);m_currentIndex=m_tabs.size()-1;emit tabsChanged();emit currentIndexChanged();return t.id;}
void BrowserController::closeTab(const QString &id){int i=indexOf(id);if(i<0)return;m_tabs.removeAt(i);if(m_tabs.isEmpty()){addTab("about:blank");return;}if(m_currentIndex>=m_tabs.size())m_currentIndex=m_tabs.size()-1;else if(i<m_currentIndex)--m_currentIndex;emit tabsChanged();emit currentIndexChanged();}
void BrowserController::navigate(const QString &id,const QString &input){int i=indexOf(id);if(i<0)return;m_tabs[i].url=resolveInput(input);m_tabs[i].loading=true;emit tabsChanged();}
void BrowserController::updateTab(const QString &id,const QString &url,const QString &title,bool loading){int i=indexOf(id);if(i<0)return;auto &t=m_tabs[i];t.url=QUrl(url);t.title=title;t.loading=loading;if(!loading&&t.url.scheme().startsWith("http"))m_history->addVisit(url,title);emit tabsChanged();}
void BrowserController::addBookmark(const QString &url,const QString &title){m_history->addBookmark(url,title);}
int BrowserController::indexOf(const QString &id)const{for(int i=0;i<m_tabs.size();++i)if(m_tabs[i].id==id)return i;return -1;}
QUrl BrowserController::resolveInput(const QString &raw){
 QString s=raw.trimmed();if(s.isEmpty())return QUrl("about:blank");
 QUrl u(s);if(!u.scheme().isEmpty()&&u.isValid())return u;
 static const QRegularExpression host(R"(^((localhost)|([\w-]+\.)+[a-zA-Z]{2,})(:\d+)?(/.*)?$)");
 if(host.match(s).hasMatch())return QUrl::fromUserInput("https://"+s);
 return QUrl("https://www.google.com/search?q="+QString::fromLatin1(QUrl::toPercentEncoding(s)));
}
