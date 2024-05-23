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
#include "Facility.h"

class Deal {
public:
    Deal(int dealId, const std::string& contractNumber, Bank agent, std::vector<Bank> pool, Borrower borrower, double amount, const std::string& currency, const std::string& startDate, const std::string& endDate, const std::string& status);

    void checkStatus();

    int getDealId() const;

    void setDealId(int dealId);

    const std::string &getContractNumber() const;

    void setContractNumber(const std::string &contractNumber);

    const Bank &getAgent() const;

    void setAgent(const Bank &agent);

    const std::vector<Bank> &getPool() const;

    void setPool(const std::vector<Bank> &pool);

    const Borrower &getBorrower() const;

    void setBorrower(const Borrower &borrower);

    double getAmount() const;

    void setAmount(double amount);

    const std::string &getCurrency() const;

    void setCurrency(const std::string &currency);

    const std::string &getStartDate() const;

    void setStartDate(const std::string &startDate);

    const std::string &getEndDate() const;

    void setEndDate(const std::string &endDate);

    const std::string &getStatus() const;

    void setStatus(const std::string &status);

    const std::vector<Facility> getFacilities() const;

    void setFacilities(const std::vector<Facility> facilities);

private:
    int dealId;
    std::string contractNumber;
    Bank agent;
    std::vector<Bank> pool;
    Borrower borrower;
    double amount;
    std::string currency;
    std::string startDate;
    std::string endDate;
    std::string status;
    std::vector<Facility> facilities = {};
};

#endif


#endif //UNTITLED1_DEAL_H
