#include "threadedserver.h"
#include "database.h"
#include "qdir.h"
#include "qfileinfo.h"
#include "qjsonobject.h"
#include <QThread>
#include <QDebug>

ThreadedServer::ThreadedServer(QObject *parent)
    : QTcpServer(parent)
{
    // 初始化内存数据库
    Database::instance();  // 这会创建单例实例
    emit logMessage("内存数据库初始化完成");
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
    qDebug() << "\n=== 服务器处理消息 ===";
    qDebug() << "消息类型:" << type;
    qDebug() << "完整JSON:" << json;
    qDebug() << "发送者:" << (sender ? sender->userName() : "null");

    if (type == "login") {
        QString username = json.value("username").toString();

        // 添加到在线用户列表
        m_clients[username] = sender;
        m_allWorkers.append(sender);  // 确保在 allWorkers 列表中

        // 通知其他用户该用户上线
        QJsonObject onlineMsg;
        onlineMsg["type"] = "user_online";
        onlineMsg["username"] = username;

        // 广播给其他所有用户
        for (ServerWorker* worker : m_allWorkers) {
            if (worker != sender && worker->isAuthenticated()) {
                worker->sendJson(onlineMsg);
                qDebug() << "通知" << worker->userName() << "用户上线:" << username;
            }
        }

        // 发送当前在线用户列表给新登录的用户
        QJsonObject onlineListMsg;
        onlineListMsg["type"] = "online_users";
        QJsonArray onlineUsersArray;

        for (auto it = m_clients.begin(); it != m_clients.end(); ++it) {
            if (it.key() != username) {  // 不包括自己
                onlineUsersArray.append(it.key());
            }
        }
        onlineListMsg["users"] = onlineUsersArray;
        sender->sendJson(onlineListMsg);

        emit logMessage(username + " 登录成功，当前在线用户: " + QString::number(m_clients.size()));

    } else if (type == "message") {
        QString receiver = json.value("receiver").toString();
        QString msgType = json.value("msg_type").toString("private");
        QString senderName = json.value("sender").toString();
        QString text = json.value("text").toString();

        qDebug() << "消息详情 - 发送者:" << senderName;
        qDebug() << "消息详情 - 接收者:" << receiver;
        qDebug() << "消息详情 - 类型:" << msgType;

        emit logMessage("处理消息: " + senderName + " -> " + receiver + " (" + msgType + ")");

        // 添加时间戳
        QJsonObject messageObj = json;
        messageObj["time"] = QDateTime::currentDateTime().toString("hh:mm:ss");

        // 关键：检查接收者是否在线
        qDebug() << "当前在线用户 (" << m_clients.size() << "人):";
        for (auto it = m_clients.begin(); it != m_clients.end(); ++it) {
            qDebug() << "  - " << it.key();
        }

        if (msgType == "group" || receiver == "all") {
            // 群聊：广播给所有在线用户（除了发送者）
            int count = 0;
            for (ServerWorker* worker : m_allWorkers) {
                if (worker != sender && worker->isAuthenticated()) {
                    worker->sendJson(messageObj);
                    count++;
                    qDebug() << "群聊消息发送给:" << worker->userName();
                }
            }
            // 也发给发送者自己（显示在界面上）
            sender->sendJson(messageObj);
            emit logMessage("群聊消息已广播给 " + QString::number(count) + " 个用户");

        } else {
            // 私聊：只发送给特定的接收者
            qDebug() << "处理私聊消息...";
            qDebug() << "查找接收者:" << receiver;

            bool receiverFound = false;

            // 查找接收者
            if (m_clients.contains(receiver)) {
                ServerWorker* receiverWorker = m_clients[receiver];
                if (receiverWorker && receiverWorker != sender) {
                    receiverWorker->sendJson(messageObj);
                    receiverFound = true;
                    qDebug() << "私聊消息已发送给:" << receiver;
                }
            }

            // 总是发送回给发送者（显示在自己界面）
            if (sender) {
                sender->sendJson(messageObj);
                qDebug() << "消息回显给发送者:" << senderName;
            }

            if (!receiverFound) {
                qDebug() << "接收者不在线:" << receiver;
            }
        }

    } else if (type == "get_online_users") {
        // 处理获取在线用户请求
        QString username = json.value("username").toString();
        if (username.isEmpty() && sender) {
            username = sender->userName();
        }

        qDebug() << "处理获取在线用户请求，请求者:" << username;

        if (sender) {
            QJsonObject response;
            response["type"] = "online_users";
            QJsonArray onlineUsersArray;

            int count = 0;
            for (auto it = m_clients.begin(); it != m_clients.end(); ++it) {
                if (it.key() != username) {  // 不包括请求者自己
                    onlineUsersArray.append(it.key());
                    count++;
                }
            }
            response["users"] = onlineUsersArray;

            qDebug() << "发送在线用户列表给" << username << "，共" << count << "人";
            sender->sendJson(response);
        }
    }

    qDebug() << "=== 服务器处理完成 ===\n";
}

void ThreadedServer::handleClientDisconnected(ServerWorker *client)
{
    QString username = client->userName();

    qDebug() << "客户端断开连接:" << username;

    if (!username.isEmpty()) {
        m_clients.remove(username);

        // 从在线用户列表中移除
        Database* db = Database::instance();
        db->removeOnlineUser(username);

        // 从 allWorkers 中移除
        m_allWorkers.removeAll(client);

        // 通知其他用户该用户下线
        QJsonObject offlineMsg;
        offlineMsg["type"] = "user_offline";
        offlineMsg["username"] = username;

        for (ServerWorker* worker : m_allWorkers) {
            if (worker->isAuthenticated()) {
                worker->sendJson(offlineMsg);
            }
        }

        emit logMessage(username + " 已下线，当前在线: " + QString::number(m_clients.size()));
    }
}

void ThreadedServer::handleMessageBroadcast(const QJsonObject &message, ServerWorker *exclude)
{
    broadcastMessage(message, exclude);
}

void ThreadedServer::broadcastMessage(const QJsonObject &message, ServerWorker *exclude)
{
    QString msgType = message.value("type").toString();
    emit logMessage("开始广播消息: " + msgType);

    int count = 0;
    for (ServerWorker* worker : m_allWorkers) {
        if (worker != exclude && worker->isAuthenticated()) {
            worker->sendJson(message);
            count++;
            emit logMessage("消息发送给: " + worker->userName());
        }
    }

    emit logMessage("消息广播完成，共发送给 " + QString::number(count) + " 个用户");
}

void ThreadedServer::sendToUser(const QString &username, const QJsonObject &message)
{
    if (m_clients.contains(username)) {
        m_clients[username]->sendJson(message);
    }
}
