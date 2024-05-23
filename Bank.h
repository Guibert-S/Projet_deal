//
// Created by Sam on 20/05/2024.
//

#ifndef UNTITLED1_BANK_H
#define UNTITLED1_BANK_H

#include <string>

class Bank {
public:
    Bank(int id, const std::string& name);
    int getId() const;
    std::string getName() const;
    void setId(int id);
    void setName(const std::string &name);

private:
    int id;
    std::string name;
};


#endif //UNTITLED1_BANK_H
