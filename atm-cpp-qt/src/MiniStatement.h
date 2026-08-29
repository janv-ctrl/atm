#pragma once
#include <QDialog>

class MiniStatement : public QDialog {
    Q_OBJECT
public:
    MiniStatement(const QString& pin, QWidget* parent = nullptr);
};
