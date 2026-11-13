#pragma once
#include <string>
#include <vector>

struct Category {
    std::string name;
    long long planned = 0;
};

struct Transaction {
    std::size_t category;
    long long cents;
};

class Budget {
public:
    bool setIncome(long long cents);
    bool allocate(const std::string& name, long long cents);
    bool record(const std::string& name, long long cents);
    long long unassigned() const;
    void print() const;

private:
    std::size_t find(const std::string& name) const;
    long long income = 0;
    std::vector<Category> categories;
    std::vector<Transaction> transactions;
};
