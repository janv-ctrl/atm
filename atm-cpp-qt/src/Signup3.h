#pragma once
#include <QDialog>
#include <QComboBox>

// Page 3 of the signup wizard: account type + card/PIN generation
// (mirrors Signup3.java, which also writes the `login` record)
class Signup3 : public QDialog {
    Q_OBJECT
public:
    Signup3(const QString& formno, QWidget* parent = nullptr);

private slots:
    void onConfirm();
    void onBack();

private:
    QString formno;
    QComboBox *atypeBox, *facilityBox;
};
