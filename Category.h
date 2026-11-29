#pragma once
#include <string>

// A planned amount for one part of the monthly budget.
struct Category {
    std::string name;
    long long planned = 0;
};
