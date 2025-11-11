#include "ExpenseManager.h"
#include <iostream>
#include <iomanip>

using namespace std;

void printExpenses(const vector<Expense>& list) {
    if (list.empty()) {
        cout << "No expenses found.\n";
        return;
    }
    cout << left << setw(6) << "ID" << setw(12) << "Date"
         << setw(15) << "Category" << setw(30) << "Description"
         << setw(10) << "Amount\n";
    cout << string(80, '-') << "\n";
    for (const auto &e : list) {
        cout << left << setw(6) << e.id
             << setw(12) << e.date
             << setw(15) << e.category
             << setw(30) << e.description
             << setw(10) << fixed << setprecision(2) << e.amount << "\n";
    }
}

void showMenu() {
    cout << "\n===== EXPENSE MANAGEMENT =====\n";
    cout << "1. Add expense\n";
    cout << "2. List all expenses\n";
    cout << "3. Delete expense by ID\n";
    cout << "4. Total expenses\n";
    cout << "5. Total by category\n";
    cout << "6. Filter by category\n";
    cout << "7. Filter by date\n";
    cout << "8. Exit\n";
    cout << "Enter choice: ";
}

int main() {
    ExpenseManager manager("data/expenses.csv");
    int choice;

    while (true) {
        showMenu();
        cin >> choice;

        if (choice == 1) {
            cin.ignore();
            string date, cat, desc;
            double amt;

            cout << "Enter date (YYYY-MM-DD): ";
            getline(cin, date);
            cout << "Enter category: ";
            getline(cin, cat);
            cout << "Enter description: ";
            getline(cin, desc);
            cout << "Enter amount: ";
            cin >> amt;

            manager.addExpense(date, cat, desc, amt);
            cout << "✅ Expense added.\n";
        }

        else if (choice == 2) {
            printExpenses(manager.listExpenses());
        }

        else if (choice == 3) {
            int id;
            cout << "Enter ID to delete: ";
            cin >> id;
            if (manager.deleteExpenseById(id)) cout << "✅ Deleted.\n";
            else cout << "❌ ID not found.\n";
        }

        else if (choice == 4) {
            cout << "💰 Total: " << fixed << setprecision(2)
                 << manager.totalAmount() << "\n";
        }

        else if (choice == 5) {
            cin.ignore();
            string cat;
            cout << "Enter category: ";
            getline(cin, cat);
            cout << "Total for " << cat << ": "
                 << fixed << setprecision(2)
                 << manager.totalAmountByCategory(cat) << "\n";
        }

        else if (choice == 6) {
            cin.ignore();
            string cat;
            cout << "Enter category: ";
            getline(cin, cat);
            printExpenses(manager.filterByCategory(cat));
        }

        else if (choice == 7) {
            cin.ignore();
            string date;
            cout << "Enter date (YYYY-MM-DD): ";
            getline(cin, date);
            printExpenses(manager.filterByDate(date));
        }

        else if (choice == 8) {
            cout << "👋 Exiting. Data saved to file.\n";
            break;
        }

        else {
            cout << "Invalid choice! Try again.\n";
        }
    }

    return 0;
}
