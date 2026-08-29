#include "Withdrawl.h"
#include "Utils.h"
#include <QFormLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QMessageBox>

Withdrawl::Withdrawl(const QString& p, QWidget* parent) : QDialog(parent), pin(p) {
    setWindowTitle("Withdrawl");
    amountField = new QLineEdit;

    auto* form = new QFormLayout;
    form->addRow("Amount to withdraw:", amountField);

    auto* btn = new QPushButton("Withdraw");
    connect(btn, &QPushButton::clicked, this, &Withdrawl::onWithdraw);

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(btn);
}

void Withdrawl::onWithdraw() {
    bool ok;
    double amount = amountField->text().toDouble(&ok);
    if (!ok || amount <= 0) {
        QMessageBox::warning(this, "Withdrawl", "Please enter a valid amount.");
        return;
    }
    if (amount > getBalance(pin)) {
        QMessageBox::critical(this, "Withdrawl", "Insufficient balance.");
        return;
    }
    recordTransaction(pin, "Withdrawl", amount);
    QMessageBox::information(this, "Withdrawl",
        QString("Rs. %1 withdrawn successfully.\nNew balance: Rs. %2")
            .arg(amount).arg(getBalance(pin)));
    accept();
}
