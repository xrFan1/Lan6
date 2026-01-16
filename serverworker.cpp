#include "serverworker.h"
#include "database.h"
#include <QDataStream>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include <QDebug>
#include <QDateTime>

ServerWorker::ServerWorker(qintptr socketDescriptor, QObject *parent)
    : QObject(parent)
    , m_serverSocket(nullptr)
    , m_socketDescriptor(socketDescriptor)
    , m_userName("")
    , m_authenticated(false)
{
    m_serverSocket = new QTcpSocket();

    if (!m_serverSocket->setSocketDescriptor(socketDescriptor)) {
        qDebug() << "Failed to set socket descriptor";
        m_serverSocket->deleteLater();
        m_serverSocket = nullptr;
        return;
    }

    connect(m_serverSocket, &QTcpSocket::readyRead, this, &ServerWorker::onReadyRead);
    connect(m_serverSocket, &QTcpSocket::disconnected, this, &ServerWorker::onDisconnected);

    qDebug() << "ServerWorker created for socket:" << socketDescriptor;
}

ServerWorker::~ServerWorker()
{
    if (m_serverSocket) {
        m_serverSocket->close();
        m_serverSocket->deleteLater();
    }
}

bool ServerWorker::isAuthenticated() const
{
    return m_authenticated;
}

QString ServerWorker::userName() const
{
    return m_userName;
}

void ServerWorker::setUserName(const QString& user)
{
    m_userName = user;
}

void ServerWorker::start()
{
    qDebug() << "ServerWorker started";
}

void ServerWorker::handleGetContacts(const QJsonObject &json)
{
    Q_UNUSED(json);

    Database* db = Database::instance();
    QVector<QString> contacts = db->getContacts(m_userName);

    QJsonObject response;
    response["type"] = "contacts_list";

    QJsonArray contactsArray;
    for (const QString& contact : contacts) {
        contactsArray.append(contact);
    }

    response["contacts"] = contactsArray;
    sendJson(response);

    emit logMessage("Sent contacts list to " + m_userName);
}

void ServerWorker::stop()
{
    if (m_serverSocket) {
        m_serverSocket->disconnectFromHost();
    }
}

void ServerWorker::onReadyRead()
{
    if (!m_serverSocket) return;

    QByteArray jsonData;
    QDataStream socketStream(m_serverSocket);
    socketStream.setVersion(QDataStream::Qt_5_12);

    while (true) {
        socketStream.startTransaction();
        socketStream >> jsonData;

        if (socketStream.commitTransaction()) {
            QJsonParseError parseError;
            const QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData, &parseError);

            if (parseError.error == QJsonParseError::NoError && jsonDoc.isObject()) {
                const QJsonObject jsonObj = jsonDoc.object();
                const QString type = jsonObj.value("type").toString();

                emit logMessage("收到客户端消息: " + type);

                // 根据消息类型分发处理
                if (type == "login") {
                    handleLogin(jsonObj);
                } else if (m_authenticated) {
                    if (type == "message") {
                        handleMessage(jsonObj);
                    } else if (type == "add_contact") {
                        handleAddContact(jsonObj);
                    } else if (type == "get_contacts") {
                        handleGetContacts(jsonObj);
                    } else if (type == "get_history") {
                        handleGetHistory(jsonObj);
                    } else if (type == "get_online_users") {  // 添加这行
                        handleGetOnlineUsers(jsonObj);        // 添加这行
                    }
                } else {
                    QJsonObject errorMsg;
                    errorMsg["type"] = "error";
                    errorMsg["text"] = "请先登录";
                    sendJson(errorMsg);
                }
            }
        } else {
            break;
        }
    }
}

void ServerWorker::handleGetOnlineUsers(const QJsonObject &json)
{
    Q_UNUSED(json);  // 这个请求不需要参数

    // 这个函数应该由 ThreadedServer 来处理更合适
    // 但我们可以通过发射信号让 ThreadedServer 处理
    QJsonObject request;
    request["type"] = "get_online_users";
    request["username"] = m_userName;

    emit jsonReceived(this, request);
}

void ServerWorker::onDisconnected()
{
    emit logMessage("Client disconnected: " + m_userName);
    emit disconnectedFromClient(this);
    deleteLater();
}

void ServerWorker::sendJson(const QJsonObject &json)
{
    if (!m_serverSocket || m_serverSocket->state() != QAbstractSocket::ConnectedState) {
        return;
    }

    const QByteArray jsonData = QJsonDocument(json).toJson(QJsonDocument::Compact);
    QDataStream socketStream(m_serverSocket);
    socketStream.setVersion(QDataStream::Qt_5_12);
    socketStream << jsonData;
}

