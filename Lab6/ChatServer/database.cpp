#include "database.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QStandardPaths>
#include <QDir>

Database* Database::m_instance = nullptr;
QMutex Database::m_mutex;

Database::Database(QObject *parent) : QObject(parent)
{
}

Database::~Database()
{
    if (m_db.isOpen()) {
        m_db.close();
    }
}

Database* Database::instance()
{
    if (m_instance == nullptr) {
        QMutexLocker locker(&m_mutex);
        if (m_instance == nullptr) {
            m_instance = new Database();
        }
    }
    return m_instance;
}

bool Database::initDatabase()
{
    // 获取应用程序数据目录
    QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir(dataDir);
    if (!dir.exists()) {
        dir.mkpath(".");
    }

    QString dbPath = dataDir + "/chat.db";
    qDebug() << "Database path:" << dbPath;

    m_db = QSqlDatabase::addDatabase("QSQLITE", "chat_connection");
    m_db.setDatabaseName(dbPath);

    if (!m_db.open()) {
        qDebug() << "Failed to open database:" << m_db.lastError().text();
        return false;
    }

    return createTables();
}

bool Database::createTables()
{
    QSqlQuery query(m_db);

    // 用户表
    if (!query.exec("CREATE TABLE IF NOT EXISTS users ("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                    "username TEXT UNIQUE NOT NULL, "
                    "password TEXT NOT NULL, "
                    "created_at DATETIME DEFAULT CURRENT_TIMESTAMP, "
                    "last_login DATETIME, "
                    "status INTEGER DEFAULT 0)")) {
        qDebug() << "Create users table error:" << query.lastError().text();
        return false;
    }

    // 消息表
    if (!query.exec("CREATE TABLE IF NOT EXISTS messages ("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                    "sender TEXT NOT NULL, "
                    "receiver TEXT NOT NULL, "
                    "message TEXT NOT NULL, "
                    "type TEXT DEFAULT 'private', "
                    "is_read INTEGER DEFAULT 0, "
                    "created_at DATETIME DEFAULT CURRENT_TIMESTAMP)")) {
        qDebug() << "Create messages table error:" << query.lastError().text();
        return false;
    }

    // 联系人表
    if (!query.exec("CREATE TABLE IF NOT EXISTS contacts ("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                    "username TEXT NOT NULL, "
                    "contact TEXT NOT NULL, "
                    "created_at DATETIME DEFAULT CURRENT_TIMESTAMP, "
                    "UNIQUE(username, contact))")) {
        qDebug() << "Create contacts table error:" << query.lastError().text();
        return false;
    }

    return true;
}

bool Database::userRegister(const QString& username, const QString& password)
{
    QMutexLocker locker(&m_mutex);
    QSqlQuery query(m_db);
    query.prepare("INSERT INTO users (username, password) VALUES (?, ?)");
    query.addBindValue(username);
    query.addBindValue(password);

    return query.exec();
}

bool Database::userLogin(const QString& username, const QString& password)
{
    QMutexLocker locker(&m_mutex);
    QSqlQuery query(m_db);
    query.prepare("SELECT * FROM users WHERE username = ? AND password = ?");
    query.addBindValue(username);
    query.addBindValue(password);

    if (query.exec() && query.next()) {
        // 更新最后登录时间
        QSqlQuery updateQuery(m_db);
        updateQuery.prepare("UPDATE users SET last_login = CURRENT_TIMESTAMP WHERE username = ?");
        updateQuery.addBindValue(username);
        updateQuery.exec();
        return true;
    }
    return false;
}

QVector<QString> Database::getUserList()
{
    QMutexLocker locker(&m_mutex);
    QVector<QString> users;
    QSqlQuery query(m_db);

    query.exec("SELECT username FROM users ORDER BY username");
    while (query.next()) {
        users.append(query.value(0).toString());
    }

    return users;
}

bool Database::saveMessage(const QString& sender, const QString& receiver,
                           const QString& message, const QString& type)
{
    QMutexLocker locker(&m_mutex);
    QSqlQuery query(m_db);
    query.prepare("INSERT INTO messages (sender, receiver, message, type) VALUES (?, ?, ?, ?)");
    query.addBindValue(sender);
    query.addBindValue(receiver);
    query.addBindValue(message);
    query.addBindValue(type);

    return query.exec();
}

QVector<QMap<QString, QString>> Database::getHistoryMessages(const QString& user1,
                                                             const QString& user2,
                                                             int limit)
{
    QMutexLocker locker(&m_mutex);
    QVector<QMap<QString, QString>> messages;
    QSqlQuery query(m_db);

    query.prepare("SELECT sender, receiver, message, type, created_at "
                  "FROM messages "
                  "WHERE ((sender = ? AND receiver = ?) OR (sender = ? AND receiver = ?)) "
                  "AND type = 'private' "
                  "ORDER BY created_at DESC "
                  "LIMIT ?");
    query.addBindValue(user1);
    query.addBindValue(user2);
    query.addBindValue(user2);
    query.addBindValue(user1);
    query.addBindValue(limit);

    if (query.exec()) {
        while (query.next()) {
            QMap<QString, QString> msg;
            msg["sender"] = query.value(0).toString();
            msg["receiver"] = query.value(1).toString();
            msg["message"] = query.value(2).toString();
            msg["type"] = query.value(3).toString();
            msg["time"] = query.value(4).toString();
            messages.append(msg);
        }
    }

    return messages;
}

QVector<QMap<QString, QString>> Database::getOfflineMessages(const QString& username)
{
    QMutexLocker locker(&m_mutex);
    QVector<QMap<QString, QString>> messages;
    QSqlQuery query(m_db);

    query.prepare("SELECT sender, receiver, message, type, created_at "
                  "FROM messages "
                  "WHERE receiver = ? AND is_read = 0 "
                  "ORDER BY created_at");
    query.addBindValue(username);

    if (query.exec()) {
        while (query.next()) {
            QMap<QString, QString> msg;
            msg["sender"] = query.value(0).toString();
            msg["receiver"] = query.value(1).toString();
            msg["message"] = query.value(2).toString();
            msg["type"] = query.value(3).toString();
            msg["time"] = query.value(4).toString();
            messages.append(msg);
        }

        // 标记为已读
        QSqlQuery updateQuery(m_db);
        updateQuery.prepare("UPDATE messages SET is_read = 1 WHERE receiver = ?");
        updateQuery.addBindValue(username);
        updateQuery.exec();
    }

    return messages;
}

bool Database::addContact(const QString& username, const QString& contact)
{
    QMutexLocker locker(&m_mutex);
    QSqlQuery query(m_db);

    // 添加双向联系人关系
    bool success = true;

    query.prepare("INSERT OR IGNORE INTO contacts (username, contact) VALUES (?, ?)");
    query.addBindValue(username);
    query.addBindValue(contact);
    success &= query.exec();

    query.prepare("INSERT OR IGNORE INTO contacts (username, contact) VALUES (?, ?)");
    query.addBindValue(contact);
    query.addBindValue(username);
    success &= query.exec();

    return success;
}

QVector<QString> Database::getContacts(const QString& username)
{
    QMutexLocker locker(&m_mutex);
    QVector<QString> contacts;
    QSqlQuery query(m_db);

    query.prepare("SELECT contact FROM contacts WHERE username = ? ORDER BY contact");
    query.addBindValue(username);

    if (query.exec()) {
        while (query.next()) {
            contacts.append(query.value(0).toString());
        }
    }

    return contacts;
}
