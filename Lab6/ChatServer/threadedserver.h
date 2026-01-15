#ifndef THREADEDSERVER_H
#define THREADEDSERVER_H

#include <QObject>
#include <QTcpServer>
#include <QThread>
#include <QMap>
#include "serverworker.h"

class ThreadedServer : public QTcpServer
{
    Q_OBJECT
public:
    explicit ThreadedServer(QObject *parent = nullptr);
    ~ThreadedServer();

    bool startServer(quint16 port);
    void stopServer();

    void broadcastMessage(const QJsonObject &message, ServerWorker *exclude = nullptr);

signals:
    void logMessage(const QString &msg);

protected:
    void incomingConnection(qintptr socketDescriptor) override;

private slots:
    void handleJsonReceived(ServerWorker *sender, const QJsonObject &json);
    void handleClientDisconnected(ServerWorker *client);
    void handleMessageBroadcast(const QJsonObject &message, ServerWorker *exclude);

private:
    QMap<QString, ServerWorker*> m_clients;  // username -> worker
    QList<ServerWorker*> m_allWorkers;

    void sendToUser(const QString &username, const QJsonObject &message);
};

#endif // THREADEDSERVER_H
