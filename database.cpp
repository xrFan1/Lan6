#include "database.h"
#include <QDebug>
#include <QDateTime>

Database* Database::m_instance = nullptr;
QMutex Database::m_mutex;

Database::Database(QObject *parent) : QObject(parent)
{
    // 初始化一些测试用户
    m_users << "11" << "李明" << "Fxr" << "test" << "user1" << "user2";

    // 初始化一些测试联系人关系
    m_contacts["11"] = QStringList() << "李明" << "Fxr";
    m_contacts["李明"] = QStringList() << "11" << "test";
    m_contacts["Fxr"] = QStringList() << "11";
}

Database::~Database()
{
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

bool Database::userLogin(const QString& username, const QString& password)
{
    qDebug() << "\n🔍 内存登录验证";
    qDebug() << "用户名:" << username;
    qDebug() << "密码:" << password;

    // 简单验证：任何非空用户名，密码为"123456"
    if (!username.isEmpty() && password == "123456") {
        qDebug() << "✅ 登录成功";

        // 如果是新用户，添加到用户列表
        if (!m_users.contains(username)) {
            m_users.append(username);
            qDebug() << "✅ 添加新用户到系统:" << username;
        }

        // 添加到在线用户列表
        addOnlineUser(username);

        return true;
    }

    qDebug() << "❌ 登录失败：密码错误或用户名为空";
    return false;
}

QVector<QString> Database::getUserList()
{
    QMutexLocker locker(&m_mutex);
    QVector<QString> users;
    for (const QString& user : m_users) {
        users.append(user);
    }
    return users;
}

bool Database::saveMessage(const QString& sender, const QString& receiver,
                           const QString& message, const QString& type)
{
    QMutexLocker locker(&m_mutex);

    QMap<QString, QString> msg;
    msg["sender"] = sender;
    msg["receiver"] = receiver;
    msg["message"] = message;
    msg["type"] = type;
    msg["time"] = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    msg["is_read"] = "0";

    m_messages.append(msg);

    qDebug() << "💾 保存消息: [" << sender << "->" << receiver << "]" << message;
    return true;
}

QVector<QMap<QString, QString>> Database::getHistoryMessages(const QString& user1,
                                                             const QString& user2,
                                                             int limit)
{
    QMutexLocker locker(&m_mutex);
    QVector<QMap<QString, QString>> result;

    int count = 0;
    for (int i = m_messages.size() - 1; i >= 0 && count < limit; i--) {
        const QMap<QString, QString>& msg = m_messages[i];
        QString sender = msg["sender"];
        QString receiver = msg["receiver"];
        QString type = msg["type"];

        // 私聊消息：两人之间的消息
        if (type == "private" &&
            ((sender == user1 && receiver == user2) ||
             (sender == user2 && receiver == user1))) {
            result.append(msg);
            count++;
        }
    }

    // 反转顺序，让最早的消息在前
    std::reverse(result.begin(), result.end());

    qDebug() << "📜 获取历史消息:" << user1 << "和" << user2 << "共" << result.size() << "条";
    return result;
}

QVector<QMap<QString, QString>> Database::getOfflineMessages(const QString& username)
{
    QMutexLocker locker(&m_mutex);
    QVector<QMap<QString, QString>> result;

    for (const auto& msg : m_messages) {
        if (msg["receiver"] == username && msg["is_read"] == "0") {
            result.append(msg);
        }
    }

    // 标记为已读
    for (auto& msg : m_messages) {
        if (msg["receiver"] == username) {
            msg["is_read"] = "1";
        }
    }

    qDebug() << "📨 获取离线消息:" << username << "共" << result.size() << "条";
    return result;
}

bool Database::addContact(const QString& username, const QString& contact)
{
    QMutexLocker locker(&m_mutex);

    if (username.isEmpty() || contact.isEmpty() || username == contact) {
        qDebug() << "❌ 添加联系人失败：无效参数";
        return false;
    }

    // 检查用户是否存在
    if (!m_users.contains(contact)) {
        m_users.append(contact);
        qDebug() << "✅ 添加新用户到系统:" << contact;
    }

    // 添加双向联系人关系
    QStringList& userContacts = m_contacts[username];
    if (!userContacts.contains(contact)) {
        userContacts.append(contact);
        qDebug() << "✅" << username << "添加联系人:" << contact;
    }

    QStringList& contactContacts = m_contacts[contact];
    if (!contactContacts.contains(username)) {
        contactContacts.append(username);
        qDebug() << "✅" << contact << "添加联系人:" << username;
    }

    return true;
}

QVector<QString> Database::getContacts(const QString& username)
{
    QMutexLocker locker(&m_mutex);
    QVector<QString> contacts;

    if (m_contacts.contains(username)) {
        for (const QString& contact : m_contacts[username]) {
            contacts.append(contact);
        }
    }

    qDebug() << "👥 获取联系人列表:" << username << "共" << contacts.size() << "个";
    return contacts;
}

void Database::addOnlineUser(const QString& username)
{
    QMutexLocker locker(&m_mutex);
    if (!m_onlineUsers.contains(username)) {
        m_onlineUsers.append(username);
        qDebug() << "✅ 用户上线:" << username;
    }
}

void Database::removeOnlineUser(const QString& username)
{
    QMutexLocker locker(&m_mutex);
    m_onlineUsers.removeAll(username);
    qDebug() << "❌ 用户下线:" << username;
}

QVector<QString> Database::getOnlineUsers()
{
    QMutexLocker locker(&m_mutex);
    return m_onlineUsers;
}
