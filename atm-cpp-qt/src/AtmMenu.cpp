#include "AtmMenu.h"
#include "Deposit.h"
#include "Withdrawl.h"
#include "BalanceEnquiry.h"
#include "MiniStatement.h"
#include "FastCash.h"
#include "Pin.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QFont>

AtmMenu::AtmMenu(const QString& p, QWidget* parent) : QWidget(parent), pin(p) {
    setWindowTitle("ATM Menu");
    setFixedWidth(300);

    auto* title = new QLabel("Welcome — choose a transaction");
    QFont f = title->font(); f.setBold(true); title->setFont(f);

    auto* depositBtn = new QPushButton("Deposit");
    auto* withdrawBtn = new QPushButton("Withdrawl");
    auto* balanceBtn = new QPushButton("Balance Enquiry");
    auto* statementBtn = new QPushButton("Mini Statement");
    auto* fastCashBtn = new QPushButton("Fast Cash");
    auto* pinBtn = new QPushButton("Change PIN");
    auto* logoutBtn = new QPushButton("Logout");

    connect(depositBtn, &QPushButton::clicked, this, &AtmMenu::onDeposit);
    connect(withdrawBtn, &QPushButton::clicked, this, &AtmMenu::onWithdraw);
    connect(balanceBtn, &QPushButton::clicked, this, &AtmMenu::onBalance);
    connect(statementBtn, &QPushButton::clicked, this, &AtmMenu::onMiniStatement);
    connect(fastCashBtn, &QPushButton::clicked, this, &AtmMenu::onFastCash);
    connect(pinBtn, &QPushButton::clicked, this, &AtmMenu::onChangePin);
    connect(logoutBtn, &QPushButton::clicked, this, &QWidget::close);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(title);
    layout->addWidget(depositBtn);
    layout->addWidget(withdrawBtn);
    layout->addWidget(balanceBtn);
    layout->addWidget(statementBtn);
    layout->addWidget(fastCashBtn);
    layout->addWidget(pinBtn);
    layout->addWidget(logoutBtn);
}

void AtmMenu::onDeposit() {
    Deposit d(pin, this);
    d.exec();
}

void AtmMenu::onWithdraw() {
    Withdrawl w(pin, this);
    w.exec();
}

void AtmMenu::onBalance() {
    BalanceEnquiry b(pin, this);
    b.exec();
}

void AtmMenu::onMiniStatement() {
    MiniStatement m(pin, this);
    m.exec();
}

void AtmMenu::onFastCash() {
    FastCash fc(pin, this);
    fc.exec();
}

void AtmMenu::onChangePin() {
    Pin p(pin, this);
    if (p.exec() == QDialog::Accepted) {
        close(); // pin changed -> force re-login, like the original flow
    }
}
