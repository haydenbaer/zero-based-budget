#pragma once
#include <cstddef>

// The category index stays valid because categories are never removed.
struct Transaction {
    std::size_t category;
    long long cents;
};
