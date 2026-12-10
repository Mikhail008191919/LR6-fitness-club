#include "database.h"
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
using namespace std;

Database::Database() {
    const char* config = getenv("FITNESS_DB");
    connection = PQconnectdb(config ? config : "dbname=fitness_club connect_timeout=5");
    if (!connection) throw runtime_error("Не удалось выделить память для подключения");
    if (PQstatus(connection) != CONNECTION_OK) {
        string message = PQerrorMessage(connection);
        PQfinish(connection);
        throw runtime_error("Нет подключения к PostgreSQL: " + message);
    }
    if (PQsetClientEncoding(connection, "UTF8") != 0) {
        PQfinish(connection);
        throw runtime_error("Не удалось установить UTF-8");
    }
}

Database::~Database() { PQfinish(connection); }

Table Database::readResult(PGresult* raw) {
    unique_ptr<PGresult, decltype(&PQclear)> result(raw, PQclear);
    if (!result) throw runtime_error(PQerrorMessage(connection));
    auto status = PQresultStatus(result.get());
    if (status != PGRES_TUPLES_OK && status != PGRES_COMMAND_OK) {
        const char* state = PQresultErrorField(result.get(), PG_DIAG_SQLSTATE);
        throw DatabaseError(PQresultErrorMessage(result.get()), state ? state : "");
    }
    Table table;
    for (int col = 0; col < PQnfields(result.get()); ++col)
        table.columns.push_back(PQfname(result.get(), col));
    for (int row = 0; row < PQntuples(result.get()); ++row) {
        vector<string> values;
        for (int col = 0; col < PQnfields(result.get()); ++col)
            values.push_back(PQgetisnull(result.get(), row, col)
                ? "NULL" : PQgetvalue(result.get(), row, col));
        table.rows.push_back(values);
    }
    return table;
}

Table Database::query(const string& sql, const vector<string>& params) {
    vector<const char*> values;
    for (const string& value : params) values.push_back(value.c_str());
    return readResult(PQexecParams(connection, sql.c_str(), values.size(),
                      nullptr, values.data(), nullptr, nullptr, 0));
}

void Database::script(const string& sql) {
    readResult(PQexec(connection, sql.c_str()));
}

string readFile(const string& path) {
    ifstream file(path);
    if (!file) throw runtime_error("Не найден файл: " + path + ". Запускай из папки проекта.");
    ostringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

void printTable(const Table& table) {
    for (size_t i = 0; i < table.columns.size(); ++i)
        cout << (i ? " | " : "") << table.columns[i];
    cout << '\n';
    for (const auto& row : table.rows) {
        for (size_t i = 0; i < row.size(); ++i)
            cout << (i ? " | " : "") << row[i];
        cout << '\n';
    }
    cout << "Строк: " << table.rows.size() << '\n';
}
