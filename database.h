#ifndef DATABASE_H
#define DATABASE_H

#include <QObject>
#include <QMutex>
#include <QVector>
#include <QMap>
#include <QString>
#include <QList>

class Database : public QObject
{
    Q_OBJECT
public:
    static Database* instance();

    // 用户相关
    bool userLogin(const QString& username, const QString& password);
    QVector<QString> getUserList();

    // 消息相关
    bool saveMessage(const QString& sender, const QString& receiver,
                     const QString& message, const QString& type = "private");
    QVector<QMap<QString, QString>> getHistoryMessages(const QString& user1,
                                                       const QString& user2,
                                                       int limit = 100);
    QVector<QMap<QString, QString>> getOfflineMessages(const QString& username);

    // 联系人相关
    bool addContact(const QString& username, const QString& contact);
    QVector<QString> getContacts(const QString& username);

    // 在线用户管理
    void addOnlineUser(const QString& username);
    void removeOnlineUser(const QString& username);
    QVector<QString> getOnlineUsers();

private:
    explicit Database(QObject *parent = nullptr);
    ~Database();

    static Database* m_instance;
    static QMutex m_mutex;

    // 内存存储
    QList<QMap<QString, QString>> m_messages;  // 存储所有消息
    QMap<QString, QStringList> m_contacts;     // username -> contacts
    QVector<QString> m_onlineUsers;           // 在线用户列表
    QList<QString> m_users;                   // 已注册用户列表
};

#endif // DATABASE_H
