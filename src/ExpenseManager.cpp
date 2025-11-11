#include "ExpenseManager.h"
#include "Utils.h"
#include <fstream>
#include <iostream>

ExpenseManager::ExpenseManager(const std::string &dataFile) : filename(dataFile) {
    load();
}

ExpenseManager::~ExpenseManager() {
    save();
}

void ExpenseManager::addExpense(const std::string &date, const std::string &category,
                                const std::string &description, double amount) {
    int id = utils::nextId();
    Expense e(id, date, category, description, amount);
    expenses.push_back(e);
    save();
}

std::vector<Expense> ExpenseManager::listExpenses() const {
    return expenses;
}

bool ExpenseManager::deleteExpenseById(int id) {
    for (auto it = expenses.begin(); it != expenses.end(); ++it) {
        if (it->id == id) {
            expenses.erase(it);
            save();
            return true;
        }
    }
    return false;
}

bool ExpenseManager::updateExpenseById(int id, const Expense &updated) {
    for (auto &e : expenses) {
        if (e.id == id) {
            e = updated;
            save();
            return true;
        }
    }
    return false;
}

double ExpenseManager::totalAmount() const {
    double sum = 0;
    for (const auto &e : expenses)
        sum += e.amount;
    return sum;
}

double ExpenseManager::totalAmountByCategory(const std::string &cat) const {
    double sum = 0;
    for (const auto &e : expenses)
        if (e.category == cat) sum += e.amount;
    return sum;
}

std::vector<Expense> ExpenseManager::filterByCategory(const std::string &cat) const {
    std::vector<Expense> result;
    for (const auto &e : expenses)
        if (e.category == cat) result.push_back(e);
    return result;
}

std::vector<Expense> ExpenseManager::filterByDate(const std::string &date) const {
    std::vector<Expense> result;
    for (const auto &e : expenses)
        if (e.date == date) result.push_back(e);
    return result;
}

void ExpenseManager::save() const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: could not open " << filename << " for writing.\n";
        return;
    }

    file << "id,date,category,description,amount\n";
    for (const auto &e : expenses)
        file << e.toCSV() << "\n";

    file.close();
}

void ExpenseManager::load() {
    expenses.clear();
    std::ifstream file(filename);
    if (!file.is_open()) return;

    std::string line;
    bool firstLine = true;
    int maxId = 0;

    while (std::getline(file, line)) {
        if (firstLine) { firstLine = false; continue; }  // skip header
        if (line.empty()) continue;

        auto fields = utils::splitCSV(line);
        Expense e = Expense::fromCSV(fields);
        if (e.id != 0) {
            expenses.push_back(e);
            if (e.id > maxId) maxId = e.id;
        }
    }

    file.close();
    utils::setNextIdStart(maxId);
}
