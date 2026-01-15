#include "serverworker.h"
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

                emit logMessage("Received from client: " + type);

                // 简化处理，先处理登录
                if (type == "login") {
                    handleLogin(jsonObj);
                } else if (m_authenticated) {
                    if (type == "message") {
                        handleMessage(jsonObj);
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

    // 简化：临时接受所有登录
    m_userName = username;
    m_authenticated = true;

    QJsonObject successMsg;
    successMsg["type"] = "login_response";
    successMsg["success"] = true;
    successMsg["username"] = username;
    sendJson(successMsg);

    emit logMessage(username + " logged in");

    // 简化：暂时不使用数据库
    // Database* db = Database::instance();
    // if (db->userLogin(username, password)) {
    //     ...
    // }
}

void ServerWorker::handleMessage(const QJsonObject &json)
{
    QString receiver = json.value("receiver").toString();
    QString message = json.value("text").toString();
    QString type = json.value("msg_type").toString("private");

    qDebug() << "Message from" << m_userName << "to" << receiver << ":" << message;

    QJsonObject messageObj;
    messageObj["type"] = "message";
    messageObj["sender"] = m_userName;
    messageObj["receiver"] = receiver;
    messageObj["text"] = message;
    messageObj["msg_type"] = type;
    messageObj["time"] = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");

    emit messageBroadcast(messageObj, nullptr);
}
