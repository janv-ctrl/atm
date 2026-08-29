#include "MiniStatement.h"
#include <QVBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QPushButton>
#include <QSqlQuery>

MiniStatement::MiniStatement(const QString& pin, QWidget* parent) : QDialog(parent) {
    setWindowTitle("Mini Statement");
    setMinimumSize(420, 320);

    auto* table = new QTableWidget(0, 3, this);
    table->setHorizontalHeaderLabels({"Date", "Type", "Amount"});
    table->horizontalHeader()->setStretchLastSection(true);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    QSqlQuery q;
    q.prepare("SELECT date, type, amount FROM bank WHERE pin = ? ORDER BY rowid DESC LIMIT 10");
    q.addBindValue(pin);
    q.exec();

    int row = 0;
    while (q.next()) {
        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(q.value(0).toString()));
        table->setItem(row, 1, new QTableWidgetItem(q.value(1).toString()));
        table->setItem(row, 2, new QTableWidgetItem(QString("Rs. %1").arg(q.value(2).toDouble())));
        row++;
    }

    auto* closeBtn = new QPushButton("Close");
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(table);
    layout->addWidget(closeBtn);
}
