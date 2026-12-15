#include <stdio.h>
#include <string.h>
#include "project.h"

double calculateTotal(void)
{
    double total = 0.0;
    int i;
    for (i = 0; i < expenseCount; i++)
        total += expenses[i].amount;
    return total;
}

void showCategorySummary(void)
{
    Category categories[20];
    int categoryCount = 0;
    int i, j, found;
    double total = calculateTotal();

    if (expenseCount == 0) {
        printf("No expense data available.\n");
        return;
    }

    for (i = 0; i < expenseCount; i++) {
        found = 0;
        for (j = 0; j < categoryCount; j++) {
            if (strcmp(categories[j].name, expenses[i].category) == 0) {
                categories[j].total += expenses[i].amount;
                found = 1;
                break;
            }
        }
        if (!found && categoryCount < 20) {
            strcpy(categories[categoryCount].name, expenses[i].category);
            categories[categoryCount].total = expenses[i].amount;
            categoryCount++;
        }
    }

    printf("\nCATEGORY-WISE EXPENSE SUMMARY\n");
    printf("-----------------------------\n");
    for (i = 0; i < categoryCount; i++) {
        printf("%-15s Rs. %8.2f  (%5.1f%%)\n",
               categories[i].name, categories[i].total,
               total > 0 ? categories[i].total * 100.0 / total : 0.0);
    }
}

void generateReport(void)
{
    double total = calculateTotal();
    double savings = monthlyBudget - total;
    int i, top = -1;
    double highest = -1.0;
    Category categories[20];
    int count = 0, j, found;

    if (expenseCount == 0) {
        printf("No expenses available. Add expenses first.\n");
        return;
    }

    for (i = 0; i < expenseCount; i++) {
        found = 0;
        for (j = 0; j < count; j++) {
            if (strcmp(categories[j].name, expenses[i].category) == 0) {
                categories[j].total += expenses[i].amount;
                found = 1;
                break;
            }
        }
        if (!found && count < 20) {
            strcpy(categories[count].name, expenses[i].category);
            categories[count].total = expenses[i].amount;
            count++;
        }
    }

    for (i = 0; i < count; i++) {
        if (categories[i].total > highest) {
            highest = categories[i].total;
            top = i;
        }
    }

    printf("\n========== EXPENSE REPORT ==========\n");
    printf("Number of expenses : %d\n", expenseCount);
    printf("Total spending     : Rs. %.2f\n", total);
    if (monthlyBudget > 0) {
        printf("Monthly budget     : Rs. %.2f\n", monthlyBudget);
        if (savings >= 0)
            printf("Budget remaining   : Rs. %.2f\n", savings);
        else
            printf("Amount over budget : Rs. %.2f\n", -savings);
    } else {
        printf("Monthly budget     : Not set\n");
    }
    if (top >= 0)
        printf("Highest category   : %s (Rs. %.2f)\n",
               categories[top].name, categories[top].total);
    printf("====================================\n");
}
