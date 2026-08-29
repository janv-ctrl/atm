#include "Pin.h"
#include <QFormLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QMessageBox>
#include <QSqlQuery>

Pin::Pin(const QString& p, QWidget* parent) : QDialog(parent), pin(p) {
    setWindowTitle("Change PIN");

    oldPinField = new QLineEdit; oldPinField->setEchoMode(QLineEdit::Password);
    newPinField = new QLineEdit; newPinField->setEchoMode(QLineEdit::Password);
    confirmPinField = new QLineEdit; confirmPinField->setEchoMode(QLineEdit::Password);

    auto* form = new QFormLayout;
    form->addRow("Current PIN:", oldPinField);
    form->addRow("New PIN:", newPinField);
    form->addRow("Confirm New PIN:", confirmPinField);

    auto* btn = new QPushButton("Change PIN");
    connect(btn, &QPushButton::clicked, this, &Pin::onChange);

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(btn);
}

void Pin::onChange() {
    if (oldPinField->text() != pin) {
        QMessageBox::critical(this, "Change PIN", "Current PIN is incorrect.");
        return;
    }
    QString newPin = newPinField->text().trimmed();
    if (newPin.isEmpty() || newPin != confirmPinField->text().trimmed()) {
        QMessageBox::warning(this, "Change PIN", "New PIN and confirmation do not match.");
        return;
    }

    // Mirrors Pin.java: the new PIN is propagated to every table that stores it.
    QSqlQuery q1; q1.prepare("UPDATE bank SET pin = ? WHERE pin = ?");
    q1.addBindValue(newPin); q1.addBindValue(pin); q1.exec();

    QSqlQuery q2; q2.prepare("UPDATE login SET pin = ? WHERE pin = ?");
    q2.addBindValue(newPin); q2.addBindValue(pin); q2.exec();

    QSqlQuery q3; q3.prepare("UPDATE signup3 SET pin = ? WHERE pin = ?");
    q3.addBindValue(newPin); q3.addBindValue(pin); q3.exec();

    QMessageBox::information(this, "Change PIN", "PIN changed successfully. Please log in again.");
    accept();
}
