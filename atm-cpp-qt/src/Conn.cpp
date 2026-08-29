#include "Conn.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QStandardPaths>
#include <QDir>

QSqlDatabase& Conn::db() {
    static QSqlDatabase database = QSqlDatabase::addDatabase("QSQLITE");
    static bool initialized = ensureOpen();
    Q_UNUSED(initialized);
    return database;
}

bool Conn::ensureOpen() {
    QSqlDatabase database = QSqlDatabase::database();
    QString path = QDir::currentPath() + "/bankmanagementsystem.db";
    database.setDatabaseName(path);
    if (!database.open()) {
        qDebug() << "DB open failed:" << database.lastError().text();
        return false;
    }
    createTables();
    return true;
}

void Conn::createTables() {
    QSqlQuery q;
    q.exec("CREATE TABLE IF NOT EXISTS signup ("
           "formno TEXT PRIMARY KEY, name TEXT, fname TEXT, dob TEXT, gender TEXT, "
           "email TEXT, marital TEXT, address TEXT, city TEXT, pincode TEXT, state TEXT)");
    q.exec("CREATE TABLE IF NOT EXISTS signup2 ("
           "formno TEXT PRIMARY KEY, religion TEXT, category TEXT, income TEXT, "
           "education TEXT, occupation TEXT, pan TEXT, aadhar TEXT, scitizen TEXT, eaccount TEXT)");
    q.exec("CREATE TABLE IF NOT EXISTS signup3 ("
           "formno TEXT PRIMARY KEY, atype TEXT, cardno TEXT, pin TEXT, facility TEXT)");
    q.exec("CREATE TABLE IF NOT EXISTS login ("
           "formno TEXT PRIMARY KEY, cardno TEXT, pin TEXT)");
    q.exec("CREATE TABLE IF NOT EXISTS bank ("
           "pin TEXT, date TEXT, type TEXT, amount REAL)");
}
