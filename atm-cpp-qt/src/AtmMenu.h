#pragma once
#include <QWidget>

// The post-login ATM menu (equivalent of Transactions.java)
class AtmMenu : public QWidget {
    Q_OBJECT
public:
    explicit AtmMenu(const QString& pin, QWidget* parent = nullptr);

private slots:
    void onDeposit();
    void onWithdraw();
    void onBalance();
    void onMiniStatement();
    void onFastCash();
    void onChangePin();

private:
    QString pin;
};
