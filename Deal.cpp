#include "Deal.h"

Deal::Deal(int dealId, const std::string& contractNumber, Bank* agent, const std::vector<Bank*>& pool, Borrower* borrower, double amount, const std::string& currency, const std::string& startDate, the std::string& endDate, const std::string& status)
        : dealId(dealId), contractNumber(contractNumber), agent(agent), pool(pool), borrower(borrower), amount(amount), currency(currency), startDate(startDate), endDate(endDate), status(status) {}

std::string Deal::getContractNumber() const {
    return contractNumber;
}

Bank* Deal::getAgent() const {
    return agent;
}

std::vector<Bank*> Deal::getPool() const {
    return pool;
}

Borrower* Deal::getBorrower() const {
    return borrower;
}

double Deal::getAmount() const {
    return amount;
}

std::string Deal::getCurrency() const {
    return currency;
}

std::string Deal::getStartDate() const {
    return startDate;
}

std::string Deal::getEndDate() const {
    return endDate;
}

std::string Deal::getStatus() const {
    return status;
}
