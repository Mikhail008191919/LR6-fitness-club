#include "club.h"
#include "queries.h"
#include <iostream>
using namespace std;

void initialize(Database& db) {
    db.script("BEGIN");
    try {
        db.script(readFile("sql/schema.sql"));
        db.script(readFile("sql/seed.sql"));
        db.script("COMMIT");
    } catch (...) {
        db.script("ROLLBACK");
        throw;
    }
}

Table addClient(Database& db, const string& name, const string& phone) {
    return db.query("INSERT INTO clients(full_name, phone) VALUES ($1, $2) RETURNING id",
                    {name, phone});
}
Table updatePhone(Database& db, const string& id, const string& phone) {
    return db.query("UPDATE clients SET phone=$2 WHERE id=$1::integer RETURNING id", {id, phone});
}
Table deleteClient(Database& db, const string& id) {
    return db.query("DELETE FROM clients WHERE id=$1::integer RETURNING id", {id});
}
Table sellMembership(Database& db, const string& client, const string& plan, const string& date) {
    return db.query(
        "INSERT INTO memberships(client_id, plan_id, starts_on, ends_on, sale_price) "
        "SELECT $1::integer, id, $3::date, $3::date + duration_days - 1, price "
        "FROM plans WHERE id=$2::integer RETURNING id, starts_on, ends_on, sale_price",
        {client, plan, date});
}
Table payMembership(Database& db, const string& id, const string& date, const string& method) {
    return db.query(
        "INSERT INTO payments(membership_id, amount, paid_on, method) "
        "SELECT id, sale_price, $2::date, $3 FROM memberships "
        "WHERE id=$1::integer RETURNING id, amount", {id, date, method});
}
Table addVisit(Database& db, const string& membership, const string& date, const string& trainer) {
    return db.query(
        "INSERT INTO visits(membership_id, visited_on, trainer_id) "
        "SELECT m.id, $2::date, NULLIF($3, '')::integer FROM memberships m "
        "JOIN payments p ON p.membership_id=m.id "
        "WHERE m.id=$1::integer AND $2::date BETWEEN m.starts_on AND m.ends_on "
        "AND p.paid_on <= $2::date RETURNING id",
        {membership, date, trainer});
}

static string ask(const string& prompt) {
    cout << prompt << ": ";
    string value;
    if (!getline(cin, value)) throw runtime_error("Ввод завершён");
    return value;
}

void interactiveMenu(Database& db) {
    while (cin) {
        cout << "\nФИТНЕС-КЛУБ\n";
        for (size_t i = 0; i < queryList().size(); ++i)
            cout << i + 1 << ". " << queryList()[i].title << '\n';
        cout << "11. Добавить клиента\n12. Изменить телефон\n13. Удалить клиента\n"
             << "14. Оформить абонемент\n15. Оплатить абонемент\n16. Записать посещение\n"
             << "17. Список клиентов\n18. Тарифы и тренеры\n0. Выход\n> ";
        string input;
        if (!getline(cin, input) || input == "0") break;
        try {
            size_t end;
            int choice = stoi(input, &end);
            if (end != input.size()) throw runtime_error("Введи номер пункта");
            Table result;
            if (choice >= 1 && choice <= 10) {
                vector<string> params;
                for (const auto& prompt : queryList()[choice - 1].prompts) params.push_back(ask(prompt));
                result = runQuery(db, choice, params);
            } else if (choice == 11) {
                string name = ask("ФИО"), phone = ask("Телефон (11 цифр)");
                result = addClient(db, name, phone);
            } else if (choice == 12) {
                string id = ask("ID клиента"), phone = ask("Новый телефон");
                result = updatePhone(db, id, phone);
            } else if (choice == 13) {
                result = deleteClient(db, ask("ID клиента без абонементов"));
            } else if (choice == 14) {
                string client = ask("ID клиента"), plan = ask("ID тарифа"), date = ask("Дата начала");
                result = sellMembership(db, client, plan, date);
            } else if (choice == 15) {
                string id = ask("ID абонемента"), date = ask("Дата оплаты"), method = ask("cash или card");
                result = payMembership(db, id, date, method);
            } else if (choice == 16) {
                string id = ask("ID абонемента"), date = ask("Дата посещения");
                string trainer = ask("ID тренера (Enter — самостоятельно)");
                result = addVisit(db, id, date, trainer);
            } else if (choice == 17) {
                result = db.query("SELECT * FROM clients ORDER BY id");
            } else if (choice == 18) {
                printTable(db.query("SELECT * FROM plans ORDER BY id"));
                result = db.query("SELECT * FROM trainers ORDER BY id");
            } else throw runtime_error("Неизвестный пункт меню");
            printTable(result);
            if (choice >= 11 && choice <= 16 && result.rows.empty())
                cout << "Изменений нет. Проверь ID, оплату и срок абонемента.\n";
        } catch (const exception& error) {
            cerr << "Ошибка: " << error.what() << '\n';
        }
    }
}
