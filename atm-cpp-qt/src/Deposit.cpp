#include "Deposit.h"
#include "Utils.h"
#include <QFormLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QMessageBox>

Deposit::Deposit(const QString& p, QWidget* parent) : QDialog(parent), pin(p) {
    setWindowTitle("Deposit");
    amountField = new QLineEdit;

    auto* form = new QFormLayout;
    form->addRow("Amount to deposit:", amountField);

    auto* btn = new QPushButton("Deposit");
    connect(btn, &QPushButton::clicked, this, &Deposit::onDeposit);

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(btn);
}

void Deposit::onDeposit() {
    bool ok;
    double amount = amountField->text().toDouble(&ok);
    if (!ok || amount <= 0) {
        QMessageBox::warning(this, "Deposit", "Please enter a valid amount.");
        return;
    }
    recordTransaction(pin, "Deposit", amount);
    QMessageBox::information(this, "Deposit",
        QString("Rs. %1 deposited successfully.\nNew balance: Rs. %2")
            .arg(amount).arg(getBalance(pin)));
    accept();
}
