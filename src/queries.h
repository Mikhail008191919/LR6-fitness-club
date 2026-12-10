#pragma once
#include "database.h"
struct QueryInfo {
    std::string title;
    std::vector<std::string> prompts;
    std::vector<std::string> example;
};
const std::vector<QueryInfo>& queryList();
Table runQuery(Database& db, int number, const std::vector<std::string>& params);
