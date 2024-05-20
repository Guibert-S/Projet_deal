#include "Portfolio.h"

Portfolio::Portfolio(int portfolioId, int ownerId, const std::string& description)
        : portfolioId(portfolioId), ownerId(ownerId), description(description) {}

int Portfolio::getPortfolioId() const {
    return portfolioId;
}

int Portfolio::getOwnerId() const {
    return ownerId;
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
