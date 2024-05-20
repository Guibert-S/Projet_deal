#include "Facility.h"

Facility::Facility(int facilityId, const std::string& startDate, const std::string& endDate, double amount, const std::string& currency, const std::vector<Lender*>& lenders)
        : facilityId(facilityId), startDate(startDate), endDate(endDate), amount(amount), currency(currency), lenders(lenders) {}

int Facility::getFacilityId() const {
    return facilityId;
}

std::string Facility::getStartDate() const {
    return startDate;
}

std::string Facility::getEndDate() const {
    return endDate;
}

double Facility::getAmount() const {
    return amount;
}

std::string Facility::getCurrency() const {
    return currency;
}

std::vector<Lender*> Facility::getLenders() const {
    return lenders;
}
