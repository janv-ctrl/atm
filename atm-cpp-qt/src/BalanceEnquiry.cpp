#include "BalanceEnquiry.h"
#include "Utils.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFont>

BalanceEnquiry::BalanceEnquiry(const QString& pin, QWidget* parent) : QDialog(parent) {
    setWindowTitle("Balance Enquiry");

    auto* label = new QLabel(QString("Your current balance is:\n\nRs. %1").arg(getBalance(pin)));
    QFont f = label->font(); f.setPointSize(14); f.setBold(true); label->setFont(f);
    label->setAlignment(Qt::AlignCenter);

    auto* closeBtn = new QPushButton("Close");
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(label);
    layout->addWidget(closeBtn);
}
