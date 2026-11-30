#pragma once
#include <cstddef>

// category index stays valid since categories are not removed
struct Transaction {
    std::size_t category;
    long long cents;
};
