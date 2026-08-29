#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QComboBox>

// Page 2 of the signup wizard: KYC / demographic details (mirrors Signup2.java)
class Signup2 : public QDialog {
    Q_OBJECT
public:
    Signup2(const QString& formno, QWidget* parent = nullptr);

private slots:
    void onNext();
    void onBack();

private:
    QString formno;
    QLineEdit *religionField, *categoryField, *incomeField, *educationField;
    QLineEdit *occupationField, *panField, *aadharField;
    QComboBox *scitizenBox, *eaccountBox;
};
