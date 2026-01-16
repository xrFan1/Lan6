#ifndef CHATCLIENT_H
#define CHATCLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QMap>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QDateTime>

class ChatClient : public QObject
{
    Q_OBJECT
public:
    explicit ChatClient(QObject *parent = nullptr);

    bool isConnected() const;
    QString username() const { return m_username; }
    void sendRequest(const QJsonObject &json) { sendJson(json);}

signals:
    void connected();
    void disconnected();
    void loginResponse(bool success, const QString& error);
    void messageReceived(const QString &sender, const QString &receiver,
                         const QString &text, const QString &time, const QString &type);
    void contactsListReceived(const QStringList &contacts);
    void userOnline(const QString &username);
    void userOffline(const QString &username);
    void historyMessagesReceived(const QString &otherUser, const QList<QMap<QString, QString>> &messages);
    void errorOccurred(const QString &error);
    void contactAdded(const QString& contact);

    void onlineUsersReceived(const QStringList &users);

public slots:
    void connectToServer(const QString &host, quint16 port);
    void disconnectFromServer();
    void login(const QString &username, const QString &password);
    void sendMessage(const QString &receiver, const QString &text, const QString &type = "private");
    void requestContacts();
    void addContact(const QString &contact);
    void requestHistory(const QString &otherUser);
    void requestOnlineUsers();

private slots:
    void onConnected();
    void onDisconnected();
    void onReadyRead();
    void onError(QAbstractSocket::SocketError error);

private:
    QTcpSocket *m_socket;
    QString m_username;
    bool m_authenticated;

    void sendJson(const QJsonObject &json);
    void handleJson(const QJsonObject &json);
};

#endif // CHATCLIENT_H
