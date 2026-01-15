/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.9.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout_3;
    QLabel *titleLabel;
    QStackedWidget *stackedWidget;
    QWidget *loginPage;
    QGridLayout *gridLayout_2;
    QSpacerItem *verticalSpacer_3;
    QSpacerItem *verticalSpacer_2;
    QSpacerItem *horizontalSpacer;
    QFrame *loginFrame;
    QVBoxLayout *verticalLayout_4;
    QGridLayout *gridLayout_3;
    QSpacerItem *verticalSpacer_4;
    QSpacerItem *horizontalSpacer_3;
    QSpacerItem *horizontalSpacer_4;
    QSpacerItem *verticalSpacer_5;
    QVBoxLayout *verticalLayout;
    QGridLayout *gridLayout;
    QLabel *label;
    QLabel *label_2;
    QLineEdit *serverEdit;
    QLineEdit *usernameEdit;
    QSpacerItem *verticalSpacer;
    QPushButton *loginButton;
    QSpacerItem *horizontalSpacer_2;
    QWidget *chatPage;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout;
    QTextEdit *roomTextEdit;
    QVBoxLayout *rightPanelLayout;
    QLabel *onlineUsersLabel;
    QListWidget *userListWidget;
    QHBoxLayout *userListButtonLayout;
    QPushButton *addContactButton;
    QPushButton *refreshUsersButton;
    QFrame *line;
    QLabel *contactsLabel;
    QListWidget *contactsListWidget;
    QHBoxLayout *horizontalLayout_2;
    QLabel *msgTypeLabel;
    QComboBox *msgTypeComboBox;
    QLabel *receiverLabel;
    QComboBox *receiverComboBox;
    QLineEdit *sayLineEdit;
    QPushButton *sayButton;
    QPushButton *logoutButton;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(895, 639);
        MainWindow->setStyleSheet(QString::fromUtf8("#titleLabel{\n"
"background:white;\n"
"border:none;\n"
"border-bottom:1px solid black;\n"
"padding:5px;\n"
"font:24pt\"\351\273\221\344\275\223\";\n"
"color:rgb(255,255,255);\n"
"background-color:rgba(0,170,127,255);\n"
"}\n"
"\n"
"#mainFrame{\n"
"border:none;\n"
"background:white;\n"
"}\n"
"\n"
"#loginFrame{\n"
"background:qlineargardlient(x1:0,y1:0,x2:0,y2:1,stop:0#ddf,stop:1#aaf);\n"
"border:1px solid gray;\n"
"padding:10px;\n"
"border-radius:25px;\n"
"}"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout_3 = new QVBoxLayout(centralwidget);
        verticalLayout_3->setObjectName("verticalLayout_3");
        titleLabel = new QLabel(centralwidget);
        titleLabel->setObjectName("titleLabel");
        titleLabel->setStyleSheet(QString::fromUtf8("#titleLabel{\n"
"background:white;\n"
"border:none;\n"
"border-bottom:1px solid black;\n"
"padding:5px;\n"
"font:24pt\"\351\273\221\344\275\223\";\n"
"color:rgb(255,255,255);\n"
"background-color:rgba(0,170,127,255);\n"
"}\n"
"\n"
"#mainFrame{\n"
"border:none;\n"
"background:white;\n"
"}\n"
"\n"
"#loginFrame{\n"
"background:qlineargardlient(x1:0,y1:0,x2:0,y2:1,stop:0#ddf,stop:1#aaf);\n"
"border:1px solid gray;\n"
"padding:10px;\n"
"border-radius:25px;\n"
"}"));

        verticalLayout_3->addWidget(titleLabel);

        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");
        loginPage = new QWidget();
        loginPage->setObjectName("loginPage");
        gridLayout_2 = new QGridLayout(loginPage);
        gridLayout_2->setObjectName("gridLayout_2");
        verticalSpacer_3 = new QSpacerItem(20, 160, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);

        gridLayout_2->addItem(verticalSpacer_3, 2, 1, 1, 1);

        verticalSpacer_2 = new QSpacerItem(40, 160, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);

        gridLayout_2->addItem(verticalSpacer_2, 0, 1, 1, 1);

        horizontalSpacer = new QSpacerItem(230, 20, QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Minimum);

        gridLayout_2->addItem(horizontalSpacer, 1, 0, 1, 1);

        loginFrame = new QFrame(loginPage);
        loginFrame->setObjectName("loginFrame");
        loginFrame->setFrameShape(QFrame::Shape::StyledPanel);
        loginFrame->setFrameShadow(QFrame::Shadow::Raised);
        verticalLayout_4 = new QVBoxLayout(loginFrame);
        verticalLayout_4->setObjectName("verticalLayout_4");
        gridLayout_3 = new QGridLayout();
        gridLayout_3->setObjectName("gridLayout_3");
        verticalSpacer_4 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        gridLayout_3->addItem(verticalSpacer_4, 0, 1, 1, 1);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout_3->addItem(horizontalSpacer_3, 1, 0, 1, 1);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout_3->addItem(horizontalSpacer_4, 1, 3, 1, 1);

        verticalSpacer_5 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        gridLayout_3->addItem(verticalSpacer_5, 3, 1, 1, 1);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        gridLayout = new QGridLayout();
        gridLayout->setObjectName("gridLayout");
        label = new QLabel(loginFrame);
        label->setObjectName("label");

        gridLayout->addWidget(label, 1, 0, 1, 1);

        label_2 = new QLabel(loginFrame);
        label_2->setObjectName("label_2");

        gridLayout->addWidget(label_2, 0, 0, 1, 1);

        serverEdit = new QLineEdit(loginFrame);
        serverEdit->setObjectName("serverEdit");

        gridLayout->addWidget(serverEdit, 0, 1, 1, 1);

        usernameEdit = new QLineEdit(loginFrame);
        usernameEdit->setObjectName("usernameEdit");

        gridLayout->addWidget(usernameEdit, 1, 1, 1, 1);


        verticalLayout->addLayout(gridLayout);

        verticalSpacer = new QSpacerItem(20, 13, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);

        verticalLayout->addItem(verticalSpacer);

        loginButton = new QPushButton(loginFrame);
        loginButton->setObjectName("loginButton");

        verticalLayout->addWidget(loginButton);


        gridLayout_3->addLayout(verticalLayout, 1, 1, 1, 1);


        verticalLayout_4->addLayout(gridLayout_3);


        gridLayout_2->addWidget(loginFrame, 1, 1, 1, 1);

        horizontalSpacer_2 = new QSpacerItem(230, 20, QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Minimum);

        gridLayout_2->addItem(horizontalSpacer_2, 1, 2, 1, 1);

        stackedWidget->addWidget(loginPage);
        chatPage = new QWidget();
        chatPage->setObjectName("chatPage");
        verticalLayout_2 = new QVBoxLayout(chatPage);
        verticalLayout_2->setObjectName("verticalLayout_2");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        roomTextEdit = new QTextEdit(chatPage);
        roomTextEdit->setObjectName("roomTextEdit");
        roomTextEdit->setMinimumSize(QSize(0, 0));
        roomTextEdit->setMaximumSize(QSize(16777215, 16777215));

        horizontalLayout->addWidget(roomTextEdit);

        rightPanelLayout = new QVBoxLayout();
        rightPanelLayout->setObjectName("rightPanelLayout");
        onlineUsersLabel = new QLabel(chatPage);
        onlineUsersLabel->setObjectName("onlineUsersLabel");
        onlineUsersLabel->setAlignment(Qt::AlignCenter);
        onlineUsersLabel->setStyleSheet(QString::fromUtf8("font-weight: bold; background-color: #e0e0e0; padding: 5px;"));

        rightPanelLayout->addWidget(onlineUsersLabel);

        userListWidget = new QListWidget(chatPage);
        userListWidget->setObjectName("userListWidget");
        userListWidget->setMinimumSize(QSize(150, 0));
        userListWidget->setMaximumSize(QSize(200, 16777215));
        userListWidget->setSelectionMode(QAbstractItemView::SingleSelection);

        rightPanelLayout->addWidget(userListWidget);

        userListButtonLayout = new QHBoxLayout();
        userListButtonLayout->setObjectName("userListButtonLayout");
        addContactButton = new QPushButton(chatPage);
        addContactButton->setObjectName("addContactButton");

        userListButtonLayout->addWidget(addContactButton);

        refreshUsersButton = new QPushButton(chatPage);
        refreshUsersButton->setObjectName("refreshUsersButton");

        userListButtonLayout->addWidget(refreshUsersButton);


        rightPanelLayout->addLayout(userListButtonLayout);

        line = new QFrame(chatPage);
        line->setObjectName("line");
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);

        rightPanelLayout->addWidget(line);

        contactsLabel = new QLabel(chatPage);
        contactsLabel->setObjectName("contactsLabel");
        contactsLabel->setAlignment(Qt::AlignCenter);
        contactsLabel->setStyleSheet(QString::fromUtf8("font-weight: bold; background-color: #e0e0e0; padding: 5px;"));

        rightPanelLayout->addWidget(contactsLabel);

        contactsListWidget = new QListWidget(chatPage);
        contactsListWidget->setObjectName("contactsListWidget");
        contactsListWidget->setMinimumSize(QSize(150, 100));
        contactsListWidget->setMaximumSize(QSize(200, 16777215));

        rightPanelLayout->addWidget(contactsListWidget);


        horizontalLayout->addLayout(rightPanelLayout);


        verticalLayout_2->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        msgTypeLabel = new QLabel(chatPage);
        msgTypeLabel->setObjectName("msgTypeLabel");

        horizontalLayout_2->addWidget(msgTypeLabel);

        msgTypeComboBox = new QComboBox(chatPage);
        msgTypeComboBox->addItem(QString());
        msgTypeComboBox->addItem(QString());
        msgTypeComboBox->setObjectName("msgTypeComboBox");

        horizontalLayout_2->addWidget(msgTypeComboBox);

        receiverLabel = new QLabel(chatPage);
        receiverLabel->setObjectName("receiverLabel");

        horizontalLayout_2->addWidget(receiverLabel);

        receiverComboBox = new QComboBox(chatPage);
        receiverComboBox->setObjectName("receiverComboBox");
        receiverComboBox->setEditable(true);
        receiverComboBox->setMinimumWidth(120);

        horizontalLayout_2->addWidget(receiverComboBox);

        sayLineEdit = new QLineEdit(chatPage);
        sayLineEdit->setObjectName("sayLineEdit");

        horizontalLayout_2->addWidget(sayLineEdit);

        sayButton = new QPushButton(chatPage);
        sayButton->setObjectName("sayButton");
        sayButton->setMinimumWidth(60);

        horizontalLayout_2->addWidget(sayButton);

        logoutButton = new QPushButton(chatPage);
        logoutButton->setObjectName("logoutButton");
        logoutButton->setMinimumWidth(80);

        horizontalLayout_2->addWidget(logoutButton);


        verticalLayout_2->addLayout(horizontalLayout_2);

        stackedWidget->addWidget(chatPage);

        verticalLayout_3->addWidget(stackedWidget);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        stackedWidget->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\350\201\212\345\244\251\345\256\244\345\256\242\346\210\267\347\253\257", nullptr));
        titleLabel->setText(QCoreApplication::translate("MainWindow", "\346\250\212\351\221\253\350\225\212\347\232\204\350\201\212\345\244\251\345\256\244", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "\346\230\265\347\247\260", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "\346\234\215\345\212\241\345\231\250\345\234\260\345\235\200", nullptr));
        serverEdit->setText(QCoreApplication::translate("MainWindow", "127.0.0.1", nullptr));
        usernameEdit->setText(QCoreApplication::translate("MainWindow", "Fxr", nullptr));
        loginButton->setText(QCoreApplication::translate("MainWindow", "\347\231\273\345\275\225\350\201\212\345\244\251\345\256\244", nullptr));
        onlineUsersLabel->setText(QCoreApplication::translate("MainWindow", "\345\234\250\347\272\277\347\224\250\346\210\267", nullptr));
        addContactButton->setText(QCoreApplication::translate("MainWindow", "\346\267\273\345\212\240\350\201\224\347\263\273\344\272\272", nullptr));
#if QT_CONFIG(tooltip)
        addContactButton->setToolTip(QCoreApplication::translate("MainWindow", "\345\260\206\351\200\211\344\270\255\347\232\204\347\224\250\346\210\267\346\267\273\345\212\240\345\210\260\350\201\224\347\263\273\344\272\272\345\210\227\350\241\250", nullptr));
#endif // QT_CONFIG(tooltip)
        refreshUsersButton->setText(QCoreApplication::translate("MainWindow", "\345\210\267\346\226\260", nullptr));
#if QT_CONFIG(tooltip)
        refreshUsersButton->setToolTip(QCoreApplication::translate("MainWindow", "\345\210\267\346\226\260\345\234\250\347\272\277\347\224\250\346\210\267\345\210\227\350\241\250", nullptr));
#endif // QT_CONFIG(tooltip)
        contactsLabel->setText(QCoreApplication::translate("MainWindow", "\346\210\221\347\232\204\350\201\224\347\263\273\344\272\272", nullptr));
        msgTypeLabel->setText(QCoreApplication::translate("MainWindow", "\347\261\273\345\236\213:", nullptr));
        msgTypeComboBox->setItemText(0, QCoreApplication::translate("MainWindow", "\347\276\244\350\201\212", nullptr));
        msgTypeComboBox->setItemText(1, QCoreApplication::translate("MainWindow", "\347\247\201\350\201\212", nullptr));

        receiverLabel->setText(QCoreApplication::translate("MainWindow", "\346\216\245\346\224\266\350\200\205:", nullptr));
        receiverComboBox->setPlaceholderText(QCoreApplication::translate("MainWindow", "\351\200\211\346\213\251\346\210\226\350\276\223\345\205\245\347\224\250\346\210\267\345\220\215", nullptr));
        sayLineEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\350\276\223\345\205\245\346\266\210\346\201\257\345\206\205\345\256\271...", nullptr));
        sayButton->setText(QCoreApplication::translate("MainWindow", "\345\217\221\351\200\201", nullptr));
        logoutButton->setText(QCoreApplication::translate("MainWindow", "\351\200\200\345\207\272\347\231\273\345\275\225", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
