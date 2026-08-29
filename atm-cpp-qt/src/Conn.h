#pragma once
#include <QSqlDatabase>
#include <QString>

// Equivalent of the original Conn.java: opens the database connection and
// (since C++ has no NetBeans "run schema.sql by hand" step) creates the
// tables the first time the app runs.
class Conn {
public:
    static QSqlDatabase& db();

private:
    static bool ensureOpen();
    static void createTables();
};
