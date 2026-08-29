#pragma once
#include <QWidget>
#include <QLineEdit>

class Login : public QWidget {
    Q_OBJECT
public:
    Login(QWidget* parent = nullptr);

private slots:
    void onLogin();
    void onSignup();

private:
    QLineEdit* cardField;
    QLineEdit* pinField;
};
