#include "queries.h"
#include <iomanip>
#include <sstream>
using namespace std;

const vector<QueryInfo>& queryList() {
    static const vector<QueryInfo> list = {
        {"Все абонементы", {}, {}},
        {"Действующие оплаченные абонементы", {"Дата (ГГГГ-ММ-ДД)"}, {"2026-12-10"}},
        {"История посещений клиента", {"Телефон"}, {"79000000001"}},
        {"Число посещений каждого клиента", {}, {}},
        {"Выручка по дням", {"Начало периода", "Конец периода"}, {"2026-12-01", "2026-12-31"}},
        {"Нагрузка тренеров", {}, {}},
        {"Тарифы дороже среднего", {}, {}},
        {"Неоплаченные абонементы", {}, {}},
        {"Постоянные клиенты за период", {"Начало периода", "Конец периода", "Минимум посещений"},
            {"2026-12-01", "2026-12-31", "2"}},
        {"Продажи и выручка по тарифам", {}, {}}
    };
    return list;
}

Table runQuery(Database& db, int number, const vector<string>& params) {
    if (number < 1 || number > 10) throw runtime_error("Номер запроса: от 1 до 10");
    if (params.size() != queryList()[number - 1].prompts.size())
        throw runtime_error("Неверное количество параметров запроса");
    if (number == 5 || number == 9) {
        auto valid = db.query("SELECT $1::date <= $2::date", {params[0], params[1]});
        if (valid.rows[0][0] != "t") throw runtime_error("Начало периода позже конца");
    }
    if (number == 9) {
        auto valid = db.query("SELECT $1::integer > 0", {params[2]});
        if (valid.rows[0][0] != "t") throw runtime_error("Минимум посещений должен быть положительным");
    }
    ostringstream filename;
    filename << "sql/queries/" << setw(2) << setfill('0') << number << ".sql";
    return db.query(readFile(filename.str()), params);
}
