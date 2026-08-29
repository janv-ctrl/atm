#include "Signup3.h"
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include <QSqlQuery>
#include <QRandomGenerator>

Signup3::Signup3(const QString& fn, QWidget* parent) : QDialog(parent), formno(fn) {
    setWindowTitle("New Account Application - Page 3: Account Type");
    setMinimumWidth(360);

    atypeBox = new QComboBox; atypeBox->addItems({"Savings", "Current"});
    facilityBox = new QComboBox; facilityBox->addItems({"ATM Only", "Net Banking", "ATM + Net Banking"});

    auto* form = new QFormLayout;
    form->addRow("Account Type:", atypeBox);
    form->addRow("Facility:", facilityBox);

    auto* backBtn = new QPushButton("< Back");
    auto* confirmBtn = new QPushButton("Confirm & Create Account");
    connect(confirmBtn, &QPushButton::clicked, this, &Signup3::onConfirm);
    connect(backBtn, &QPushButton::clicked, this, &Signup3::onBack);

    auto* btnRow = new QHBoxLayout;
    btnRow->addWidget(backBtn);
    btnRow->addWidget(confirmBtn);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("Application Form No. " + formno));
    layout->addLayout(form);
    layout->addLayout(btnRow);
}

void Signup3::onConfirm() {
    QString cardno = QString::number(QRandomGenerator::global()->bounded(1000000, 9999999));
    QString pin = QString::number(QRandomGenerator::global()->bounded(100, 999));

    QSqlQuery q;
    q.prepare("INSERT INTO signup3 VALUES (?,?,?,?,?)");
    q.addBindValue(formno);
    q.addBindValue(atypeBox->currentText());
    q.addBindValue(cardno);
    q.addBindValue(pin);
    q.addBindValue(facilityBox->currentText());
    q.exec();

    QSqlQuery q2;
    q2.prepare("INSERT INTO login VALUES (?,?,?)");
    q2.addBindValue(formno);
    q2.addBindValue(cardno);
    q2.addBindValue(pin);
    q2.exec();

    QMessageBox::information(this, "Account Created",
        QString("Your account has been created!\n\nCard Number: %1\nPIN: %2\n\n"
                "Please save these to log in.").arg(cardno, pin));
    accept();
}

void Signup3::onBack() {
    reject();
}
