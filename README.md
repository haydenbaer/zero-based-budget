# Zero-Based Budget

A simple C++17 console app for one month's budget. It keeps the data while the app is open. Saving and loading files will be added in Module 6.

Build with `clang++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp Budget.cpp -o budget` and run `./budget`.

Enter money in whole cents. For example 1250 means $12.50. Use the menu to set income and assign money to categories. Then record spending and view the summary. A negative category balance means spending went over the plan.

## Module 5 midpoint update

- Budget.h and Budget.cpp contain the Budget class. Category.h and Transaction.h contain the two simple data structures.
- The summary shows income and planned money along with total activity and unassigned money. A message confirms when all income has been assigned.
- Budget owns its categories and transactions through vectors. This is composition. There are no base or derived classes in this version.
- Category names are passed by const reference. Read-only loops also use const references instead of copying each object.
- No raw new or delete calls are needed. The vectors and strings release their memory automatically.
- The menu uses a regular loop. readCents uses a reference to return a valid amount to main.

## Checks

Run `clang++ -std=c++17 -Wall -Wextra -Wpedantic -I. tests/budget_checks.cpp Budget.cpp -o budget_checks` and then `./budget_checks`.

The checks cover a balanced plan and category changes. They also check overspending and rejected input. A $2,500 plan with a $30 grocery overrun displayed correctly. The checks passed with AddressSanitizer and UndefinedBehaviorSanitizer enabled.
