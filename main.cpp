#include <iostream>

#include "DatabaseManager.h"

int main() {
    DatabaseManager dbManager("localhost", "root", "123456", "javadeals");

    dbManager.addBank("Bank of America");
    auto banks = dbManager.getAllBanks();
    for (const auto& bank : banks) {
        std::cout << "Bank ID: " << bank.getId() << ", Name: " << bank.getName() << std::endl;
    }

    return 0;
}

