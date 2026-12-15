#include <stdio.h>
#include <string.h>
#include "project.h"

Expense expenses[MAX_EXPENSES];
int expenseCount = 0;

static void removeNewline(char text[])
{
    text[strcspn(text, "\n")] = '\0';
}

void loadExpenses(void)
{
    FILE *fp = fopen("expenses.txt", "r");
    Expense e;
    char ref[REF_LEN];

    if (fp == NULL) return;

    while (expenseCount < MAX_EXPENSES &&
           fscanf(fp, "%d|%10[^|]|%23[^|]|%39[^|]|%lf|%d|%31[^\n]\n",
                  &e.id, e.date, e.category, e.description,
                  &e.amount, &e.paymentType, ref) == 7) {
        if (e.paymentType == 2)
            strcpy(e.payment.upiRef, ref);
        else if (e.paymentType == 3)
            strcpy(e.payment.cardLast4, ref);
        else
            e.payment.upiRef[0] = '\0';
        expenses[expenseCount++] = e;
    }
    fclose(fp);
}

void addExpense(void)
{
    Expense e;
    FILE *fp;
    char ref[REF_LEN] = "";
    static int addCount = 0; /* static retains its value between calls */

    if (expenseCount >= MAX_EXPENSES) {
        printf("Expense storage is full.\n");
        return;
    }

    e.id = expenseCount + 1;
    printf("Enter date (DD-MM-YYYY): ");
    scanf("%10s", e.date);

    printf("Enter category (Food/Travel/Books/Other): ");
    scanf("%23s", e.category);

    printf("Enter short description (no spaces): ");
    scanf("%39s", e.description);

    printf("Enter amount (Rs.): ");
    if (scanf("%lf", &e.amount) != 1 || e.amount <= 0) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }
        printf("Invalid amount. Expense not added.\n");
        return;
    }

    printf("Payment method (1-Cash, 2-UPI, 3-Card): ");
    if (scanf("%d", &e.paymentType) != 1 ||
        e.paymentType < 1 || e.paymentType > 3) {
        printf("Invalid payment method.\n");
        return;
    }

    if (e.paymentType == 2) {
        printf("Enter UPI reference (no spaces): ");
        scanf("%31s", ref);
        strcpy(e.payment.upiRef, ref);
    } else if (e.paymentType == 3) {
        printf("Enter last 4 digits of card: ");
        scanf("%4s", ref);
        strcpy(e.payment.cardLast4, ref);
    } else {
        strcpy(ref, "CASH"); /* non-empty marker makes the record reloadable */
        e.payment.upiRef[0] = '\0';
    }

    fp = fopen("expenses.txt", "a");
    if (fp == NULL) {
        printf("Unable to open expense file.\n");
        return;
    }

    fprintf(fp, "%d|%s|%s|%s|%.2f|%d|%s\n",
            e.id, e.date, e.category, e.description,
            e.amount, e.paymentType, ref);
    fclose(fp);

    expenses[expenseCount++] = e;
    addCount++;
    printf("Expense added successfully. Total added this session: %d\n", addCount);
}

void listExpenses(void)
{
    int i;
    if (expenseCount == 0) {
        printf("No expenses recorded.\n");
        return;
    }

    printf("\nID   DATE        CATEGORY       DESCRIPTION       AMOUNT\n");
    printf("----------------------------------------------------------\n");
    for (register int i = 0; i < expenseCount; i++) {
        printf("%-4d %-11s %-14s %-17s Rs. %.2f\n",
               expenses[i].id, expenses[i].date,
               expenses[i].category, expenses[i].description,
               expenses[i].amount);
    }
}

void searchExpense(void)
{
    int id, i;
    printf("Enter expense ID: ");
    scanf("%d", &id);

    for (i = 0; i < expenseCount; i++) {
        Expense *ptr = &expenses[i]; /* pointer to a structure */
        if (ptr->id == id) {
            printf("\nExpense found\n");
            printf("Date: %s\nCategory: %s\nDescription: %s\n",
                   ptr->date, ptr->category, ptr->description);
            printf("Amount: Rs. %.2f\n", ptr->amount);
            printf("Payment: %s\n",
                   ptr->paymentType == 1 ? "Cash" :
                   ptr->paymentType == 2 ? "UPI" : "Card");
            return;
        }
    }
    printf("Expense ID not found.\n");
}
