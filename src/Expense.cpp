#include "Expense.h"
#include <sstream>
#include <iomanip>

// Default constructor
Expense::Expense() : id(0), amount(0.0) {}

// Parameterized constructor
Expense::Expense(int id_, const std::string& date_, const std::string& cat_,
                 const std::string& desc_, double amt_)
    : id(id_), date(date_), category(cat_), description(desc_), amount(amt_) {}

// Convert Expense to CSV string
std::string Expense::toCSV() const {
    std::ostringstream ss;
    ss << id << ","
       << date << ","
       << category << ","
       << description << ","
       << std::fixed << std::setprecision(2) << amount;
    return ss.str();
}

// Create Expense from CSV fields
Expense Expense::fromCSV(const std::vector<std::string>& fields) {
    if (fields.size() < 5)
        return Expense();

    try {
        int id = std::stoi(fields[0]);
        double amt = std::stod(fields[4]);
        return Expense(id, fields[1], fields[2], fields[3], amt);
    } catch (...) {
        return Expense();
    }
}
