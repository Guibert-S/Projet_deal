#include <iostream>
#include "DatabaseManager.h"

DatabaseManager::DatabaseManager(const std::string& connectionString) : conn(connectionString) {
    if (!conn.is_open()) {
        throw std::runtime_error("Cannot open database");
    }
    this->banks = this->getAllBanks();
    this->borrowers = this->getAllBorrowers();
    this->deals = this->getAllDeals();
    this->facilities = this->getAllFacilities();
    this->getAllFacilitesPerDeal();
    this->parts = this->getAllParts();
    this->portfolios = this->getAllPortfolios();
}

DatabaseManager::~DatabaseManager() {
    for (auto bank : banks) delete bank;
    for (auto borrower : borrowers) delete borrower;
    for (auto deal : deals) delete deal;
    for (auto facility : facilities) delete facility;
    for (auto part : parts) delete part;
    for (auto portfolio : portfolios) delete portfolio;
}

bool DatabaseManager::addBank(Bank *bank) {
    try {
        pqxx::work W(conn);
        conn.prepare("insert_bank", "INSERT INTO banks (bank_id, name) VALUES ($1, $2)");
        W.exec_prepared("insert_bank", bank->getId(), bank->getName());
        W.exec("DEALLOCATE " + conn.esc("insert_bank"));
        conn.prepare("insert_deal_lenders", "INSERT INTO lenders (lender_id, bank_id) VALUES ($1, $2)");
        W.exec_prepared("insert_deal_lenders", bank->getId(), bank->getId() );
        W.exec("DEALLOCATE " + conn.esc("insert_deal_lenders"));
        W.commit();
        this->getBanks().push_back(bank);
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
        return false;
    }
}

bool DatabaseManager::updateBank(Bank* bank) {
    try {
        pqxx::work W(conn);
        conn.prepare("update_bank", "UPDATE banks SET name = $2 WHERE bank_id = $1");
        W.exec_prepared("update_bank", bank->getId(), bank->getName());
        W.exec("DEALLOCATE " + conn.esc("update_bank"));
        W.commit();
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
        return false;
    }
}


