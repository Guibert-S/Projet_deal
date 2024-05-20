
#ifndef UNTITLED1_BORROWER_H
#define UNTITLED1_BORROWER_H


#include <string>

class Borrower {
public:
    Borrower(int id, const std::string& name);
    int getId() const;
    std::string getName() const;

private:
    int id;
    std::string name;
};

#endif //UNTITLED1_BORROWER_H
