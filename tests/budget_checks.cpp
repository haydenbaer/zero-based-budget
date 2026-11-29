#include "Budget.h"
#include <cassert>
#include <iostream>

int main() {
    Budget budget;
    assert(!budget.setIncome(-1));
    assert(!budget.setIncome(100000000001LL));
    assert(budget.setIncome(250000));
    assert(budget.allocate("Housing", 120000));
    assert(budget.allocate("Groceries", 45000));
    assert(budget.allocate("Savings", 85000));
    assert(budget.unassigned() == 0);
    assert(!budget.allocate("Extra", 1));
    assert(!budget.setIncome(249999));
    assert(!budget.allocate(" \t", 100));
    assert(!budget.record("Unknown", 100));
    assert(!budget.record("Groceries", 0));
    assert(budget.record("Groceries", 48000));
    assert(budget.totalActivity() == 48000);
    assert(budget.categoryActivity(1) == 48000);
    // Spending changes actual balances but does not change the monthly plan.
    assert(budget.unassigned() == 0);
    assert(budget.allocate("Savings", 80000));
    assert(budget.unassigned() == 5000);
    assert(budget.allocate("Groceries", 50000));
    assert(budget.unassigned() == 0);
    assert(budget.record("Housing", 100000000000LL - 48000));
    assert(!budget.record("Savings", 1));
    assert(budget.totalActivity() == 100000000000LL);
    std::cout << "Budget checks passed.\n";
}