void ServerWorker::handleLogin(const QJsonObject &json)
{
    QString username = json.value("username").toString();
    QString password = json.value("password").toString();

    qDebug() << "Login attempt:" << username;

    // 使用数据库验证
    Database* db = Database::instance();

    QJsonObject response;
    response["type"] = "login_response";

    if (db->userLogin(username, password)) {
        m_userName = username;
        m_authenticated = true;

        response["success"] = true;
        response["username"] = username;

        // 发送离线消息
        QVector<QMap<QString, QString>> offlineMsgs = db->getOfflineMessages(username);
        if (!offlineMsgs.isEmpty()) {
            for (const auto& msg : offlineMsgs) {
                QJsonObject offlineMsg;
                offlineMsg["type"] = "offline_message";
                offlineMsg["sender"] = msg["sender"];
                offlineMsg["message"] = msg["message"];
                offlineMsg["time"] = msg["time"];
                sendJson(offlineMsg);
            }
        }

        emit logMessage(username + " logged in successfully");
    } else {
        response["success"] = false;
        response["error"] = "用户名或密码错误";

        emit logMessage("Login failed for " + username);
    }

    sendJson(response);

    // 通知服务器用户登录成功
    if (m_authenticated) {
        QJsonObject notifyJson;
        notifyJson["type"] = "login_success";
        notifyJson["username"] = username;
        emit jsonReceived(this, notifyJson);
    }
}

void ServerWorker::handleMessage(const QJsonObject &json)
{
    QString receiver = json.value("receiver").toString();
    QString message = json.value("text").toString();
    QString type = json.value("msg_type").toString("private");

    qDebug() << "ServerWorker处理消息 - 发送者:" << m_userName
             << "接收者:" << receiver
             << "类型:" << type
             << "内容:" << message;

    // 保存消息到数据库
    Database* db = Database::instance();
    db->saveMessage(m_userName, receiver, message, type);

    // 构造完整的消息对象
    QJsonObject messageObj;
    messageObj["type"] = "message";
    messageObj["sender"] = m_userName;
    messageObj["receiver"] = receiver;
    messageObj["text"] = message;
    messageObj["msg_type"] = type;

    // 确保时间戳正确设置
    QString currentTime = QDateTime::currentDateTime().toString("hh:mm:ss");
    messageObj["time"] = currentTime;

    qDebug() << "消息时间戳:" << currentTime;

    // 只发射一个信号，避免重复
    emit jsonReceived(this, messageObj);
    emit logMessage("消息已发送到服务器");
}

void ServerWorker::handleAddContact(const QJsonObject &json)
{
    QString contactName = json.value("contact").toString();

    // 检查联系人是否存在
    Database* db = Database::instance();
    // 简化：暂时只检查是否在线
    QJsonObject response;
    response["type"] = "add_contact_response";

    // 在实际应用中，这里应该检查数据库中的用户表
    if (contactName.isEmpty() || contactName == m_userName) {
        response["success"] = false;
        response["error"] = "无效的联系人";
    } else {
        // 添加到数据库
        if (db->addContact(m_userName, contactName)) {
            response["success"] = true;
            response["contact"] = contactName;

            emit logMessage(m_userName + " added contact: " + contactName);
        } else {
            response["success"] = false;
            response["error"] = "添加联系人失败";
        }
    }

    sendJson(response);
}

void ServerWorker::handleGetHistory(const QJsonObject &json)
{
    QString otherUser = json.value("other_user").toString();

    if (otherUser.isEmpty()) {
        return;
    }

    Database* db = Database::instance();
    QVector<QMap<QString, QString>> history = db->getHistoryMessages(m_userName, otherUser, 50);

    QJsonObject response;
    response["type"] = "history_messages";
    response["other_user"] = otherUser;

    QJsonArray messagesArray;
    for (const auto& msg : history) {
        QJsonObject msgObj;
        msgObj["sender"] = msg["sender"];
        msgObj["receiver"] = msg["receiver"];
        msgObj["message"] = msg["message"];
        msgObj["time"] = msg["time"];
        msgObj["type"] = msg["type"];
        messagesArray.append(msgObj);
    }

    response["messages"] = messagesArray;
    sendJson(response);

    emit logMessage("发送历史消息给 " + m_userName + ": " + QString::number(history.size()) + " 条");
}
