//
// Created by Sam on 20/05/2024.
//

#include "Borrower.h"

Borrower::Borrower(int id, const std::string& name) : id(id), name(name) {}

int Borrower::getId() const {
    return id;
}

std::string Borrower::getName() const {
    return name;
}
