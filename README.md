# Zero-Based Budget

A C++17 console app for planning allocations and tracking activity against a single monthly budget. Entries are kept in memory during the session.

Build with `clang++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp Budget.cpp -o budget` and run `./budget`. All amounts are entered as whole cents. Set income, create named allocations, and record activity against an existing category. The summary shows unassigned income and each category's actual remaining amount. A negative category balance shows where actual activity exceeded the plan.
