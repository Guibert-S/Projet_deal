#include "Bank.h"

Bank::Bank(int id, const std::string& name) : id(id), name(name) {}

int Bank::getId() const {
    return id;
}

std::string Bank::getName() const {
    return name;
}

void Bank::setId(int id) {
    Bank::id = id;
}

void Bank::setName(const std::string &name) {
    Bank::name = name;
}
