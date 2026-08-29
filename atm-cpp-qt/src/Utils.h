#pragma once
#include <QString>
#include <QSqlQuery>
#include <QDateTime>
#include <QVariant>

inline double getBalance(const QString& pin) {
    QSqlQuery q;
    q.prepare("SELECT type, amount FROM bank WHERE pin = ?");
    q.addBindValue(pin);
    q.exec();
    double balance = 0.0;
    while (q.next()) {
        QString type = q.value(0).toString();
        double amount = q.value(1).toDouble();
        if (type == "Deposit") balance += amount;
        else if (type == "Withdrawl") balance -= amount;
    }
    return balance;
}

inline void recordTransaction(const QString& pin, const QString& type, double amount) {
    QSqlQuery q;
    q.prepare("INSERT INTO bank VALUES (?,?,?,?)");
    q.addBindValue(pin);
    q.addBindValue(QDateTime::currentDateTime().toString("dd/MM/yyyy hh:mm"));
    q.addBindValue(type);
    q.addBindValue(amount);
    q.exec();
}
