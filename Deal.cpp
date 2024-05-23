#include "Deal.h"
#include "Facility.h"

Deal::Deal(int dealId, const std::string& contractNumber, Bank agent, std::vector<Bank> pool, Borrower borrower, double amount, const std::string& currency, const std::string& startDate, const std::string& endDate, const std::string& status)
        : dealId(dealId), contractNumber(contractNumber), agent(agent), pool(pool), borrower(borrower), amount(amount), currency(currency), startDate(startDate), endDate(endDate), status(status) {}

int Deal::getDealId() const {
    return dealId;
}

void Deal::setDealId(int dealId) {
    Deal::dealId = dealId;
}

const std::string &Deal::getContractNumber() const {
    return contractNumber;
}

void Deal::setContractNumber(const std::string &contractNumber) {
    Deal::contractNumber = contractNumber;
}

const Bank &Deal::getAgent() const {
    return agent;
}

void Deal::setAgent(const Bank &agent) {
    Deal::agent = agent;
}

const std::vector<Bank> &Deal::getPool() const {
    return pool;
}

void Deal::setPool(const std::vector<Bank> &pool) {
    Deal::pool = pool;
}

const Borrower &Deal::getBorrower() const {
    return borrower;
}

void Deal::setBorrower(const Borrower &borrower) {
    Deal::borrower = borrower;
}

double Deal::getAmount() const {
    return amount;
}

void Deal::setAmount(double amount) {
    Deal::amount = amount;
}

const std::string &Deal::getCurrency() const {
    return currency;
}

void Deal::setCurrency(const std::string &currency) {
    Deal::currency = currency;
}

const std::string &Deal::getStartDate() const {
    return startDate;
}

void Deal::setStartDate(const std::string &startDate) {
    Deal::startDate = startDate;
}

const std::string &Deal::getEndDate() const {
    return endDate;
}

void Deal::setEndDate(const std::string &endDate) {
    Deal::endDate = endDate;
}

const std::string &Deal::getStatus() const {
    return status;
}

void Deal::setStatus(const std::string &status) {
    Deal::status = status;
}

void Deal::checkStatus() {

    double facilitiesAmountRemaining = 0.0;

    for(auto facility : facilities){
        facilitiesAmountRemaining += facility.getAmount();
    }

    if( facilitiesAmountRemaining <= 0){
        status = "terminated";
    }

}

const std::vector<Facility>& Deal::getFacilities() const {
    return facilities;
}

void Deal::setFacilities(const std::vector<Facility>& facilities) {
    this->facilities = facilities;
}