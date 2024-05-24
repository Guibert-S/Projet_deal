#ifndef UNTITLED1_PORTFOLIO_H
#define UNTITLED1_PORTFOLIO_H

#include <string>
#include <vector>
#include "Part.h"

class Portfolio {
public:
    Portfolio(int portfolioId, Bank* owner, const std::string& description, std::vector<Part*> parts);
    int getPortfolioId() const;
    Bank* getOwner() const;
    std::string getDescription() const;
    void addPart(Part* part);
    std::vector<Part*> getParts() const;
    double getPortfolioValue();

private:
    int portfolioId;
    Bank* owner;
    std::string description;
    std::vector<Part*> parts;


};

#endif // UNTITLED1_PORTFOLIO_H
