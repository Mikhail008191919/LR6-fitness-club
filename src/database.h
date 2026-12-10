#pragma once
#include <libpq-fe.h>
#include <stdexcept>
#include <string>
#include <vector>

struct Table {
    std::vector<std::string> columns;
    std::vector<std::vector<std::string>> rows;
};

class DatabaseError : public std::runtime_error {
public:
    std::string code;
    DatabaseError(const std::string& message, const std::string& state)
        : std::runtime_error(message), code(state) {}
};

class Database {
    PGconn* connection;
    Table readResult(PGresult* result);
public:
    Database();
    ~Database();
    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;
    Table query(const std::string& sql,
                const std::vector<std::string>& params = {});
    void script(const std::string& sql);
};

std::string readFile(const std::string& path);
void printTable(const Table& table);
