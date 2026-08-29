#pragma once
#include <QDialog>
#include <QLineEdit>

class Withdrawl : public QDialog {
    Q_OBJECT
public:
    Withdrawl(const QString& pin, QWidget* parent = nullptr);
private slots:
    void onWithdraw();
private:
    QString pin;
    QLineEdit* amountField;
};