std::vector<Bank*> DatabaseManager::getAllBanks() {
    std::vector<Bank*> banks;
    try {
        pqxx::nontransaction N(conn);
        pqxx::result R(N.exec("SELECT bank_id, name FROM banks"));
        N.commit();
        for (auto row : R) {
            banks.push_back(new Bank(row["bank_id"].as<int>(), row["name"].as<std::string>()));
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    return banks;
}

Bank* DatabaseManager::getBankById(const int bankId) {
    Bank* bank = nullptr;
    try {
        pqxx::nontransaction N(conn);
        pqxx::result R(N.exec("SELECT bank_id, name FROM banks WHERE bank_id = " + N.quote(bankId)));
        N.commit();
        if (!R.empty()) {
            bank = new Bank(R[0]["bank_id"].as<int>(), R[0]["name"].as<std::string>());
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    return bank;
}

Bank* DatabaseManager::getBankByName(const std::string bankName) {
    Bank* bank = nullptr;
    try {
        pqxx::nontransaction N(conn);
        pqxx::result R(N.exec("SELECT bank_id, name FROM banks WHERE name = " + N.quote(bankName)));
        N.commit();
        if (!R.empty()) {
            bank = new Bank(R[0]["bank_id"].as<int>(), R[0]["name"].as<std::string>());
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    return bank;
}

Bank* DatabaseManager::getBankInstanceById(const int id) {
    for (const auto& bank : this->banks) {
        if (bank->getId() == id) {
            return bank;
        }
    }
    return nullptr;
}

std::vector<Bank*> DatabaseManager::getBanksInstancesByIds(const std::vector<int> &bank_ids) {
    std::vector<Bank*> result;
    for (const auto& bank : this->banks) {
        if (std::find(bank_ids.begin(), bank_ids.end(), bank->getId()) != bank_ids.end()) {
            result.push_back(bank);
        }
    }
    return result;
}

std::vector<Borrower*> DatabaseManager::getBorrowersInstancesByIds(const std::vector<int> &borrower_ids, const std::vector<Borrower*> borrowers) {
    std::vector<Borrower*> result;
    for (const auto& borrower : borrowers) {
        if (std::find(borrower_ids.begin(), borrower_ids.end(), borrower->getId()) != borrower_ids.end()) {
            result.push_back(borrower);
        }
    }
    return result;
}

bool DatabaseManager::addBorrower(Borrower *borrower) {
    try {
        pqxx::work W(conn);
        conn.prepare("insert_borrower", "INSERT INTO borrowers (borrower_id, name) VALUES ($1, $2)");
        W.exec_prepared("insert_borrower", borrower->getId(), borrower->getName());
        W.exec("DEALLOCATE " + conn.esc("insert_borrower"));
        W.commit();
        this->getBorrowers().push_back(borrower);
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
        return false;
    }
}

bool DatabaseManager::updateBorrower(Borrower* borrower) {
    try {
        pqxx::work W(conn);
        conn.prepare("update_borrower", "UPDATE borrowers SET name = $2 WHERE borrower_id = $1");
        W.exec_prepared("update_borrower", borrower->getId(), borrower->getName());
        W.exec("DEALLOCATE " + conn.esc("update_borrower"));
        W.commit();
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
        return false;
    }
}

std::vector<Borrower*> DatabaseManager::getAllBorrowers() {
    std::vector<Borrower*> borrowers;
    try {
        pqxx::nontransaction N(conn);
        pqxx::result R(N.exec("SELECT borrower_id, name FROM borrowers"));
        N.commit();
        for (auto row : R) {
            borrowers.push_back(new Borrower(row["borrower_id"].as<int>(), row["name"].as<std::string>()));
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    return borrowers;
}

Borrower* DatabaseManager::getBorrowerById(const int borrower_id) {
    Borrower* borrower = nullptr;
    try {
        pqxx::nontransaction N(conn);
        pqxx::result R(N.exec("SELECT borrower_id, name FROM borrowers WHERE borrower_id = " + N.quote(borrower_id)));
        if (!R.empty()) {
            borrower = new Borrower(R[0]["borrower_id"].as<int>(), R[0]["name"].as<std::string>());
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    return borrower;
}

Borrower* DatabaseManager::getBorrowerByName(const std::string borrowerName) {
    Borrower* borrower = nullptr;
    try {
        pqxx::nontransaction N(conn);
        pqxx::result R(N.exec("SELECT borrower_id, name FROM borrowers WHERE name = " + N.quote(borrowerName)));
        N.commit();
        if (!R.empty()) {
            borrower = new Borrower(R[0]["borrower_id"].as<int>(), R[0]["name"].as<std::string>());
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    return borrower;
}

Borrower* DatabaseManager::getBorrowerInstanceById(const int id) {
    for (const auto& borrower : this->borrowers) {
        if (borrower->getId() == id) {
            return borrower;
        }
    }
    return nullptr;
}

std::vector<int> DatabaseManager::getLendersIdForDealById(const int dealId) {
    std::vector<int> ids;
    try {
        pqxx::nontransaction N(conn);
        pqxx::result R(N.exec("SELECT lenders.lender_id FROM lenders JOIN public.banks b ON lenders.bank_id = b.bank_id WHERE lenders.lender_id IN (SELECT facility_lenders.lender_id FROM facility_lenders WHERE facility_lenders.facility_id IN (SELECT facility_id FROM facilities WHERE deal_id = " + N.quote(dealId) + "))"));
        N.commit();
        for (auto row : R) {
            ids.push_back(row["lender_id"].as<int>());
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    return ids;
}

Deal* DatabaseManager::getDealById(const int dealId) {
    Deal* deal = nullptr;
    std::vector<int> lender_ids = DatabaseManager::getLendersIdForDealById(dealId);
    try {
        pqxx::nontransaction N(conn);
        pqxx::result R(N.exec("SELECT * FROM deals WHERE deal_id = " + N.quote(dealId)));
        N.commit();
        if (!R.empty()) {
            deal = new Deal(R[0]["deal_id"].as<int>(), R[0]["contract_number"].as<std::string>(),
                            DatabaseManager::getBankInstanceById(R[0]["agent_id"].as<int>()), DatabaseManager::getBanksInstancesByIds(lender_ids),
                            DatabaseManager::getBorrowerInstanceById(R[0]["borrower_id"].as<int>()), R[0]["project_amount"].as<double>(),
                            R[0]["currency"].as<std::string>(), R[0]["start_date"].as<std::string>(), R[0]["end_date"].as<std::string>(),
                            R[0]["status"].as<std::string>());
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    return deal;
}

std::vector<Deal*> DatabaseManager::getAllDeals() {
    std::vector<Deal*> deals;
    std::vector<int> lender_ids;
    try {
        pqxx::nontransaction N(conn);
        pqxx::result R(N.exec("SELECT * FROM deals"));
        N.commit();
        for (auto row : R) {
            lender_ids = DatabaseManager::getLendersIdForDealById(row["deal_id"].as<int>());
            deals.push_back(new Deal(row["deal_id"].as<int>(), row["contract_number"].as<std::string>(),
                                     DatabaseManager::getBankInstanceById(row["agent_id"].as<int>()), DatabaseManager::getBanksInstancesByIds(lender_ids),
                                     DatabaseManager::getBorrowerInstanceById(row["borrower_id"].as<int>()), row["project_amount"].as<double>(),
                                     row["currency"].as<std::string>(), row["start_date"].as<std::string>(), row["end_date"].as<std::string>(),
                                     row["status"].as<std::string>()));
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    return deals;
}

bool DatabaseManager::updateDeal(Deal* deal) {
    try {
        pqxx::work W(conn);
        conn.prepare("update_deal", "UPDATE deals SET contract_number = $2, agent_id = $3, borrower_id = $4, project_amount = $5, currency = $6, start_date = $7, end_date = $8, status = $9 WHERE deal_id = $1");
        W.exec_prepared("update_deal", deal->getDealId(), deal->getContractNumber(), deal->getAgent()->getId(), deal->getBorrower()->getId(), deal->getAmount(), deal->getCurrency(), deal->getStartDate(), deal->getEndDate(), deal->getStatus());
        W.exec("DEALLOCATE " + conn.esc("update_deal"));
        W.commit();
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
        return false;
    }
}

bool DatabaseManager::addDeal(Deal* deal) {
    try {
        pqxx::work W(conn);
        conn.prepare("insert_deal", "INSERT INTO deals (deal_id, contract_number, agent_id, borrower_id, project_amount, currency, start_date, end_date, status) VALUES ($1, $2, $3, $4, $5, $6, $7, $8, $9)");
        W.exec_prepared("insert_deal", deal->getDealId(), deal->getContractNumber(), deal->getAgent()->getId(), deal->getBorrower()->getId(), deal->getAmount(), deal->getCurrency(), deal->getStartDate(), deal->getEndDate(), deal->getStatus());
        W.exec("DEALLOCATE " + conn.esc("insert_deal"));
        W.commit();
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
        return false;
    }
}

Deal* DatabaseManager::getDealInstanceById(const int id) {
    for (const auto& deal : this->deals) {
        if (deal->getDealId() == id) {
            return deal;
        }
    }
    return nullptr;
}

std::vector<int> DatabaseManager::getLendersIdForFacilityById(const int facilityId) {
    std::vector<int> ids;
    try {
        pqxx::nontransaction N(conn);
        pqxx::result R(N.exec("SELECT lender_id FROM facility_lenders WHERE facility_id = " + N.quote(facilityId)));
        N.commit();
        for (auto row : R) {
            ids.push_back(row["lender_id"].as<int>());
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    return ids;
}

Facility* DatabaseManager::getFacilityById(const int facilityId) {
    Facility* facility = nullptr;
    std::vector<int> lender_ids;
    try {
        pqxx::nontransaction N(conn);
        pqxx::result R(N.exec("SELECT * FROM facilities WHERE facility_id = " + N.quote(facilityId)));
        N.commit();
        if (!R.empty()) {
            lender_ids = this->getLendersIdForFacilityById(R[0]["facility_id"].as<int>());
            facility = new Facility(R[0]["facility_id"].as<int>(), this->getDealInstanceById(R[0]["deal_id"].as<int>()), R[0]["start_date"].as<std::string>(), R[0]["end_date"].as<std::string>(), R[0]["amount"].as<double>(), R[0]["currency"].as<std::string>(),
                                    DatabaseManager::getBanksInstancesByIds(lender_ids), R[0]["interest_rate"].as<double>());
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    return facility;
}

bool DatabaseManager::updateFacility(Facility* facility) {
    try {
        pqxx::work W(conn);
        conn.prepare("update_facility", "UPDATE facilities SET deal_id = $2, start_date = $3, end_date = $4, amount = $5, currency = $6, interest_rate = $7 WHERE facility_id = $1");
        W.exec_prepared("update_facility", facility->getFacilityId(), facility->getDeal()->getDealId(), facility->getStartDate(), facility->getEndDate(), facility->getAmount(), facility->getCurrency(), facility->getInterestRate());
        W.exec("DEALLOCATE " + conn.esc("update_facility"));
        W.commit();
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
        return false;
    }
}

std::vector<Facility*> DatabaseManager::getAllFacilities() {
    std::vector<Facility*> facilities;
    std::vector<int> lender_ids;
    try {
        pqxx::nontransaction N(conn);
        pqxx::result R(N.exec("SELECT * FROM facilities"));
        N.commit();
        for (auto row : R) {
            lender_ids = this->getLendersIdForFacilityById(row["facility_id"].as<int>());
            facilities.push_back(new Facility(row["facility_id"].as<int>(), this->getDealInstanceById(row["deal_id"].as<int>()), row["start_date"].as<std::string>(), row["end_date"].as<std::string>(), row["amount"].as<double>(), row["currency"].as<std::string>(),
                                              DatabaseManager::getBanksInstancesByIds(lender_ids), row["interest_rate"].as<double>()));
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    return facilities;
}

Facility* DatabaseManager::getFacilityInstanceById(const int id) {
    for (const auto& facility : this->facilities) {
        if (facility->getFacilityId() == id) {
            return facility;
        }
    }
    return nullptr;
}

Part* DatabaseManager::getPartById(const int partId) {
    Part* part = nullptr;
    try {
        pqxx::nontransaction N(conn);
        pqxx::result R(N.exec("SELECT * FROM parts WHERE part_id = " + N.quote(partId)));
        N.commit();
        if (!R.empty()) {
            part = new Part(R[0]["part_id"].as<int>(), this->getFacilityInstanceById(R[0]["facility_id"].as<int>()), R[0]["amount_repaid"].as<double>(), R[0]["repayment_date"].as<std::string>());
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    return part;
}

std::vector<Part*> DatabaseManager::getAllParts() {
    std::vector<Part*> parts;
    try {
        pqxx::nontransaction N(conn);
        pqxx::result R(N.exec("SELECT * FROM parts"));
        N.commit();
        for (auto row : R) {
            if( row["repayment_date"].is_null()) {
                parts.push_back(
                        new Part(row["part_id"].as<int>(), this->getFacilityInstanceById(row["facility_id"].as<int>()),
                                 row["amount_repaid"].as<double>(), ""));
            } else {
                parts.push_back(
                        new Part(row["part_id"].as<int>(), this->getFacilityInstanceById(row["facility_id"].as<int>()),
                                 row["amount_repaid"].as<double>(), row["repayment_date"].as<std::string>()));
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    return parts;
}

bool DatabaseManager::updatePart(Part* part) {
    try {
        pqxx::work W(conn);
        conn.prepare("update_part", "UPDATE parts SET facility_id = $2, amount_repaid = $3, repayment_date = $4 WHERE part_id = $1");
        W.exec_prepared("update_part", part->getPartId(), part->getFacility()->getFacilityId(), part->getAmountRepaid(), part->getRepaymentDate());
        W.exec("DEALLOCATE " + conn.esc("update_part"));
        W.commit();
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
        return false;
    }
}

Part * DatabaseManager::getPartInstanceById(const int id) {
    for (auto& part : this->parts) {
        if (part->getPartId() == id) {
            return part;
        }
    }
    return nullptr;
}

std::vector<Part*> DatabaseManager::getPartsInstancesByIds(const std::vector<int> part_ids) {
    std::vector<Part*> result;
    for (const auto& part : this->parts) {
        if (std::find(part_ids.begin(), part_ids.end(), part->getPartId()) != part_ids.end()) {
            result.push_back(part);
        }
    }
    return result;
}

std::vector<Part*> DatabaseManager::getPartsOfPortfolioById(const int portfolioId) {
    std::vector<int> partIds;
    try {
        pqxx::nontransaction N(conn);
        pqxx::result R(N.exec("SELECT part_id FROM portfolio_positions WHERE portfolio_id = " + N.quote(portfolioId)));
        N.commit();
        for (auto row : R) {
            partIds.push_back(row["part_id"].as<int>());
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    return DatabaseManager::getPartsInstancesByIds(partIds);
}

Portfolio* DatabaseManager::getPortfolioById(const int portfolioId) {
    Portfolio* portfolio = nullptr;
    std::vector<Part*> partsOfPortfolio;
    try {
        pqxx::nontransaction N(conn);
        pqxx::result R(N.exec("SELECT * FROM portfolios WHERE portfolio_id = " + N.quote(portfolioId)));
        N.commit();
        if (!R.empty()) {
            partsOfPortfolio = DatabaseManager::getPartsOfPortfolioById(R[0]["portfolio_id"].as<int>());
            portfolio = new Portfolio(R[0]["portfolio_id"].as<int>(), DatabaseManager::getBankInstanceById(R[0]["owner_id"].as<int>()), R[0]["description"].as<std::string>(), partsOfPortfolio);
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    return portfolio;
}

Portfolio* DatabaseManager::getPortoflioInstanceById(const int id) {
    for (const auto& portfolio : this->portfolios) {
        if (portfolio->getPortfolioId() == id) {
            return portfolio;
        }
    }
    return nullptr;
}

std::vector<Portfolio*> DatabaseManager::getAllPortfolios() {
    std::vector<Portfolio*> portfolios;
    std::vector<Part*> partsOfPortfolio;
    try {
        pqxx::nontransaction N(conn);
        pqxx::result R(N.exec("SELECT * FROM portfolios"));
        N.commit();
        for (auto row : R) {
            partsOfPortfolio = DatabaseManager::getPartsOfPortfolioById(row["portfolio_id"].as<int>());
            portfolios.push_back(new Portfolio(row["portfolio_id"].as<int>(), DatabaseManager::getBankInstanceById(row["owner_id"].as<int>()), row["description"].as<std::string>(), partsOfPortfolio));
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    return portfolios;
}

void DatabaseManager::getAllFacilitesPerDeal() {
    std::vector<Facility*> facilitiesPerDeal;
    for (auto& deal : deals) {
        facilitiesPerDeal.clear();
        for (auto& facility : facilities) {
            if (deal->getDealId() == facility->getDeal()->getDealId()) {
                facilitiesPerDeal.push_back(facility);
            }
        }
        deal->setFacilities(facilitiesPerDeal);
    }
}

std::vector<Bank*>& DatabaseManager::getBanks() {
    return banks;
}

std::vector<Borrower*>& DatabaseManager::getBorrowers() {
    return borrowers;
}

std::vector<Deal*>& DatabaseManager::getDeals() {
    return deals;
}

std::vector<Facility*>& DatabaseManager::getFacilities() {
    return facilities;
}

std::vector<Part*>& DatabaseManager::getParts() {
    return parts;
}

std::vector<Portfolio*>& DatabaseManager::getPortfolios() {
    return portfolios;
}

bool DatabaseManager::addFacility(Facility* facility) {

    try {
        pqxx::work W(conn);
        conn.prepare("insert_facility",
                     "INSERT INTO facilities (facility_id, deal_id, start_date, end_date, amount, currency, interest_rate) VALUES ($1, $2, $3, $4, $5, $6, $7)");
        W.exec_prepared("insert_facility", facility->getFacilityId(),facility->getDeal()->getDealId(), facility->getStartDate(), facility->getEndDate(), facility->getAmount(), facility->getCurrency(), facility->getInterestRate());
        W.exec("DEALLOCATE " + conn.esc("insert_facility"));
        // W.commit();
        for(auto lender: facility->getLenders()) {
            conn.prepare("insert_facility_lender",
                         "INSERT INTO facility_lenders (facility_id, lender_id) VALUES ($1, $2)");
            W.exec_prepared("insert_facility_lender", facility->getFacilityId(),lender->getId());
            W.exec("DEALLOCATE " + conn.esc("insert_facility_lender"));
            //
        }
        W.commit();
        this->getFacilities().push_back(facility);
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
        return false;
    }

}
