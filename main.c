/*
 * Project: Personal Expense Tracker (C Mini Project)
 * Description: Console-based expense manager with file persistence and category analytics.
 * Author: Mukunth Kiruthik R S
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 500
#define DATA_FILE "expenses.txt"

struct Expense {
    int id;
    char date[16];       // YYYY-MM-DD
    char category[20];   // Food, Travel, Study, Bills, Other
    char description[50];
    double amount;
};

struct Expense expenses[MAX_EXPENSES];
int expense_count = 0;
int next_id = 1;

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void read_line(char *buf, int size) {
    if (fgets(buf, size, stdin) != NULL) {
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n') {
            buf[len - 1] = '\0';
        }
    }
}

void load_expenses(void) {
    FILE *fp = fopen(DATA_FILE, "r");
    if (!fp) return;

    expense_count = 0;
    next_id = 1;
    while (expense_count < MAX_EXPENSES &&
           fscanf(fp, "%d|%15[^|]|%19[^|]|%49[^|]|%lf\n",
                  &expenses[expense_count].id,
                  expenses[expense_count].date,
                  expenses[expense_count].category,
                  expenses[expense_count].description,
                  &expenses[expense_count].amount) == 5) {
        if (expenses[expense_count].id >= next_id) {
            next_id = expenses[expense_count].id + 1;
        }
        expense_count++;
    }
    fclose(fp);
}

void save_expenses(void) {
    FILE *fp = fopen(DATA_FILE, "w");
    if (!fp) {
        printf("Error: Could not save data to %s\n", DATA_FILE);
        return;
    }
    for (int i = 0; i < expense_count; i++) {
        fprintf(fp, "%d|%s|%s|%s|%.2f\n",
                expenses[i].id,
                expenses[i].date,
                expenses[i].category,
                expenses[i].description,
                expenses[i].amount);
    }
    fclose(fp);
}

void add_expense(void) {
    if (expense_count >= MAX_EXPENSES) {
        printf("Storage limit reached (%d records).\n", MAX_EXPENSES);
        return;
    }

    struct Expense e;
    e.id = next_id++;

    printf("\n--- Add New Expense ---\n");
    printf("Date (YYYY-MM-DD): ");
    read_line(e.date, sizeof(e.date));

    printf("Category (Food / Travel / Study / Bills / Other): ");
    read_line(e.category, sizeof(e.category));

    printf("Description: ");
    read_line(e.description, sizeof(e.description));

    printf("Amount (Rs.): ");
    if (scanf("%lf", &e.amount) != 1 || e.amount <= 0) {
        clear_input_buffer();
        printf("Invalid amount. Cancelled.\n");
        return;
    }
    clear_input_buffer();

    expenses[expense_count++] = e;
    save_expenses();
    printf("Saved! Expense ID #%d added.\n", e.id);
}

void view_expenses(void) {
    if (expense_count == 0) {
        printf("\nNo expenses recorded yet.\n");
        return;
    }

    double total = 0.0;
    printf("\n%-4s %-12s %-12s %-25s %10s\n", "ID", "Date", "Category", "Description", "Amount");
    printf("--------------------------------------------------------------------\n");
    for (int i = 0; i < expense_count; i++) {
        printf("%-4d %-12s %-12s %-25s %10.2f\n",
               expenses[i].id,
               expenses[i].date,
               expenses[i].category,
               expenses[i].description,
               expenses[i].amount);
        total += expenses[i].amount;
    }
    printf("--------------------------------------------------------------------\n");
    printf("Total Spent: Rs. %.2f (%d transactions)\n", total, expense_count);
}

void category_summary(void) {
    if (expense_count == 0) {
        printf("\nNo expenses recorded yet.\n");
        return;
    }

    const char *categories[] = {"Food", "Travel", "Study", "Bills", "Other"};
    int num_cats = 5;
    double totals[5] = {0.0};
    double grand_total = 0.0;

    for (int i = 0; i < expense_count; i++) {
        grand_total += expenses[i].amount;
        int matched = 0;
        for (int c = 0; c < num_cats - 1; c++) {
            if (strcmp(expenses[i].category, categories[c]) == 0) {
                totals[c] += expenses[i].amount;
                matched = 1;
                break;
            }
        }
        if (!matched) {
            totals[num_cats - 1] += expenses[i].amount;
        }
    }

    printf("\n=== Category Spending Summary ===\n");
    for (int c = 0; c < num_cats; c++) {
        double pct = (grand_total > 0) ? (totals[c] / grand_total) * 100.0 : 0.0;
        printf("%-10s : Rs. %8.2f (%5.1f%%)\n", categories[c], totals[c], pct);
    }
    printf("----------------------------------\n");
    printf("Grand Total: Rs. %.2f\n", grand_total);
}

void search_by_category(void) {
    char query[20];
    printf("\nEnter category to filter: ");
    read_line(query, sizeof(query));

    int found = 0;
    double subtotal = 0.0;
    printf("\n%-4s %-12s %-12s %-25s %10s\n", "ID", "Date", "Category", "Description", "Amount");
    printf("--------------------------------------------------------------------\n");
    for (int i = 0; i < expense_count; i++) {
        if (strcmp(expenses[i].category, query) == 0) {
            printf("%-4d %-12s %-12s %-25s %10.2f\n",
                   expenses[i].id,
                   expenses[i].date,
                   expenses[i].category,
                   expenses[i].description,
                   expenses[i].amount);
            subtotal += expenses[i].amount;
            found++;
        }
    }
    if (!found) {
        printf("No transactions found in category '%s'.\n", query);
    } else {
        printf("--------------------------------------------------------------------\n");
        printf("Subtotal for %s: Rs. %.2f (%d items)\n", query, subtotal, found);
    }
}

void delete_expense(void) {
    int id;
    printf("\nEnter Expense ID to delete: ");
    if (scanf("%d", &id) != 1) {
        clear_input_buffer();
        printf("Invalid ID.\n");
        return;
    }
    clear_input_buffer();

    int idx = -1;
    for (int i = 0; i < expense_count; i++) {
        if (expenses[i].id == id) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        printf("Expense ID #%d not found.\n", id);
        return;
    }

    for (int i = idx; i < expense_count - 1; i++) {
        expenses[i] = expenses[i + 1];
    }
    expense_count--;
    save_expenses();
    printf("Expense ID #%d deleted.\n", id);
}

int main(void) {
    load_expenses();
    int choice;

    printf("======================================\n");
    printf("   Personal Expense Tracker (C)       \n");
    printf("======================================\n");

    do {
        printf("\n1. Add Expense\n");
        printf("2. View All Expenses\n");
        printf("3. Category Summary\n");
        printf("4. Search by Category\n");
        printf("5. Delete Expense\n");
        printf("6. Exit\n");
        printf("Select option: ");

        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Invalid input.\n");
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1: add_expense(); break;
            case 2: view_expenses(); break;
            case 3: category_summary(); break;
            case 4: search_by_category(); break;
            case 5: delete_expense(); break;
            case 6: printf("Goodbye!\n"); break;
            default: printf("Invalid option.\n");
        }
    } while (choice != 6);

    return 0;
}
