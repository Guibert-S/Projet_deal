#include "Facility.h"
#include "Deal.h"

Facility::Facility(int facilityId, const Deal& deal, const std::string& startDate, const std::string& endDate, double amount, const std::string& currency, const std::vector<Bank>& lenders, double interestRate)
        : facilityId(facilityId), deal(new Deal(deal)), startDate(startDate), endDate(endDate), amount(amount), currency(currency), lenders(lenders), interestRate(interestRate) {}

int Facility::getFacilityId() const {
    return facilityId;
}

void Facility::setFacilityId(int facilityId) {
    Facility::facilityId = facilityId;
}

const std::string& Facility::getStartDate() const {
    return startDate;
}

void Facility::setStartDate(const std::string& startDate) {
    Facility::startDate = startDate;
}

const std::string& Facility::getEndDate() const {
    return endDate;
}

void Facility::setEndDate(const std::string& endDate) {
    Facility::endDate = endDate;
}

double Facility::getAmount() const {
    return amount;
}

void Facility::setAmount(double amount) {
    Facility::amount = amount;
}

const std::string& Facility::getCurrency() const {
    return currency;
}

void Facility::setCurrency(const std::string& currency) {
    Facility::currency = currency;
}

const std::vector<Bank>& Facility::getLenders() const {
    return lenders;
}

void Facility::setLenders(const std::vector<Bank>& lenders) {
    Facility::lenders = lenders;
}

const Deal& Facility::getDeal() const {
    return *deal;
}

void Facility::setDeal(const Deal& deal) {
    *this->deal = deal;
}

double Facility::getInterestRate() const {
    return interestRate;
}

void Facility::setInterestRate(double interestRate) {
    Facility::interestRate = interestRate;
}

void Facility::checkAmountToBeRepaid() {
    // Implementation
}

void Facility::checkDealStatus() {
    deal->checkStatus();
}
