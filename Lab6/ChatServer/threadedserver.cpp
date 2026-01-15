#include "threadedserver.h"
#include "database.h"
#include "qjsonobject.h"
#include <QThread>
#include <QDebug>

ThreadedServer::ThreadedServer(QObject *parent)
    : QTcpServer(parent)
{
    // 初始化数据库
    Database::instance()->initDatabase();
}

ThreadedServer::~ThreadedServer()
{
    stopServer();
}

bool ThreadedServer::startServer(quint16 port)
{
    if (!listen(QHostAddress::Any, port)) {
        emit logMessage("Failed to start server: " + errorString());
        return false;
    }

    emit logMessage("Server started on port " + QString::number(port));
    return true;
}

void ThreadedServer::stopServer()
{
    close();

    for (ServerWorker* worker : m_allWorkers) {
        worker->stop();
    }

    m_clients.clear();
    m_allWorkers.clear();

    emit logMessage("Server stopped");
}

void ThreadedServer::incomingConnection(qintptr socketDescriptor)
{
    QThread* thread = new QThread();
    ServerWorker* worker = new ServerWorker(socketDescriptor,nullptr);

    worker->moveToThread(thread);

    connect(thread, &QThread::started, worker, &ServerWorker::start);
    connect(worker, &ServerWorker::disconnectedFromClient, this, &ThreadedServer::handleClientDisconnected);
    connect(worker, &ServerWorker::jsonReceived, this, &ThreadedServer::handleJsonReceived);
    connect(worker, &ServerWorker::messageBroadcast, this, &ThreadedServer::handleMessageBroadcast);
    connect(worker, &ServerWorker::logMessage, this, &ThreadedServer::logMessage);

    connect(worker, &ServerWorker::destroyed, thread, &QThread::quit);
    connect(thread, &QThread::finished, thread, &QThread::deleteLater);

    m_allWorkers.append(worker);
    thread->start();

    emit logMessage("New client connected, thread created");
}

void ThreadedServer::handleJsonReceived(ServerWorker *sender, const QJsonObject &json)
{
    QString type = json.value("type").toString();
    Q_UNUSED(sender);
    if (type == "login") {
        // 登录处理在ServerWorker中完成
    } else if (type == "message") {
        QString receiver = json.value("receiver").toString();
        QString msgType = json.value("msg_type").toString("private");

        if (msgType == "private") {
            // 私聊消息
            if (m_clients.contains(receiver)) {
                // 在线用户，直接发送
                sendToUser(receiver, json);
            } else {
                // 离线消息已经保存到数据库
                emit logMessage("Message saved as offline for " + receiver);
            }

            // 也发送回给自己（确认发送成功）
            sendToUser(sender->userName(), json);
        } else if (msgType == "group") {
            // 群聊消息，广播给所有用户
            broadcastMessage(json, sender);
        }
    }
}

void ThreadedServer::handleClientDisconnected(ServerWorker *client)
{
    if (!client->userName().isEmpty()) {
        m_clients.remove(client->userName());

        // 通知其他用户该用户下线
        QJsonObject offlineMsg;
        offlineMsg["type"] = "user_offline";
        offlineMsg["username"] = client->userName();
        broadcastMessage(offlineMsg);
    }

    m_allWorkers.removeAll(client);
    emit logMessage("Client removed: " + client->userName());
}

void ThreadedServer::handleMessageBroadcast(const QJsonObject &message, ServerWorker *exclude)
{
    broadcastMessage(message, exclude);
}

void ThreadedServer::broadcastMessage(const QJsonObject &message, ServerWorker *exclude)
{
    for (ServerWorker* worker : m_allWorkers) {
        if (worker != exclude && worker->isAuthenticated()) {
            worker->sendJson(message);
        }
    }
}

void ThreadedServer::sendToUser(const QString &username, const QJsonObject &message)
{
    if (m_clients.contains(username)) {
        m_clients[username]->sendJson(message);
    }
}
