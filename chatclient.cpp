#include "chatclient.h"
#include <QDataStream>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include <QHostAddress>
#include <QDebug>

ChatClient::ChatClient(QObject *parent)
    : QObject(parent)
    , m_socket(new QTcpSocket(this))
    , m_username("")
    , m_authenticated(false)
{
    connect(m_socket, &QTcpSocket::connected, this, &ChatClient::onConnected);
    connect(m_socket, &QTcpSocket::disconnected, this, &ChatClient::onDisconnected);
    connect(m_socket, &QTcpSocket::readyRead, this, &ChatClient::onReadyRead);
    connect(m_socket, &QTcpSocket::errorOccurred, this, &ChatClient::onError);
}

bool ChatClient::isConnected() const
{
    return m_socket->state() == QAbstractSocket::ConnectedState;
}

void ChatClient::connectToServer(const QString &host, quint16 port)
{
    m_socket->connectToHost(host, port);
}

void ChatClient::disconnectFromServer()
{
    m_socket->disconnectFromHost();
}

void ChatClient::login(const QString &username, const QString &password)
{
    QJsonObject loginMsg;
    loginMsg["type"] = "login";
    loginMsg["username"] = username;
    loginMsg["password"] = password;

    sendJson(loginMsg);
}

void ChatClient::sendMessage(const QString &receiver, const QString &text, const QString &type)
{
    if (!m_authenticated || text.isEmpty()) {
        return;
    }

    QJsonObject message;
    message["type"] = "message";
    message["sender"] = m_username;     // ✅ 添加发送者
    message["receiver"] = receiver;
    message["text"] = text;
    message["msg_type"] = type;         // "private" 或 "group"

    // 不在这里添加时间，服务器会添加

    sendJson(message);

    qDebug() << "发送消息: " << m_username << "->" << receiver << "[" << type << "]" << text;
}

void ChatClient::requestContacts()
{
    if (!m_authenticated) {
        return;
    }

    QJsonObject request;
    request["type"] = "get_contacts";
    sendJson(request);
}

void ChatClient::addContact(const QString &contact)
{
    if (!m_authenticated || contact.isEmpty()) {
        return;
    }

    QJsonObject request;
    request["type"] = "add_contact";
    request["contact"] = contact;
    sendJson(request);
}

void ChatClient::requestHistory(const QString &otherUser)
{
    if (!m_authenticated || otherUser.isEmpty()) {
        return;
    }

    QJsonObject request;
    request["type"] = "get_history";
    request["other_user"] = otherUser;
    sendJson(request);
}

void ChatClient::requestOnlineUsers()
{
    if (!m_authenticated) {
        return;
    }

    QJsonObject request;
    request["type"] = "get_online_users";
    request["username"] = m_username;  // 添加用户名

    sendJson(request);  // 调用私有函数
}

void ChatClient::onConnected()
{
    m_authenticated = false;
    emit connected();
}

void ChatClient::onDisconnected()
{
    m_authenticated = false;
    m_username = "";
    emit disconnected();
}

void ChatClient::onReadyRead()
{
    QByteArray jsonData;
    QDataStream socketStream(m_socket);
    socketStream.setVersion(QDataStream::Qt_5_12);

    while (true) {
        socketStream.startTransaction();
        socketStream >> jsonData;

        if (socketStream.commitTransaction()) {
            QJsonParseError parseError;
            const QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData, &parseError);

            if (parseError.error == QJsonParseError::NoError && jsonDoc.isObject()) {
                handleJson(jsonDoc.object());
            }
        } else {
            break;
        }
    }
}

void ChatClient::onError(QAbstractSocket::SocketError error)
{
    Q_UNUSED(error);
    emit errorOccurred(m_socket->errorString());
}

void ChatClient::sendJson(const QJsonObject &json)
{
    if (!isConnected()) {
        return;
    }

    const QByteArray jsonData = QJsonDocument(json).toJson(QJsonDocument::Compact);
    QDataStream socketStream(m_socket);
    socketStream.setVersion(QDataStream::Qt_5_12);
    socketStream << jsonData;
}

