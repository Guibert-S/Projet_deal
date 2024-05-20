//
// Created by Sam on 20/05/2024.
//

#ifndef UNTITLED1_PORTFOLIO_H
#define UNTITLED1_PORTFOLIO_H

#ifndef PORTFOLIO_H
#define PORTFOLIO_H

#include <string>
#include <vector>
#include "Part.h"

class Portfolio {
public:
    Portfolio(int portfolioId, int ownerId, const std::string& description);
    int getPortfolioId() const;
    int getOwnerId() const;
    std::string getDescription() const;
    void addPart(Part* part);
    std::vector<Part*> getParts() const;

private:
    int portfolioId;
    int ownerId;
    std::string description;
    std::vector<Part*> parts;
};

#endif



#endif //UNTITLED1_PORTFOLIO_H
