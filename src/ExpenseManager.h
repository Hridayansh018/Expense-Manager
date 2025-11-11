#pragma once
#include "Expense.h"
#include <vector>
#include <string>

class ExpenseManager {
public:
    explicit ExpenseManager(const std::string &dataFile = "data/expenses.csv");
    ~ExpenseManager();

    // CRUD
    void addExpense(const std::string &date, const std::string &category,
                    const std::string &description, double amount);
    std::vector<Expense> listExpenses() const;
    bool deleteExpenseById(int id);
    bool updateExpenseById(int id, const Expense &updated);

    // Queries
    double totalAmount() const;
    double totalAmountByCategory(const std::string &cat) const;
    std::vector<Expense> filterByCategory(const std::string &cat) const;
    std::vector<Expense> filterByDate(const std::string &date) const;

    // persistence
    void save() const;
    void load();

private:
    std::vector<Expense> expenses;
    std::string filename;
};
