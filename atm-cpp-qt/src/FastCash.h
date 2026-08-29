#pragma once
#include <QDialog>

class FastCash : public QDialog {
    Q_OBJECT
public:
    FastCash(const QString& pin, QWidget* parent = nullptr);
private:
    void withdrawPreset(double amount);
    QString pin;
};
