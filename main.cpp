#include <iostream>

#include <iostream>
#include <pqxx/pqxx>
#include "DatabaseManager.h"
#include <iomanip>

using namespace std;
using namespace pqxx;

// Function prototypes
void displayMenu();
void consultDeals(DatabaseManager& dbManager);
void consultFacilities(DatabaseManager& dbManager);
void consultPortfolios(DatabaseManager& dbManager);
void displayMenuSendPaymentToPart(DatabaseManager& dbManager);
void sendPaymentToPart(Part *part);

int main(int argc, char* argv[]) {

    // We create the Database Manager to connect with our PostgreSQL DB
    DatabaseManager dbManager("dbname = postgres user = postgres password = postgres hostaddr = 127.0.0.1 port = 5432");
    /**
    // We get all the instances of each
    auto deals = dbManager.getDeals();
    auto facilities = dbManager.getFacilities();
    auto parts = dbManager.getParts();
    auto portfolios = dbManager.getPortfolios();

    auto partsOfDealOne = dbManager.getPartsInstancesByIds({1,2});

    for(auto part : partsOfDealOne){
        part->receivePayment();
    }

    std::cout << "END" << std::endl;
    */


    int choice = 0;
    do {
        displayMenu();
        std::cin >> choice;

        switch (choice) {
            case 1:
                consultDeals(dbManager);
                break;
            case 2:
                consultFacilities(dbManager);
                break;
            case 3:
                consultPortfolios(dbManager);
                break;
            case 4:
                displayMenuSendPaymentToPart(dbManager);
                break;
            case 5:
                std::cout << "Exiting..." << std::endl;
                break;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
        }
    } while (choice != 5);

    return 0;
}


void displayMenu() {
    std::cout << "\nMenu:\n";
    std::cout << "1. Consult Deals\n";
    std::cout << "2. Consult Facilities Details\n";
    std::cout << "3. Consult Portfolio's Value\n";
    std::cout << "4. Part repayment process\n";
    std::cout << "5. Exit\n";
    std::cout << "Enter your choice: ";
}

void consultDeals(DatabaseManager& dbManager) {
    std::cout << "\nDeals:\n\n";
    auto deals = dbManager.getDeals();
    std::cout << "-----------------------------\n";
    std::cout << std::fixed << std::setprecision(2);
    for (const auto& deal : deals) {
        std::cout << "Deal ID: "<< deal->getDealId() << ", Contract number: "<< deal->getContractNumber() << "\n";
        std::cout << "Agent Name: " << deal->getAgent()->getName() << "\n";
        std::cout << "Borrower Name: " << deal->getBorrower()->getName() << "\n";
        std::cout << "Pool: ";
        for(auto& poolMember : deal->getPool()){
            std::cout << poolMember->getName() << " - ";
        }
        std::cout << "\n";
        std::cout << "Amount: " << deal->getAmount() << " " << deal->getCurrency() << "\n";
        std::cout << "Start Date: " << deal->getStartDate() << "\n";
        std::cout << "End Date: " << deal->getEndDate() << "\n";
        std::cout << "Status: " << deal->getStatus() << "\n";
        std::cout << "-----------------------------\n";
    }
}

void displayMenuSendPaymentToPart(DatabaseManager& dbManager) {
    auto choice = 1;

    std::cout << "Parts available : ";
    for(auto& part : dbManager.getParts()){
        std::cout << part->getPartId() << " - " ;
    }
    std::cout << "\n";

    do {
        std::cout << "Please enter a valid ID or 0 to exit: ";
        std::cin >> choice;
        auto part = dbManager.getPartInstanceById(choice);
        if (part != nullptr){
            sendPaymentToPart(part);
        }

    } while (choice != 0);
}

void sendPaymentToPart(Part *part) {
    std::cout << "-----------------------------\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Interest payments to Part " << part->getPartId() <<": " << part->computeInterestPayment() << "\n";
    std::cout << "Payment to Part " << part->getPartId() << " from facility "<< part->getFacility()->getFacilityId() <<" in progress ...\n";
    part->receivePayment();
    std::cout << "Payment received." << "\n";
}

void consultFacilities(DatabaseManager& dbManager) {
    auto facilities = dbManager.getFacilities();
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\nFacilities:\n\n";
    std::cout << "-----------------------------\n";
    std::cout << std::fixed << std::setprecision(2);
    for (const auto& facility : facilities) {
        std::cout << "Deal ID: "<< facility->getFacilityId() << "\n";
        std::cout << "Start Date: " << facility->getStartDate() << "\n";
        std::cout << "End Date: " << facility->getEndDate() << "\n";
        std::cout << "Linked Deal Contract Number: " << facility->getDeal()->getContractNumber() << "\n";
        std::cout << "Amount: " << facility->getAmount() << "\n";
        std::cout << "-----------------------------\n";
    }
}

void consultPortfolios(DatabaseManager& dbManager) {
    const std::vector<Portfolio*>& portfolios = dbManager.getPortfolios();
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\nPortfolios:\n\n";
    std::cout << "-----------------------------\n";
    std::cout << std::fixed << std::setprecision(2);
    for (const auto& portfolio : portfolios) {
        std::cout << "Portfolio ID: "<< portfolio->getPortfolioId() << "\n";
        std::cout << "Owner : " << portfolio->getOwner()->getName() << "\n";
        std::cout << "Value: " << portfolio->getPortfolioValue() << "\n";
        std::cout << "Parts: ";
        for (const auto& part : portfolio->getParts()) {
            std::cout << part->getPartId() << " - ";
        }
        std::cout << "\n";
        std::cout << "-----------------------------\n";
    }
}