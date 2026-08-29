#include "Signup.h"
#include "Signup2.h"
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include <QSqlQuery>
#include <QRandomGenerator>

Signup::Signup(QWidget* parent) : QDialog(parent) {
    formno = QString::number(QRandomGenerator::global()->bounded(1000, 9999));
    setWindowTitle("New Account Application - Page 1: Personal Details");
    setMinimumWidth(400);

    nameField = new QLineEdit;
    fnameField = new QLineEdit;
    dobField = new QLineEdit; dobField->setPlaceholderText("DD/MM/YYYY");
    emailField = new QLineEdit;
    addressField = new QLineEdit;
    cityField = new QLineEdit;
    pincodeField = new QLineEdit;
    stateField = new QLineEdit;
    genderBox = new QComboBox; genderBox->addItems({"Male", "Female", "Other"});
    maritalBox = new QComboBox; maritalBox->addItems({"Single", "Married"});

    auto* form = new QFormLayout;
    form->addRow("Name:", nameField);
    form->addRow("Father's Name:", fnameField);
    form->addRow("Date of Birth:", dobField);
    form->addRow("Gender:", genderBox);
    form->addRow("Email:", emailField);
    form->addRow("Marital Status:", maritalBox);
    form->addRow("Address:", addressField);
    form->addRow("City:", cityField);
    form->addRow("Pincode:", pincodeField);
    form->addRow("State:", stateField);

    auto* nextBtn = new QPushButton("Next >");
    auto* cancelBtn = new QPushButton("Cancel");
    connect(nextBtn, &QPushButton::clicked, this, &Signup::onNext);
    connect(cancelBtn, &QPushButton::clicked, this, &Signup::onCancel);

    auto* btnRow = new QHBoxLayout;
    btnRow->addWidget(cancelBtn);
    btnRow->addWidget(nextBtn);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("Application Form No. " + formno));
    layout->addLayout(form);
    layout->addLayout(btnRow);
}

void Signup::onNext() {
    if (nameField->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Signup", "Name is required.");
        return;
    }

    QSqlQuery q;
    q.prepare("INSERT INTO signup VALUES (?,?,?,?,?,?,?,?,?,?,?)");
    q.addBindValue(formno);
    q.addBindValue(nameField->text());
    q.addBindValue(fnameField->text());
    q.addBindValue(dobField->text());
    q.addBindValue(genderBox->currentText());
    q.addBindValue(emailField->text());
    q.addBindValue(maritalBox->currentText());
    q.addBindValue(addressField->text());
    q.addBindValue(cityField->text());
    q.addBindValue(pincodeField->text());
    q.addBindValue(stateField->text());
    q.exec();

    Signup2 next(formno, this);
    int result = next.exec();
    if (result == QDialog::Accepted) accept();
    else reject();
}

void Signup::onCancel() {
    reject();
}
