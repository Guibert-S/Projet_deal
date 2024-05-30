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
void createBank(DatabaseManager& dbManager);
void createBorrower(DatabaseManager& dbManager);
void creationFormMenu(DatabaseManager& dbManager);
void displayFormCreateFacilities(DatabaseManager& dbManager, Deal& deal);
void displayFormCreateDeal(DatabaseManager& dbManager);

int main(int argc, char* argv[]) {

    // We create the Database Manager to connect with our PostgreSQL DB
    DatabaseManager dbManager("dbname = postgres user = postgres password = postgres hostaddr = 127.0.0.1 port = 5432");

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
                creationFormMenu(dbManager);
                break;
            case 6:
                std::cout << "Exiting..." << std::endl;
                break;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
                break;
        }
    } while (choice != 6);

    return 0;
}


void displayMenu() {
    std::cout << "\nMenu:\n";
    std::cout << "1. Consult Deals\n";
    std::cout << "2. Consult Facilities Details\n";
    std::cout << "3. Consult Portfolio's Value\n";
    std::cout << "4. Part repayment process\n";
    std::cout << "5. Creation Forms\n";
    std::cout << "6. Exit\n";
    std::cout << "Enter your choice: ";
}

void displayCreationFormMenu() {
    std::cout << "\nForms available:\n";
    std::cout << "1. Create Bank\n";
    std::cout << "2. Create Borrower\n";
    std::cout << "3. Create Deal\n";
    std::cout << "4. Exit\n";
    std::cout << "Enter your choice: ";
}

void creationFormMenu(DatabaseManager& dbManager){
    int choice = 0;
    do {
        displayCreationFormMenu();
        std::cin >> choice;

        switch (choice) {
            case 1:
                createBank(dbManager);
                break;
            case 2:
                createBorrower(dbManager);
                break;
            case 3:
                displayFormCreateDeal(dbManager);
                break;
            case 4:
                std::cout << "Exiting..." << std::endl;
                break;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
                break;
        }
    } while (choice != 4);
}

