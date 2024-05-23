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
    Portfolio(int portfolioId, Bank owner, const std::string description, std::vector<Part> parts);
    int getPortfolioId() const;
    Bank getOwner() const;
    std::string getDescription() const;
    void addPart(Part part);
    std::vector<Part> getParts() const;

private:
    int portfolioId;
    Bank owner;
    std::string description;
    std::vector<Part> parts;
};

#endif



#endif //UNTITLED1_PORTFOLIO_H
