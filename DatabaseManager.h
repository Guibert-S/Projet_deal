

#ifndef UNTITLED1_DATABASEMANAGER_H
#define UNTITLED1_DATABASEMANAGER_H

#include <jdbc/cppconn/driver.h>
#include <jdbc/cppconn/connection.h>
#include <jdbc/cppconn/statement.h>
#include <jdbc/cppconn/resultset.h>
#include <jdbc/cppconn/prepared_statement.h>


#include <vector>
#include "Bank.h"
#include "Borrower.h"
#include "Deal.h"
#include "Facility.h"
#include "Lender.h"
#include "Part.h"
#include "Portfolio.h"


class DatabaseManager {
public:
    DatabaseManager(const std::string& dbHost, const std::string& user, const std::string& passwd, const std::string& dbName);
    ~DatabaseManager();

    // Methods to handle banks
    bool addBank(const std::string& name);
    std::vector<Bank> getAllBanks();

    // Methods to handle borrowers
    bool addBorrower(const std::string& name);
    std::vector<Borrower> getAllBorrowers();

    // Methods to handle deals
    bool createDeal(const std::string& contractNumber, int agentId, int borrowerId, double amount, const std::string& currency, const std::string& startDate, const std::string& endDate, const std::string& status);
    std::vector<Deal> getAllDeals();

    // Methods to handle facilities
    bool addFacility(int dealId, const std::string& startDate, const std::string& endDate, double amount, const std::string& currency);
    std::vector<Facility> getFacilitiesForDeal(int dealId);

    // Methods to handle lenders
    bool addLender(int bankId);
    std::vector<Lender> getAllLenders();

    // Methods to handle parts
    bool addPart(int facilityId, double amountRepaid, const std::string& repaymentDate);
    std::vector<Part> getPartsForFacility(int facilityId);

    // Methods to handle portfolios
    bool createPortfolio(int ownerId, const std::string& description);
    std::vector<Portfolio> getPortfolios();

private:
    sql::Driver *driver;
    sql::Connection* conn;
};


#endif //UNTITLED1_DATABASEMANAGER_H
