#ifndef UNTITLED1_DATABASEMANAGER_H
#define UNTITLED1_DATABASEMANAGER_H

#include <pqxx/pqxx>
#include <vector>
#include "Bank.h"
#include "Borrower.h"
#include "Deal.h"
#include "Facility.h"
#include "Part.h"
#include "Portfolio.h"

class DatabaseManager {
public:
    DatabaseManager(const std::string& connectionString);
    ~DatabaseManager();

    // Methods to handle banks
    bool addBank(const int id, const std::string& name);
    bool updateBank(Bank* bank);
    std::vector<Bank*> getAllBanks();
    Bank* getBankById(const int id);
    Bank* getBankByName(const std::string name);
    std::vector<Bank*> getBanksInstancesByIds(const std::vector<int> &bank_ids);
    Bank* getBankInstanceById(const int id);

    // Methods to handle borrowers
    bool addBorrower(const int id, const std::string& name);
    bool updateBorrower(Borrower* borrower);
    std::vector<Borrower*> getAllBorrowers();
    Borrower* getBorrowerById(const int id);
    Borrower* getBorrowerByName(const std::string name);
    Borrower* getBorrowerInstanceById(const int id);
    std::vector<Borrower*> getBorrowersInstancesByIds(const std::vector<int> &borrower_ids, const std::vector<Borrower*> borrowers);

    // Methods to handle deals
    bool addDeal(Deal* deal);
    bool updateDeal(Deal* deal);
    std::vector<Deal*> getAllDeals();
    Deal* getDealById(const int dealId);
    Deal* getDealInstanceById(const int id);
    std::vector<int> getLendersIdForDealById(const int dealId);

    // Methods to handle facilities
    Facility* getFacilityById(const int facilityId);
    bool updateFacility(Facility* facility);
    std::vector<Facility*> getAllFacilities();
    std::vector<int> getLendersIdForFacilityById(const int facilityId);
    Facility* getFacilityInstanceById(const int id);

    // Methods to handle parts
    std::vector<Part*> getAllParts();
    Part* getPartById(const int partId);
    bool updatePart(Part* part);
    Part * getPartInstanceById(const int id);
    std::vector<Part*> getPartsInstancesByIds(const std::vector<int> part_ids);

    Portfolio* getPortfolioById(const int portfolioId);
    std::vector<Part*> getPartsOfPortfolioById(const int portfolioId);

    std::vector<Portfolio*> getAllPortfolios();

    std::vector<Bank *> &getBanks();
    std::vector<Borrower*>& getBorrowers();
    std::vector<Deal*>& getDeals();
    std::vector<Facility*>& getFacilities();
    std::vector<Part*>& getParts();
    std::vector<Portfolio*>& getPortfolios();

private:
    pqxx::connection conn;
    std::vector<Bank*> banks;
    std::vector<Borrower*> borrowers;
    std::vector<Deal*> deals;
    std::vector<Facility*> facilities;
    std::vector<Part*> parts;
    std::vector<Portfolio*> portfolios;

    bool insertBank(Bank* bank);

    void getAllFacilitesPerDeal();


    Portfolio *getPortoflioInstanceById(const int id);
};

#endif //UNTITLED1_DATABASEMANAGER_H
