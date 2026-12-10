#include "tests.h"
#include "club.h"
#include "queries.h"
#include <functional>
#include <iostream>
using namespace std;

void selfTest(Database& db) {
    int passed = 0;
    auto check = [&](bool condition, const string& title) {
        if (!condition) throw runtime_error("FAIL: " + title);
        cout << "OK: " << title << '\n';
        ++passed;
    };
    auto rejected = [&](const function<void()>& operation, const string& state, const string& title) {
        db.script("SAVEPOINT invalid_data");
        bool correct = false;
        try { operation(); }
        catch (const DatabaseError& error) { correct = error.code == state; }
        db.script("ROLLBACK TO SAVEPOINT invalid_data; RELEASE SAVEPOINT invalid_data");
        check(correct, title);
    };
    db.script("BEGIN");
    try {
        // Тестовые таблицы существуют только до ROLLBACK.
        db.script("CREATE SCHEMA fitness_self_test; SET LOCAL search_path TO fitness_self_test");
        db.script(readFile("sql/schema.sql"));
        db.script(readFile("sql/seed.sql"));
        vector<size_t> expected = {5, 3, 5, 5, 1, 3, 1, 1, 2, 4};
        vector<Table> results;
        for (int i = 1; i <= 10; ++i) {
            results.push_back(runQuery(db, i, queryList()[i - 1].example));
            check(results.back().rows.size() == expected[i - 1], "Запрос " + to_string(i));
        }
        check(results[4].rows[0][2] == "31000.00", "Выручка декабря: 31000.00");
        check(results[5].rows[2][2] == "0", "LEFT JOIN сохраняет тренера без посещений");
        check(results[6].rows[0][0] == "Год", "Тариф дороже среднего: Год");
        check(results[7].rows[0][0] == "4", "Не оплачен абонемент 4");
        check(results[9].rows[3][1] == "0", "Тариф без продаж присутствует в отчёте");
        check(runQuery(db, 3, {"79999999999"}).rows.empty(), "История неизвестного клиента пуста");
        check(runQuery(db, 2, {"2030-01-01"}).rows.empty(), "Нет действующих абонементов в 2030 году");
        bool badPeriod = false;
        try { runQuery(db, 5, {"2026-12-31", "2026-12-01"}); }
        catch (const runtime_error&) { badPeriod = true; }
        check(badPeriod, "Перевёрнутый период отклонён");
        string name = "О'Нил'); DROP TABLE clients; --";
        string id = addClient(db, name, "79999999991").rows[0][0];
        check(db.query("SELECT full_name FROM clients WHERE id=$1::integer", {id}).rows[0][0] == name,
              "Кавычки и SQL-подобный текст сохраняются как данные");
        check(updatePhone(db, id, "79999999992").rows.size() == 1, "UPDATE телефона");
        check(db.query("SELECT phone FROM clients WHERE id=$1::integer", {id}).rows[0][0] == "79999999992",
              "Телефон действительно изменён");
        check(deleteClient(db, id).rows.size() == 1, "DELETE клиента без истории");
        check(deleteClient(db, id).rows.empty(), "Повторное удаление не меняет данные");
        rejected([&] { addClient(db, "Дубликат", "79000000001"); }, "23505", "UNIQUE телефона");
        rejected([&] { addClient(db, "Тест", "123"); }, "23514", "CHECK формата телефона");
        rejected([&] { deleteClient(db, "1"); }, "23001", "FK запрещает удалить клиента с абонементом");
        rejected([&] { sellMembership(db, "99999", "1", "2026-12-10"); }, "23503", "FK клиента");
        rejected([&] { sellMembership(db, "1", "1", "2026-02-30"); }, "22008", "Несуществующая дата");
        rejected([&] { db.query("INSERT INTO plans(name,duration_days,price) VALUES ('Ошибка',30,-1)"); },
                 "23514", "Отрицательная цена отклонена");
        rejected([&] { db.query("INSERT INTO memberships(client_id,plan_id,starts_on,ends_on,sale_price) "
                 "VALUES (1,1,'2026-12-10','2026-12-01',2500)"); }, "23514", "Конец абонемента раньше начала");
        check(sellMembership(db, "1", "99999", "2026-12-10").rows.empty(), "Несуществующий тариф не продаётся");
        string client = addClient(db, "Тестовый клиент", "79999999993").rows[0][0];
        auto sale = sellMembership(db, client, "1", "2026-12-10");
        string membership = sale.rows[0][0];
        check(sale.rows[0][2] == "2027-01-08" && sale.rows[0][3] == "2500.00", "Срок 30 дней и цена продажи");
        check(addVisit(db, membership, "2026-12-10", "").rows.empty(), "Без оплаты посещение не добавляется");
        check(payMembership(db, membership, "2026-12-11", "card").rows[0][1] == "2500.00", "Оплата полной цены");
        check(addVisit(db, membership, "2026-12-10", "").rows.empty(), "Посещение раньше оплаты отклонено");
        check(addVisit(db, membership, "2026-12-11", "1").rows.size() == 1, "Посещение с тренером");
        check(addVisit(db, membership, "2027-01-08", "").rows.size() == 1, "Последний день и самостоятельное посещение");
        check(addVisit(db, membership, "2027-01-09", "").rows.empty(), "Посещение после окончания отклонено");
        rejected([&] { addVisit(db, membership, "2026-12-11", "2"); }, "23505", "Повторное посещение в один день");
        rejected([&] { addVisit(db, membership, "2026-12-12", "99999"); }, "23503", "FK тренера");
        rejected([&] { payMembership(db, membership, "2026-12-11", "cash"); }, "23505", "Повторная оплата отклонена");
        rejected([&] { payMembership(db, "4", "2026-12-10", "invalid"); }, "23514", "Способ оплаты проверяется");
        db.query("UPDATE plans SET price=3000 WHERE id=1");
        check(db.query("SELECT sale_price FROM memberships WHERE id=$1::integer", {membership}).rows[0][0]
              == "2500.00", "Смена тарифа не меняет старую цену продажи");
        db.script("ROLLBACK");
        cout << "SELF_TEST_OK: " << passed << " проверок. Тестовые данные отменены.\n";
    } catch (...) {
        db.script("ROLLBACK");
        throw;
    }
}
