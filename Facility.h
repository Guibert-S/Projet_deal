//
// Created by Sam on 20/05/2024.
//
#ifndef UNTITLED1_FACILITY_H
#define UNTITLED1_FACILITY_H

#include <string>
#include <vector>
#include "Lender.h"

// Forward declaration of Deal class
class Deal;

class Facility {
public:
    Facility(int facilityId, const Deal& deal, const std::string& startDate, const std::string& endDate,
             double amount, const std::string& currency, const std::vector<Bank>& lenders, double interestRate);

    int getFacilityId() const;
    void setFacilityId(int facilityId);

    const std::string& getStartDate() const;
    void setStartDate(const std::string& startDate);

    const std::string& getEndDate() const;
    void setEndDate(const std::string& endDate);

    double getAmount() const;
    void setAmount(double amount);

    const std::string& getCurrency() const;
    void setCurrency(const std::string& currency);

    const std::vector<Bank>& getLenders() const;
    void setLenders(const std::vector<Bank>& lenders);

    const Deal& getDeal() const;
    void setDeal(const Deal& deal);

    double getInterestRate() const;
    void setInterestRate(double interestRate);

    void checkAmountToBeRepaid();
    void checkDealStatus();

private:
    int facilityId;
    Deal* deal;  // Use a pointer to avoid circular dependency
    std::string startDate;
    std::string endDate;
    double amount;
    double interestRate;
    std::string currency;
    std::vector<Bank> lenders;
};

#endif // UNTITLED1_FACILITY_H
