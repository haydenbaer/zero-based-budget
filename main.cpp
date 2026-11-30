#include "Budget.h"

#include <iostream>
#include <sstream>

bool readCents(long long& cents) {
    std::cout << "Amount in cents (1250 = $12.50): ";
    std::string line;
    if (!std::getline(std::cin, line)) {
        return false;
    }
    std::istringstream input(line);
    char extra;
    if (!(input >> cents) || (input >> extra) || cents < 0 || cents > 100000000000LL) {
        return false;
    }
    return true;
}

int main() {
    Budget budget;
    std::string choice;
    while (true) {
        std::cout << "\n1. Set monthly income\n2. Set category allocation"
                     "\n3. Record category activity\n4. View budget\n0. Exit\nChoice: ";
        if (!std::getline(std::cin, choice) || choice == "0") {
            break;
        }
        if (choice == "4") {
            budget.print();
            continue;
        }
        if (choice != "1" && choice != "2" && choice != "3") {
            std::cout << "Choose an option from the menu.\n";
            continue;
        }
        std::string category;
        if (choice != "1") {
            std::cout << "Category name: ";
            if (!std::getline(std::cin, category)) {
                break;
            }
        }
        long long cents;
        if (!readCents(cents)) {
            std::cout << "Enter a nonnegative whole number of cents within the supported range.\n";
            continue;
        }
        bool accepted;
        if (choice == "1") {
            accepted = budget.setIncome(cents);
        } else if (choice == "2") {
            accepted = budget.allocate(category, cents);
        } else {
            accepted = budget.record(category, cents);
        }
        std::cout << (accepted ? "Saved for this session.\n" : "Amount or category rejected.\n");
    }
}