void consultDeals(DatabaseManager& dbManager) {
    std::cout << "\nDeals:\n\n";
    auto deals = dbManager.getDeals();
    std::cout << "-----------------------------\n";
    std::cout << std::fixed << std::setprecision(2);
    for (const auto& deal : deals) {
        std::cout << "ID: "<< deal->getDealId() << ", Contract number: "<< deal->getContractNumber() << "\n";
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


void consultFacilities(DatabaseManager& dbManager) {
    auto facilities = dbManager.getFacilities();
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\nFacilities:\n\n";
    std::cout << "-----------------------------\n";
    std::cout << std::fixed << std::setprecision(2);
    for (const auto& facility : facilities) {

        std::cout << "ID: "<< facility->getFacilityId() << "\n";
        std::cout << "Start Date: " << facility->getStartDate() << "\n";
        std::cout << "End Date: " << facility->getEndDate() << "\n";
        std::cout << "Linked Deal Contract Number: " << facility->getDeal()->getContractNumber() << "\n";
        std::cout << "Amount: " << facility->getAmount() << " " << facility->getCurrency() << "\n";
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
        std::cout << "ID: "<< portfolio->getPortfolioId() << "\n";
        std::cout << "Owner : " << portfolio->getOwner()->getName() << "\n";
        std::cout << "Value: " << portfolio->getPortfolioValue() << " " << portfolio->getParts()[0]->getFacility()->getCurrency() <<"\n";
        std::cout << "Parts: ";
        for (const auto& part : portfolio->getParts()) {
            std::cout << part->getPartId() << " - ";
        }
        std::cout << "\n";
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
            dbManager.updatePart(part);
            dbManager.updateFacility(const_cast<Facility *>(part->getFacility()));
        }

    } while (choice != 0);
}

void sendPaymentToPart(Part *part) {
    std::cout << "-----------------------------\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Interest payments to Part " << part->getPartId() <<": " << part->computeInterestPayment() << " " << part->getFacility()->getCurrency() << "\n";
    std::cout << "Payment to Part " << part->getPartId() << " from facility "<< part->getFacility()->getFacilityId() <<" in progress ...\n";
    part->receivePayment();
    std::cout << "Payment received." << "\n";
}

void displayFormCreateDeal(DatabaseManager& dbManager) {
    int dealId;
    std::string contractNumber;
    int agentId;
    int borrowerId;
    std::vector<int> poolMembersIds;
    double amount;
    std::string currency;
    std::string startDate;
    std::string endDate;
    std::string status = "active";
    char addMore;

    std::cout << "Please insert deal details..." << std::endl;

    std::cout << "Deal ID: ";
    std::cin >> dealId;

    std::cout << "Contract number: ";
    std::cin >> contractNumber;

    std::cout << "Agent ID: ";
    std::cin >> agentId;

    std::cout << "Borrower ID: ";
    std::cin >> borrowerId;

    std::cout << "Enter pool members IDs (enter -1 to stop):" << std::endl;
    while (true) {
        int poolMemberId;
        std::cout << "Pool Member ID: ";
        std::cin >> poolMemberId;
        if (poolMemberId == -1) {
            break;
        }
        poolMembersIds.push_back(poolMemberId);
    }

    std::cout << "Project amount: ";
    std::cin >> amount;

    std::cout << "Currency: ";
    std::cin >> currency;

    std::cout << "Start date (YYYY-MM-DD): ";
    std::cin >> startDate;

    std::cout << "End date (YYYY-MM-DD): ";
    std::cin >> endDate;

    Deal newDeal(dealId, contractNumber, dbManager.getBankInstanceById(agentId), dbManager.getBanksInstancesByIds(poolMembersIds), dbManager.getBorrowerInstanceById(borrowerId), amount, currency, startDate, endDate, status);

    // Dummy function call with collected data
    if (dbManager.addDeal(&newDeal)) {
        std::cout << "Deal created successfully!" << std::endl;
        displayFormCreateFacilities(dbManager, newDeal);
    } else {
        std::cout << "Failed to create deal." << std::endl;
    }
}

void displayFormCreateFacilities(DatabaseManager& dbManager, Deal& deal) {
    double amount_left_to_attribute = deal.getAmount();
    std::vector<Facility> facilities;

    std::cout << "Creating facilities for deal: " << deal.getContractNumber() << std::endl;
    std::cout << "Total amount to attribute: " << amount_left_to_attribute << std::endl;

    while (amount_left_to_attribute > 0.0) {
        int facilityId;
        std::string startDate;
        std::string endDate;
        double amount;
        std::string currency;
        double interestRate;

        std::cout << "Enter Facility ID: ";
        std::cin >> facilityId;

        std::cout << "Enter Start Date (YYYY-MM-DD): ";
        std::cin >> startDate;

        std::cout << "Enter End Date (YYYY-MM-DD): ";
        std::cin >> endDate;

        std::cout << "Enter Amount: ";
        std::cin >> amount;
        if (amount > amount_left_to_attribute) {
            std::cout << "Amount exceeds the remaining amount to attribute. Setting amount to remaining value: " << amount_left_to_attribute << std::endl;
            amount = amount_left_to_attribute;
        }

        std::cout << "Enter Currency: ";
        std::cin >> currency;

        std::cout << "Enter Interest Rate: ";
        std::cin >> interestRate;

        std::vector<int> lenderBanksIds;
        std::vector<Bank*> lenders;

        std::cout << "Enter bank lenders IDs (enter -1 to stop):" << std::endl;
        while (true) {
            int lenderId;
            std::cout << "Bank lender ID: ";
            std::cin >> lenderId;
            if (lenderId == -1) {
                break;
            }
            lenderBanksIds.push_back(lenderId);
        }

        lenders = dbManager.getBanksInstancesByIds(lenderBanksIds);

        Facility facility = Facility(facilityId,&deal,startDate, endDate, amount, currency, lenders, interestRate);

        facilities.push_back(facility);
        amount_left_to_attribute -= amount;

        std::cout << "Facility added. Remaining amount to attribute: " << amount_left_to_attribute << std::endl;

        // Optionally, save the facility to the database
        // dbManager.addFacility(facility);  // Uncomment when addFacility is implemented
    }

    //Save all facilities to the database in a batch
    for (auto facility : facilities) {
        dbManager.addFacility(&facility);
    }

    std::cout << "All facilities created for the deal." << std::endl;
}

// Implementation of createBank function
void createBank(DatabaseManager& dbManager) {
    int id;
    std::string name;

    std::cout << "Enter Bank ID: ";
    std::cin >> id;
    std::cin.ignore(); // Ignore any newline character left in the input buffer
    std::cout << "Enter Bank Name: ";
    std::getline(std::cin, name);

    Bank newBank(id, name);

    dbManager.addBank(&newBank);

    std::cout << "Bank created: " << newBank.getName() << " with ID: " << newBank.getId() << std::endl;
}

// Implementation of createBorrower function
void createBorrower(DatabaseManager& dbManager) {
    int id;
    std::string name;

    std::cout << "Enter Borrower ID: ";
    std::cin >> id;
    std::cin.ignore(); // Ignore any newline character left in the input buffer
    std::cout << "Enter Borrower Name: ";
    std::getline(std::cin, name);

    Borrower newBorrower(id, name);

    dbManager.addBorrower(&newBorrower);

    std::cout << "Borrower created: " << newBorrower.getName() << " with ID: " << newBorrower.getId() << std::endl;
}

