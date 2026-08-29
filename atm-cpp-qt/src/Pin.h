#pragma once
#include <QDialog>
#include <QLineEdit>

class Pin : public QDialog {
    Q_OBJECT
public:
    Pin(const QString& pin, QWidget* parent = nullptr);
private slots:
    void onChange();
private:
    QString pin;
    QLineEdit *oldPinField, *newPinField, *confirmPinField;
};
