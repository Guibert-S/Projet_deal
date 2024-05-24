#include "Portfolio.h"

Portfolio::Portfolio(int portfolioId, Bank* owner, const std::string& description, std::vector<Part*> parts)
        : portfolioId(portfolioId), owner(owner), description(description), parts(parts) {}

int Portfolio::getPortfolioId() const {
    return portfolioId;
}

Bank* Portfolio::getOwner() const {
    return owner;
}

std::string Portfolio::getDescription() const {
    return description;
}

void Portfolio::addPart(Part* part) {
    parts.push_back(part);
}

std::vector<Part*> Portfolio::getParts() const {
    return parts;
}

double Portfolio::getPortfolioValue() {
    double amount = 0.0;
    for(auto& part : parts){
        amount += part->getAmountRepaid();
    }
    return amount;
}
