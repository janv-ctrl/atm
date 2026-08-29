#pragma once
#include <QDialog>

class BalanceEnquiry : public QDialog {
    Q_OBJECT
public:
    BalanceEnquiry(const QString& pin, QWidget* parent = nullptr);
};
