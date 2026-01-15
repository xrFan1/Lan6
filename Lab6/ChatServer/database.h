#ifndef DATABASE_H
#define DATABASE_H

#include <QObject>
#include <QSqlDatabase>
#include <QMutex>
#include <QVector>
#include <QMap>
#include <QString>

class Database : public QObject
{
    Q_OBJECT
public:
    static Database* instance();

    bool initDatabase();

    // 用户相关
    bool userRegister(const QString& username, const QString& password);
    bool userLogin(const QString& username, const QString& password);
    QVector<QString> getUserList();
    QString getUserInfo(const QString& username);

    // 消息相关
    bool saveMessage(const QString& sender, const QString& receiver,
                     const QString& message, const QString& type = "private");
    QVector<QMap<QString, QString>> getHistoryMessages(const QString& user1,
                                                       const QString& user2,
                                                       int limit = 100);
    QVector<QMap<QString, QString>> getOfflineMessages(const QString& username);

    // 联系人相关
    bool addContact(const QString& username, const QString& contact);
    bool removeContact(const QString& username, const QString& contact);
    QVector<QString> getContacts(const QString& username);

private:
    explicit Database(QObject *parent = nullptr);
    ~Database();

    static Database* m_instance;
    static QMutex m_mutex;
    QSqlDatabase m_db;

    bool createTables();
};

#endif // DATABASE_H
