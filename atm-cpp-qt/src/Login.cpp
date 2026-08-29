#include "Login.h"
#include "Signup.h"
#include "AtmMenu.h"
#include "Conn.h"
#include <QFormLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include <QSqlQuery>
#include <QFont>

Login::Login(QWidget* parent) : QWidget(parent) {
    setWindowTitle("ATM Simulator System");
    setFixedWidth(360);

    auto* title = new QLabel("ATM SIMULATOR SYSTEM");
    QFont f = title->font();
    f.setPointSize(16);
    f.setBold(true);
    title->setFont(f);
    title->setAlignment(Qt::AlignCenter);

    cardField = new QLineEdit;
    pinField = new QLineEdit;
    pinField->setEchoMode(QLineEdit::Password);

    auto* form = new QFormLayout;
    form->addRow("Card Number:", cardField);
    form->addRow("PIN:", pinField);

    auto* loginBtn = new QPushButton("Login");
    auto* signupBtn = new QPushButton("New Account / Signup");

    connect(loginBtn, &QPushButton::clicked, this, &Login::onLogin);
    connect(signupBtn, &QPushButton::clicked, this, &Login::onSignup);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(title);
    layout->addLayout(form);
    layout->addWidget(loginBtn);
    layout->addWidget(signupBtn);

    Conn::db(); // ensure DB + tables exist
}

void Login::onLogin() {
    QString card = cardField->text().trimmed();
    QString pin = pinField->text().trimmed();

    if (card.isEmpty() || pin.isEmpty()) {
        QMessageBox::warning(this, "Login", "Please enter card number and PIN.");
        return;
    }

    QSqlQuery q;
    q.prepare("SELECT * FROM login WHERE cardno = ? AND pin = ?");
    q.addBindValue(card);
    q.addBindValue(pin);
    q.exec();

    if (q.next()) {
        auto* menu = new AtmMenu(pin);
        menu->setAttribute(Qt::WA_DeleteOnClose);
        menu->show();
        this->hide();
        connect(menu, &QObject::destroyed, this, [this]() { this->show(); });
    } else {
        QMessageBox::critical(this, "Login Failed", "Invalid card number or PIN.");
    }
}

void Login::onSignup() {
    auto* s = new Signup(this);
    s->setAttribute(Qt::WA_DeleteOnClose);
    s->exec();
}
