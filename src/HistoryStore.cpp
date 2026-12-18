#include "HistoryStore.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
HistoryStore::HistoryStore(const QString &path,QObject *parent):QObject(parent){
 m_db=QSqlDatabase::addDatabase("QSQLITE","gofox-storage");m_db.setDatabaseName(path);
 if(!m_db.open()){qWarning()<<"GoFox database error:"<<m_db.lastError().text();return;}
 QSqlQuery q(m_db);
 q.exec("CREATE TABLE IF NOT EXISTS history(id INTEGER PRIMARY KEY AUTOINCREMENT,url TEXT NOT NULL,title TEXT,visited_at TEXT DEFAULT CURRENT_TIMESTAMP)");
 q.exec("CREATE TABLE IF NOT EXISTS bookmarks(id INTEGER PRIMARY KEY AUTOINCREMENT,url TEXT NOT NULL UNIQUE,title TEXT,created_at TEXT DEFAULT CURRENT_TIMESTAMP)");
}
void HistoryStore::addVisit(const QString &url,const QString &title){if(!m_db.isOpen())return;QSqlQuery q(m_db);q.prepare("INSERT INTO history(url,title) VALUES(?,?)");q.addBindValue(url);q.addBindValue(title);if(!q.exec())qWarning()<<q.lastError().text();}
void HistoryStore::addBookmark(const QString &url,const QString &title){if(!m_db.isOpen())return;QSqlQuery q(m_db);q.prepare("INSERT OR REPLACE INTO bookmarks(url,title) VALUES(?,?)");q.addBindValue(url);q.addBindValue(title);if(!q.exec())qWarning()<<q.lastError().text();}
