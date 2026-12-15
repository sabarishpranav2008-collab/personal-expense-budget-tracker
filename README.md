# Personal Expense and Budget Tracking System

A beginner-friendly menu-driven C mini project for recording daily expenses, setting a monthly budget, checking budget usage and generating reports.

## Features
- Add, view and search expenses
- Set and save a monthly budget
- Budget warning when 80% is used or the limit is exceeded
- Category-wise spending summary
- Expense report and highest-spending category
- Saves data in `expenses.txt` and `budget.txt`

## C concepts demonstrated
Arrays, functions, pointers, structures, union, file handling, and `auto`, `register`, `static`, `extern` storage classes.

## Files
- `main.c` - main menu and program integration
- `expense.c` - add, view, search and load expenses
- `budget.c` - budget settings and checking
- `report.c` - total, category summary and report
- `project.h` - shared structures, declarations and constants

## Compile and run (GCC)
```bash
gcc main.c expense.c budget.c report.c -o expense_tracker
./expense_tracker
```
On Windows:
```bash
gcc main.c expense.c budget.c report.c -o expense_tracker.exe
expense_tracker.exe
```

## Data files
The program creates `expenses.txt` and `budget.txt` in the same folder when data is saved. Keep these files to retain records.

## Four-member work division
1. Member 1: Main menu and integration (`main.c`)
2. Member 2: Expense management (`expense.c`)
3. Member 3: Budget management (`budget.c`)
4. Member 4: Reports and analysis (`report.c`)

Each member should understand, test and upload their own module from their own GitHub account.

## Notes
- Enter dates in `DD-MM-YYYY` format.
- For this beginner version, category and description inputs should be one word (no spaces).
- This is an academic demonstration program, not a banking or accounting application.
