#pragma once
#include <string>
#include <vector>

struct Expense {
    int id;
    std::string date;
    std::string category;
    std::string description;
    double amount;

    Expense();
    Expense(int id_, const std::string& date_, const std::string& cat_,
            const std::string& desc_, double amt_);

    // Convert this Expense to a single CSV-formatted line
    std::string toCSV() const;

    // Create an Expense object from a list of CSV fields
    static Expense fromCSV(const std::vector<std::string>& fields);
};