void ChatClient::handleJson(const QJsonObject &json)
{
    QString type = json.value("type").toString();

    qDebug() << "\n=== 客户端收到服务器消息 ===";
    qDebug() << "消息类型:" << type;
    qDebug() << "完整JSON:" << json;
    qDebug() << "===========================";

    if (type == "message") {
        QString sender = json.value("sender").toString();
        QString receiver = json.value("receiver").toString();
        QString text = json.value("text").toString();
        QString msgTime = json.value("time").toString();
        QString msgType = json.value("msg_type").toString("private");

        qDebug() << "消息详情:";
        qDebug() << "  发送者:" << sender;
        qDebug() << "  接收者:" << receiver;
        qDebug() << "  消息类型:" << msgType;
        qDebug() << "  时间:" << msgTime;
        qDebug() << "  内容:" << text;

        // ✅ 显示所有收到的消息
        emit messageReceived(sender, receiver, text, msgTime, msgType);

    } else if (type == "online_users") {
        QStringList onlineUsers;
        QJsonArray usersArray = json.value("users").toArray();

        qDebug() << "收到在线用户列表，数量:" << usersArray.size();

        for (const QJsonValue& user : usersArray) {
            QString username = user.toString();
            onlineUsers.append(username);
            qDebug() << "  在线用户:" << username;
        }

        emit onlineUsersReceived(onlineUsers);

    } else if (type == "login_response") {
        bool success = json.value("success").toBool();

        if (success) {
            m_authenticated = true;
            m_username = json.value("username").toString();
            emit loginResponse(true, "");

            // 登录成功后请求联系人列表
            requestContacts();
            // 请求在线用户列表
            requestOnlineUsers();
        } else {
            QString error = json.value("error").toString();
            emit loginResponse(false, error);
        }
    } else if (type == "message") {
        // 处理收到的消息（包括私聊和群聊）
        QString sender = json.value("sender").toString();
        QString receiver = json.value("receiver").toString();
        QString text = json.value("text").toString();
        QString msgTime = json.value("time").toString();
        QString msgType = json.value("msg_type").toString("private");

        qDebug() << "收到消息详情: 发送者=" << sender
                 << "接收者=" << receiver
                 << "类型=" << msgType
                 << "内容=" << text;

        static QString lastMessageHash = "";
        QString currentHash = sender + receiver + text + msgTime;

        if (currentHash == lastMessageHash) {
            qDebug() << "跳过重复消息";
            return;
        }
        lastMessageHash = currentHash;

        // ✅ 显示消息的逻辑
        // 如果是我发送的消息，或者消息是发给我的
        if (sender == m_username || receiver == m_username || receiver == "all") {
            emit messageReceived(sender, receiver, text, msgTime, msgType);
        }

        // 显示所有收到的消息（群聊和发给自己的私聊）
        if (receiver == "all" ||
            receiver == m_username ||
            (sender == m_username && msgType == "private")) {

            emit messageReceived(sender, receiver, text, msgTime, msgType);
            qDebug() << "消息已显示在界面";
        }
    } else if (type == "online_users") {
        // ✅ 处理在线用户列表
        QStringList onlineUsers;
        QJsonArray usersArray = json.value("users").toArray();

        for (const QJsonValue& user : usersArray) {
            onlineUsers.append(user.toString());
        }

        emit onlineUsersReceived(onlineUsers);

    } else if (type == "user_online") {
        // ✅ 处理用户上线通知
        QString username = json.value("username").toString();
        if (username != m_username) {  // 不显示自己
            emit userOnline(username);
        }

    } else if (type == "user_offline") {
        // ✅ 处理用户下线通知
        QString username = json.value("username").toString();
        emit userOffline(username);

    } else if (type == "contacts_list") {
        QStringList contacts;
        QJsonArray contactsArray = json.value("contacts").toArray();

        for (const QJsonValue& contact : contactsArray) {
            contacts.append(contact.toString());
        }

        emit contactsListReceived(contacts);
    } else if (type == "add_contact_response") {
        bool success = json.value("success").toBool();
        if (success) {
            QString contact = json.value("contact").toString();
            emit contactAdded(contact);
        }

    } else if (type == "contact_added") {
        // 有新的联系人添加了你，更新联系人列表
        QString newContact = json.value("contact").toString();
        requestContacts();  // 重新请求联系人列表

    } else if (type == "history_messages") {
        QString otherUser = json.value("other_user").toString();
        QList<QMap<QString, QString>> messages;

        QJsonArray messagesArray = json.value("messages").toArray();
        for (const QJsonValue& msgValue : messagesArray) {
            QJsonObject msgObj = msgValue.toObject();
            QMap<QString, QString> message;
            message["sender"] = msgObj.value("sender").toString();
            message["message"] = msgObj.value("message").toString();
            message["time"] = msgObj.value("time").toString();
            messages.append(message);
        }

        emit historyMessagesReceived(otherUser, messages);

    } else if (type == "offline_message") {
        QString sender = json.value("sender").toString();
        QString text = json.value("message").toString();
        QString time = json.value("time").toString();

        // 将离线消息作为普通消息处理
        emit messageReceived(sender, m_username, text, time, "private");

    } else if (type == "error") {
        QString error = json.value("text").toString();
        emit errorOccurred(error);
    }
}
