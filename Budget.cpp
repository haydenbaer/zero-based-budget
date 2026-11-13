#include "Budget.h"

#include <iomanip>
#include <iostream>
#include <sstream>

namespace {
std::string money(long long cents) {
    std::ostringstream output;
    if (cents < 0) {
        output << '-';
        cents = -cents;
    }
    output << '$' << cents / 100 << '.' << std::setfill('0')
           << std::setw(2) << cents % 100;
    return output.str();
}
}

std::size_t Budget::find(const std::string& name) const {
    for (std::size_t i = 0; i < categories.size(); ++i) {
        if (categories[i].name == name) {
            return i;
        }
    }
    return categories.size();
}

long long Budget::unassigned() const {
    long long remaining = income;
    for (const auto& category : categories) {
        remaining -= category.planned;
    }
    return remaining;
}

bool Budget::setIncome(long long cents) {
    if (cents < income - unassigned()) {
        return false;
    }
    income = cents;
    return true;
}

bool Budget::allocate(const std::string& name, long long cents) {
    const auto index = find(name);
    const auto previous = index == categories.size() ? 0 : categories[index].planned;
    if (name.find_first_not_of(" \t") == std::string::npos ||
        cents < 0 || cents - previous > unassigned()) {
        return false;
    }
    if (index == categories.size()) {
        categories.push_back({name, cents});
    } else {
        categories[index].planned = cents;
    }
    return true;
}

bool Budget::record(const std::string& name, long long cents) {
    const auto index = find(name);
    if (index == categories.size() || cents <= 0) {
        return false;
    }
    long long remaining = 100000000000LL;
    for (const auto& transaction : transactions) {
        if (transaction.category == index) {
            remaining -= transaction.cents;
        }
    }
    if (cents > remaining) {
        return false;
    }
    transactions.push_back({index, cents});
    return true;
}

void Budget::print() const {
    std::cout << "Income: " << money(income)
              << "\nUnassigned: " << money(unassigned()) << '\n';
    for (std::size_t i = 0; i < categories.size(); ++i) {
        long long spent = 0;
        for (const auto& transaction : transactions) {
            if (transaction.category == i) {
                spent += transaction.cents;
            }
        }
        const auto& category = categories[i];
        std::cout << category.name << " | Planned: " << money(category.planned)
                  << " | Activity: " << money(spent)
                  << " | Remaining: " << money(category.planned - spent) << '\n';
    }
}
