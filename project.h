#ifndef PROJECT_H
#define PROJECT_H

#define MAX_EXPENSES 500
#define NAME_LEN 40
#define CATEGORY_LEN 24
#define REF_LEN 32

typedef union {
    char upiRef[REF_LEN];
    char cardLast4[5];
} PaymentDetails;

typedef struct {
    int id;
    char date[11];          /* DD-MM-YYYY */
    char category[CATEGORY_LEN];
    char description[NAME_LEN];
    double amount;
    int paymentType;        /* 1=Cash, 2=UPI, 3=Card */
    PaymentDetails payment;
} Expense;

typedef struct {
    double monthlyLimit;
} Budget;

typedef struct {
    char name[CATEGORY_LEN];
    double total;
} Category;

extern Expense expenses[MAX_EXPENSES];
extern int expenseCount;
extern double monthlyBudget;

void loadExpenses(void);
void addExpense(void);
void listExpenses(void);
void searchExpense(void);
void setBudget(void);
void checkBudget(void);
double calculateTotal(void);
void generateReport(void);
void showCategorySummary(void);
void saveBudget(void);
void loadBudget(void);

#endif
