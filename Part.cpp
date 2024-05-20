
#include "Part.h"

Part::Part(int partId, int facilityId, double amountRepaid, const std::string& repaymentDate)
        : partId(partId), facilityId(facilityId), amountRepaid(amountRepaid), repaymentDate(repaymentDate) {}

int Part::getPartId() const {
    return partId;
}

int Part::getFacilityId() const {
    return facilityId;
}

double Part::getAmountRepaid() const {
    return amountRepaid;
}

std::string Part::getRepaymentDate() const {
    return repaymentDate;
}
