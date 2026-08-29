#include "Signup2.h"
#include "Signup3.h"
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QSqlQuery>

Signup2::Signup2(const QString& fn, QWidget* parent) : QDialog(parent), formno(fn) {
    setWindowTitle("New Account Application - Page 2: KYC Details");
    setMinimumWidth(400);

    religionField = new QLineEdit;
    categoryField = new QLineEdit;
    incomeField = new QLineEdit;
    educationField = new QLineEdit;
    occupationField = new QLineEdit;
    panField = new QLineEdit;
    aadharField = new QLineEdit;
    scitizenBox = new QComboBox; scitizenBox->addItems({"No", "Yes"});
    eaccountBox = new QComboBox; eaccountBox->addItems({"No", "Yes"});

    auto* form = new QFormLayout;
    form->addRow("Religion:", religionField);
    form->addRow("Category:", categoryField);
    form->addRow("Annual Income:", incomeField);
    form->addRow("Education:", educationField);
    form->addRow("Occupation:", occupationField);
    form->addRow("PAN:", panField);
    form->addRow("Aadhar:", aadharField);
    form->addRow("Senior Citizen:", scitizenBox);
    form->addRow("E-Statement:", eaccountBox);

    auto* backBtn = new QPushButton("< Back");
    auto* nextBtn = new QPushButton("Next >");
    connect(nextBtn, &QPushButton::clicked, this, &Signup2::onNext);
    connect(backBtn, &QPushButton::clicked, this, &Signup2::onBack);

    auto* btnRow = new QHBoxLayout;
    btnRow->addWidget(backBtn);
    btnRow->addWidget(nextBtn);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("Application Form No. " + formno));
    layout->addLayout(form);
    layout->addLayout(btnRow);
}

void Signup2::onNext() {
    QSqlQuery q;
    q.prepare("INSERT INTO signup2 VALUES (?,?,?,?,?,?,?,?,?,?)");
    q.addBindValue(formno);
    q.addBindValue(religionField->text());
    q.addBindValue(categoryField->text());
    q.addBindValue(incomeField->text());
    q.addBindValue(educationField->text());
    q.addBindValue(occupationField->text());
    q.addBindValue(panField->text());
    q.addBindValue(aadharField->text());
    q.addBindValue(scitizenBox->currentText());
    q.addBindValue(eaccountBox->currentText());
    q.exec();

    Signup3 next(formno, this);
    int result = next.exec();
    if (result == QDialog::Accepted) accept();
    else reject();
}

void Signup2::onBack() {
    reject();
}
