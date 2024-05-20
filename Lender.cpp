
#include "Lender.h"

Lender::Lender(int lenderId, Bank* bank) : lenderId(lenderId), bank(bank) {}

int Lender::getLenderId() const {
    return lenderId;
}

Bank* Lender::getBank() const {
    return bank;
}
