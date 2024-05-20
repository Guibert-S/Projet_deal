//
// Created by Sam on 20/05/2024.
//

#ifndef UNTITLED1_DEAL_H
#define UNTITLED1_DEAL_H


#ifndef DEAL_H
#define DEAL_H

#include <string>
#include <vector>
#include "Bank.h"
#include "Borrower.h"

class Deal {
public:
    Deal(int dealId, const std::string& contractNumber, Bank* agent, const std::vector<Bank*>& pool, Borrower* borrower, double amount, const std::string& currency, const std::string& startDate, const std::string& endDate, const std::string& status);
    std::string getContractNumber() const;
    Bank* getAgent() const;
    std::vector<Bank*> getPool() const;
    Borrower* getBorrower() const;
    double getAmount() const;
    std::string getCurrency() const;
    std::string getStartDate() const;
    std::string getEndDate() const;
    std::string getStatus() const;

private:
    int dealId;
    std::string contractNumber;
    Bank* agent;
    std::vector<Bank*> pool;
    Borrower* borrower;
    double amount;
    std::string currency;
    std::string startDate;
    std::string endDate;
    std::string status;
};

#endif


#endif //UNTITLED1_DEAL_H
