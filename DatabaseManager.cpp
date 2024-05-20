
#include <iostream>
#include "DatabaseManager.h"


DatabaseManager::DatabaseManager(const std::string& dbHost, const std::string& user, const std::string& passwd, const std::string& dbName) {
    driver = get_driver_instance();
    conn = driver->connect(dbHost, user, passwd);
    conn->setSchema(dbName);
}

DatabaseManager::~DatabaseManager() {
    delete conn;
}

bool DatabaseManager::addBank(const std::string& name) {
    try {
        std::unique_ptr<sql::PreparedStatement> pstmt(conn->prepareStatement("INSERT INTO banks (name) VALUES (?)"));
        pstmt->setString(1, name);
        pstmt->executeUpdate();
        return true;
    } catch (sql::SQLException& e) {
        std::cerr << "SQLException: " << e.what() << std::endl;
        return false;
    }
}

std::vector<Bank> DatabaseManager::getAllBanks() {
    std::vector<Bank> banks;
    try {
        std::unique_ptr<sql::Statement> stmt(conn->createStatement());
        std::unique_ptr<sql::ResultSet> res(stmt->executeQuery("SELECT bank_id, name FROM banks"));
        while (res->next()) {
            banks.emplace_back(res->getInt("bank_id"), res->getString("name"));
        }
    } catch (sql::SQLException& e) {
        std::cerr << "SQLException: " << e.what() << std::endl;
    }
    return banks;
}

// Add similar methods for other entities (Borrowers, Deals, Facilities, Lenders, Parts, Portfolios)
