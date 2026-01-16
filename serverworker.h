#ifndef SERVERWORKER_H
#define SERVERWORKER_H

#include <QObject>
#include <QTcpSocket>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>

class Database;

class ServerWorker : public QObject
{
    Q_OBJECT
public:
    explicit ServerWorker(qintptr socketDescriptor, QObject *parent = nullptr);
    ~ServerWorker();

    QString userName() const;
    void setUserName(const QString& user);
    bool isAuthenticated() const;

    void start();
    void stop();

signals:
    void logMessage(const QString &msg);
    void jsonReceived(ServerWorker *sender, const QJsonObject &docObj);
    void disconnectedFromClient(ServerWorker *client);
    void messageBroadcast(const QJsonObject &message, ServerWorker *exclude);

public slots:
    void sendJson(const QJsonObject &json);

private slots:
    void onReadyRead();
    void onDisconnected();

private:
    QTcpSocket *m_serverSocket;
    qintptr m_socketDescriptor;
    QString m_userName;
    bool m_authenticated;

    void handleLogin(const QJsonObject &json);
    void handleMessage(const QJsonObject &json);
    void handleGetContacts(const QJsonObject &json);
    void handleAddContact(const QJsonObject &json);
    void handleGetHistory(const QJsonObject &json);
    void handleGetOnlineUsers(const QJsonObject &json);
};

#endif // SERVERWORKER_H
