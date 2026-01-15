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
    message["receiver"] = receiver;
    message["text"] = text;
    message["msg_type"] = type;

    sendJson(message);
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

    if (type == "login_response") {
        bool success = json.value("success").toBool();

        if (success) {
            m_authenticated = true;
            m_username = json.value("username").toString();
            emit loginResponse(true, "");

            // 登录成功后请求联系人列表
            requestContacts();
        } else {
            QString error = json.value("error").toString();
            emit loginResponse(false, error);
        }
    } else if (type == "message") {
        QString sender = json.value("sender").toString();
        QString receiver = json.value("receiver").toString();
        QString text = json.value("text").toString();
        QString msgTime = json.value("time").toString();
        QString msgType = json.value("msg_type").toString("private");

        emit messageReceived(sender, receiver, text, msgTime, msgType);
    } else if (type == "contacts_list") {
        QStringList contacts;
        QJsonArray contactsArray = json.value("contacts").toArray();

        for (const QJsonValue& contact : contactsArray) {
            contacts.append(contact.toString());
        }

        emit contactsListReceived(contacts);
    } else if (type == "user_online") {
        QString username = json.value("username").toString();
        emit userOnline(username);
    } else if (type == "user_offline") {
        QString username = json.value("username").toString();
        emit userOffline(username);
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
