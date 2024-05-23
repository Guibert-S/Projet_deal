//
// Created by Sam on 20/05/2024.
//

#ifndef UNTITLED1_PART_H
#define UNTITLED1_PART_H

#ifndef PART_H
#define PART_H

#include <string>
#include "Facility.h"

class Part {
public:

    Part(int partId, Facility facility, double amountRepaid, std::string repaymentDate);

    int getPartId() const;

    void setPartId(int partId);

    const Facility &getFacility() const;

    void setFacility(const Facility &facility);

    double getAmountRepaid() const;

    void setAmountRepaid(double amountRepaid);

    const std::string &getRepaymentDate() const;

    void setRepaymentDate(const std::string &repaymentDate);

    double computeInterestPayment();
    int daysBetweenDates(const std::string& startDateStr, const std::string& endDateStr);
    static tm parseDate(const std::string &dateStr);

    void receivePayment();

private:
    int partId;
    Facility facility;
    double amountRepaid;
    std::string repaymentDate;


};

#endif


#endif //UNTITLED1_PART_H
