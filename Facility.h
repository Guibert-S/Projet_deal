//
// Created by Sam on 20/05/2024.
//

#ifndef UNTITLED1_FACILITY_H
#define UNTITLED1_FACILITY_H

#include <string>
#include <vector>
#include "Lender.h"

class Facility {
public:
    Facility(int facilityId, const std::string& startDate, const std::string& endDate, double amount, const std::string& currency, const std::vector<Lender*>& lenders);
    int getFacilityId() const;
    std::string getStartDate() const;
    std::string getEndDate() const;
    double getAmount() const;
    std::string getCurrency() const;
    std::vector<Lender*> getLenders() const;

private:
    int facilityId;
    std::string startDate;
    std::string endDate;
    double amount;
    std::string currency;
    std::vector<Lender*> lenders;
};

#endif //UNTITLED1_FACILITY_H
