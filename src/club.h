#pragma once
#include "database.h"
void initialize(Database& db);
void interactiveMenu(Database& db);
Table addClient(Database& db, const std::string& name, const std::string& phone);
Table updatePhone(Database& db, const std::string& id, const std::string& phone);
Table deleteClient(Database& db, const std::string& id);
Table sellMembership(Database& db, const std::string& client,
                     const std::string& plan, const std::string& date);
Table payMembership(Database& db, const std::string& id,
                    const std::string& date, const std::string& method);
Table addVisit(Database& db, const std::string& membership,
               const std::string& date, const std::string& trainer);
