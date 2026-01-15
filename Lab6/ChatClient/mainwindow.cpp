#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QHostAddress>
#include <QJsonValue>
#include <QJsonObject>
#include <QMessageBox>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_chatClient(new ChatClient(this))
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentWidget(ui->loginPage);
    m_chatClient = new ChatClient(this);

    connect(m_chatClient, &ChatClient::connected, this, &MainWindow::connectedToServer);
    connect(m_chatClient, &ChatClient::loginResponse, this, &MainWindow::loginResponse);
    connect(m_chatClient, &ChatClient::messageReceived, this, &MainWindow::messageReceived);


}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_loginButton_clicked()
{
    QString server = ui->serverEdit->text();
    if (server.isEmpty()) {
        server = "127.0.0.1";
    }

    // 修改这里：使用QString而不是QHostAddress
    m_chatClient->connectToServer(server, 1967);
}


void MainWindow::on_sayButton_clicked()
{
    QString message = ui->sayLineEdit->text();
    if (!message.isEmpty()) {
        // 简化：先发送给"all"
        m_chatClient->sendMessage("all", message, "group");
        ui->sayLineEdit->clear();

        ui->roomTextEdit->append("[我] " + message);
    }
}


void MainWindow::on_logoutButton_clicked()
{
    m_chatClient->disconnectFromServer();
    ui->stackedWidget->setCurrentWidget(ui->loginPage);
    ui->roomTextEdit->clear();

}


void MainWindow::connectedToServer()
{
    qDebug() << "Connected to server";

    QString username = ui->usernameEdit->text();
    if (username.isEmpty()) {
        username = "Guest";
        ui->usernameEdit->setText(username);
    }

    // 简化：使用固定密码
    m_chatClient->login(username, "123456");

}

void MainWindow::loginResponse(bool success, const QString& error)
{
    qDebug() << "登录响应:" << success << error;

    if (success) {
        ui->stackedWidget->setCurrentWidget(ui->chatPage);
        ui->roomTextEdit->append("登录成功！");
    } else {
        QMessageBox::warning(this, "登录失败", error);
        m_chatClient->disconnectFromServer();
    }
}

void MainWindow::messageReceived(const QString &sender, const QString &receiver,
                                 const QString &text, const QString &time, const QString &type)
{
    Q_UNUSED(time);
    Q_UNUSED(type);

    QString displayText;
    if (receiver == "all") {
        displayText = QString("[群聊] %1: %2").arg(sender).arg(text);
    } else {
        displayText = QString("[私聊] %1 → %2: %3").arg(sender).arg(receiver).arg(text);
    }

    ui->roomTextEdit->append(displayText);
}

void MainWindow::jsonReceived(const QJsonObject &docObj)
{
    const QJsonValue typeVal = docObj.value("type");
    if(typeVal.isNull() || !typeVal.isString())
        return;

    if(typeVal.toString().compare("message",Qt::CaseInsensitive) == 0){
        const QJsonValue textVal = docObj.value("text");
        const QJsonValue senderVal = docObj.value("sender");

        if(textVal.isNull() || !textVal.isString())
            return;


        if(senderVal.isNull() || !senderVal.isString())
            return;

        QString receiver = docObj.value("receiver").toString("all");
        QString time = docObj.value("time").toString(QDateTime::currentDateTime().toString("hh:mm:ss"));
        QString msgType = docObj.value("msg_type").toString("private");

        messageReceived(senderVal.toString(), receiver, textVal.toString(), time, msgType);

    }else if(typeVal.toString().compare("newuser",Qt::CaseInsensitive) == 0){
        const QJsonValue userNameVal = docObj.value("username");
        if(userNameVal.isNull() || !userNameVal.isString())
            return;

        userJoined(userNameVal.toString());

    }else if(typeVal.toString().compare("newuser",Qt::CaseInsensitive) == 0){
        const QJsonValue userNameVal = docObj.value("username");
        if(userNameVal.isNull() || !userNameVal.isString())
            return;

        userJoined(userNameVal.toString());
    }else if(typeVal.toString().compare("userdisconnerted",Qt::CaseInsensitive) == 0){
        const QJsonValue userNameVal = docObj.value("username");
        if(userNameVal.isNull() || !userNameVal.isString())
            return;

        userLeft(userNameVal.toString());
    }else if(typeVal.toString().compare("userlist",
                                          Qt::CaseInsensitive) == 0){

        const QJsonValue userlistVal = docObj.value("userlist");
        if(userlistVal.isNull() || !userlistVal.isString())
            return;

        qDebug() << userlistVal.toVariant().toStringList();
        userListReceived(userlistVal.toVariant().toStringList());

    }
}

void MainWindow::userJoined(const QString &user)
{
    ui->userListWidget->addItem(user);
}

void MainWindow::userLeft(const QString &user)
{
    for(auto aItem:ui->userListWidget->findItems(user,Qt::MatchExactly)){
        qDebug("remove");
        ui->userListWidget->removeItemWidget(aItem);
        delete aItem;
    }
}

void MainWindow::userListReceived(const QStringList &list)
{
    ui->userListWidget->clear();
    ui->userListWidget->addItems(list);
}

