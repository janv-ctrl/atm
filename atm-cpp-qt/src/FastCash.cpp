#include "FastCash.h"
#include "Utils.h"
#include <QVBoxLayout>
#include <QGridLayout>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>

FastCash::FastCash(const QString& p, QWidget* parent) : QDialog(parent), pin(p) {
    setWindowTitle("Fast Cash");

    auto* label = new QLabel("Select an amount:");
    auto* grid = new QGridLayout;
    QList<double> presets = {500, 1000, 2000, 5000, 10000};
    int r = 0, c = 0;
    for (double amount : presets) {
        auto* btn = new QPushButton(QString("Rs. %1").arg(amount));
        connect(btn, &QPushButton::clicked, this, [this, amount]() { withdrawPreset(amount); });
        grid->addWidget(btn, r, c);
        c++;
        if (c > 1) { c = 0; r++; }
    }

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(label);
    layout->addLayout(grid);
}

void FastCash::withdrawPreset(double amount) {
    if (amount > getBalance(pin)) {
        QMessageBox::critical(this, "Fast Cash", "Insufficient balance.");
        return;
    }
    recordTransaction(pin, "Withdrawl", amount);
    QMessageBox::information(this, "Fast Cash",
        QString("Rs. %1 dispensed.\nNew balance: Rs. %2").arg(amount).arg(getBalance(pin)));
    accept();
}
