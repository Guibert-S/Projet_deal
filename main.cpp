#include <iostream>

#include <iostream>
#include <pqxx/pqxx>
#include "DatabaseManager.h"

using namespace std;
using namespace pqxx;

int main(int argc, char* argv[]) {

    DatabaseManager dbManager("dbname = postgres user = postgres password = postgres hostaddr = 127.0.0.1 port = 5432");
    /**
    dbManager.addBank(10,"Morgan Stanley");

    Bank bank = dbManager.getBankById(10);
    bank.setName("Mizuho");
    dbManager.updateBank(bank);
    */



    dbManager.addBorrower(5,"Marathon Oil");

    auto banks = dbManager.getAllBanks();
    for (const auto& bank : banks) {
        std::cout << "Bank ID: " << bank.getId() << ", Name: " << bank.getName() << std::endl;
    }

    auto borrowers = dbManager.getAllBorrowers();
    for (const auto& borrower : borrowers) {
        std::cout << "Borrower ID: " << borrower.getId() << ", Borrower: " << borrower.getName() << std::endl;
    }

    auto deal = dbManager.getDealById(1);

    deal.setStatus("active");

    dbManager.updateDeal(deal);

    std::cout << "Borrower ID: " << deal.getDealId() << std::endl;

    for (const auto& bank : deal.getPool()) {
        std::cout << "Bank ID: " << bank.getId() << ", Name: " << bank.getName() << std::endl;
    }

    auto facilities = dbManager.getAllFacilities();

    for (const auto& facility : facilities) {
        std::cout << facility.getFacilityId() << " " << facility.getAmount() << std::endl;
    }

    auto ptf = dbManager.getPortfolioById(1);

    auto facility = facilities[0];

    auto parts = dbManager.getAllParts();

    auto part = parts[0];

    std::cout << part.computeInterestPayment() << std::endl;

    std::cout << "END" << std::endl;

    return 0;

}