//
// Created by Sam on 20/05/2024.
//

#ifndef UNTITLED1_LENDER_H
#define UNTITLED1_LENDER_H

#include "Bank.h"

class Lender {
public:
    Lender(int lenderId, Bank* bank);
    int getLenderId() const;
    Bank* getBank() const;

private:
    int lenderId;
    Bank* bank;
};

#endif //UNTITLED1_LENDER_H
