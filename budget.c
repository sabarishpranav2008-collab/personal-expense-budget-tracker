#include <stdio.h>
#include "project.h"

double monthlyBudget = 0.0; /* defined here; shared through extern */

void loadBudget(void)
{
    FILE *fp = fopen("budget.txt", "r");
    if (fp != NULL) {
        fscanf(fp, "%lf", &monthlyBudget);
        fclose(fp);
    }
}

void saveBudget(void)
{
    FILE *fp = fopen("budget.txt", "w");
    if (fp == NULL) {
        printf("Unable to save budget.\n");
        return;
    }
    fprintf(fp, "%.2f\n", monthlyBudget);
    fclose(fp);
}

void setBudget(void)
{
    auto double amount; /* auto local variable */
    printf("Enter your monthly budget (Rs.): ");
    if (scanf("%lf", &amount) != 1 || amount <= 0) {
        printf("Please enter a valid positive amount.\n");
        return;
    }
    monthlyBudget = amount;
    saveBudget();
    printf("Monthly budget saved: Rs. %.2f\n", monthlyBudget);
}

void checkBudget(void)
{
    double total = calculateTotal();
    double remaining;

    if (monthlyBudget <= 0) {
        printf("Please set your monthly budget first.\n");
        return;
    }

    remaining = monthlyBudget - total;
    printf("\nMonthly budget : Rs. %.2f\n", monthlyBudget);
    printf("Total expenses : Rs. %.2f\n", total);

    if (remaining >= 0)
        printf("Remaining      : Rs. %.2f\n", remaining);
    else
        printf("Budget exceeded: Rs. %.2f\n", -remaining);

    if (total >= monthlyBudget * 0.80 && total <= monthlyBudget)
        printf("Warning: You have used 80%% or more of your budget.\n");
    else if (total > monthlyBudget)
        printf("ALERT: Your monthly budget has been exceeded!\n");
}
