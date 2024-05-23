
#ifndef UNTITLED1_BORROWER_H
#define UNTITLED1_BORROWER_H


#include <string>

class Borrower {
public:
    void setId(int id);

    void setName(const std::string &name);

    Borrower(int id, const std::string& name);
    int getId() const;
    std::string getName() const;

private:
    int id;
    std::string name;
};

#endif //UNTITLED1_BORROWER_H
