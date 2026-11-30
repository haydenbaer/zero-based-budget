#pragma once
#include <string>

// planned amount for one budget category
struct Category {
    std::string name;
    long long planned = 0;
};
