#pragma once
#include <QDialog>
#include <QLineEdit>

class Deposit : public QDialog {
    Q_OBJECT
public:
    Deposit(const QString& pin, QWidget* parent = nullptr);
private slots:
    void onDeposit();
private:
    QString pin;
    QLineEdit* amountField;
};
