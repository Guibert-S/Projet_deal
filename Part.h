//
// Created by Sam on 20/05/2024.
//

#ifndef UNTITLED1_PART_H
#define UNTITLED1_PART_H

#ifndef PART_H
#define PART_H

#include <string>

class Part {
public:
    Part(int partId, int facilityId, double amountRepaid, const std::string& repaymentDate);
    int getPartId() const;
    int getFacilityId() const;
    double getAmountRepaid() const;
    std::string getRepaymentDate() const;

private:
    int partId;
    int facilityId;
    double amountRepaid;
    std::string repaymentDate;
};

#endif


#endif //UNTITLED1_PART_H
