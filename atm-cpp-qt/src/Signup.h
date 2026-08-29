#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QComboBox>

// Page 1 of the signup wizard: personal details (mirrors Signup.java)
class Signup : public QDialog {
    Q_OBJECT
public:
    explicit Signup(QWidget* parent = nullptr);

private slots:
    void onNext();
    void onCancel();

private:
    QString formno;

    QLineEdit *nameField, *fnameField, *dobField, *emailField;
    QLineEdit *addressField, *cityField, *pincodeField, *stateField;
    QComboBox *genderBox, *maritalBox;
};
