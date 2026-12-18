#pragma once
#include <QObject>
#include <QSqlDatabase>
class HistoryStore final:public QObject{
 Q_OBJECT
public:
 explicit HistoryStore(const QString &path,QObject *parent=nullptr);
 void addVisit(const QString &url,const QString &title);
 void addBookmark(const QString &url,const QString &title);
private: QSqlDatabase m_db;
};
