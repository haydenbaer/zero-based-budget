#pragma once
#include "Category.h"
#include "Transaction.h"
#include <string>
#include <vector>

class Budget {
public:
    bool setIncome(long long cents);
    bool allocate(const std::string& name, long long cents);
    bool record(const std::string& name, long long cents);
    long long unassigned() const;
    long long totalActivity() const;
    long long categoryActivity(std::size_t index) const;
    void print() const;

private:
    std::size_t find(const std::string& name) const;
    long long income = 0;
    std::vector<Category> categories;
    std::vector<Transaction> transactions;
};
