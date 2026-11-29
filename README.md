# Zero-Based Budget

A C++17 console app for planning allocations and tracking activity against a single monthly budget. Entries are kept in memory during the session.

Build with `clang++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp Budget.cpp -o budget` and run `./budget`. All amounts are entered as whole cents. Set income, create named allocations, and record activity against an existing category. The summary shows unassigned income and each category's actual remaining amount. A negative category balance shows where actual activity exceeded the plan.

## Module 5 midpoint update

- Budget.h and Budget.cpp contain the Budget class. Category.h and Transaction.h contain the two simple data structures.
- The summary now shows income, planned money, total activity, and unassigned money. A message confirms when all income has been assigned.
- Budget owns its categories and transactions through vectors. This is composition. There are no base or derived classes in this version.
- Category names are passed by const reference. Read-only loops also use const references instead of copying each object.
- No raw new or delete calls are needed. The vectors and strings release their memory automatically.
- File saving and loading are planned for Module 6. This version only keeps one month's budget during the current session.

## Checks

Run `clang++ -std=c++17 -Wall -Wextra -Wpedantic -I. tests/budget_checks.cpp Budget.cpp -o budget_checks` and then `./budget_checks`.

The checks cover balanced allocations, changing an existing category, overspending, rejected input, and the total activity limit. The CLI was also checked using a $2,500 budget and a $30 grocery overrun. An AddressSanitizer and UndefinedBehaviorSanitizer build completed the checks without reporting errors.
