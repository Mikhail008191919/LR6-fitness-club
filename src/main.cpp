#include "club.h"
#include "queries.h"
#include "tests.h"
#include <iostream>
using namespace std;

int main(int argc, char* argv[]) {
    try {
        Database db;
        if (argc == 1) interactiveMenu(db);
        else if (argc == 2 && string(argv[1]) == "--init") {
            initialize(db);
            cout << "Созданы 6 таблиц и учебные данные.\n";
        } else if (argc == 2 && string(argv[1]) == "--self-test") selfTest(db);
        else if (argc >= 3 && string(argv[1]) == "--query") {
            size_t end;
            string number = argv[2];
            int id = stoi(number, &end);
            if (end != number.size()) throw runtime_error("Неверный номер запроса");
            vector<string> params(argv + 3, argv + argc);
            printTable(runQuery(db, id, params));
        } else {
            cerr << "Запуск: ./main [--init | --self-test | --query N параметры]\n";
            return 1;
        }
    } catch (const exception& error) {
        cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
}
