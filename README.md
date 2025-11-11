---

# 💰 Expense Management System (C++)

A console-based **Expense Management Application** built in C++ that helps users record, manage, and analyze their expenses.
The application supports adding, listing, deleting, filtering, and calculating totals of expenses.
All data is persisted locally using a CSV file for simplicity and portability.

---

## 🧭 Table of Contents

- [🧭 Table of Contents](#-table-of-contents)
- [📘 Project Overview](#-project-overview)
- [🎯 Project Approach](#-project-approach)
  - [Objective](#objective)
  - [Design Philosophy](#design-philosophy)
  - [Programming Paradigm](#programming-paradigm)
- [📂 Folder Structure](#-folder-structure)
- [🧱 Key Components](#-key-components)
- [⚙️ Implementation Details](#️-implementation-details)
  - [**Expense Class**](#expense-class)
  - [**ExpenseManager Class**](#expensemanager-class)
  - [**Utils Namespace**](#utils-namespace)
  - [**Main CLI Program**](#main-cli-program)
- [🧰 Libraries Used](#-libraries-used)
- [🔍 Core Functions and Logic](#-core-functions-and-logic)
  - [**File Handling**](#file-handling)
  - [**Adding an Expense**](#adding-an-expense)
  - [**Deleting by ID**](#deleting-by-id)
  - [**Filtering**](#filtering)
- [🚀 How to Run](#-how-to-run)
  - [**Using g++ (Windows or Linux)**](#using-g-windows-or-linux)
  - [**Using Makefile (Linux/macOS)**](#using-makefile-linuxmacos)
- [💡 Use Cases](#-use-cases)
- [🧠 Future Improvements](#-future-improvements)

---

## 📘 Project Overview

The **Expense Manager** application is designed to allow users to:

* Add new expenses with date, category, description, and amount
* View all recorded expenses in a formatted table
* Delete an expense by its ID
* Filter expenses by date or category
* Calculate total expenses and category-wise totals
* Automatically store all records in a CSV file (`data/expenses.csv`)

This is a **file-based** management system with modular architecture — making it extendable to databases (like SQLite) in the future.

---

## 🎯 Project Approach

### Objective

To design a **modular, maintainable, and easy-to-use** C++ application that manages expenses through CRUD operations and simple analytics.

### Design Philosophy

* **Separation of Concerns:** Each class has a single responsibility.
* **Data Persistence:** CSV file storage for simplicity and transparency.
* **Scalability:** Easily extendable to add GUI or database later.
* **Cross-Platform Compatibility:** Works on Linux, macOS, and Windows.

### Programming Paradigm

Object-Oriented Programming (OOP) — used to structure the code into reusable components.

---

## 📂 Folder Structure

```
expense-manager/
├── src/
│   ├── Expense.h               # Expense class declaration
│   ├── Expense.cpp             # Expense class implementation
│   ├── ExpenseManager.h        # ExpenseManager class declaration
│   ├── ExpenseManager.cpp      # ExpenseManager class implementation
│   ├── Utils.h                 # Helper functions (string, CSV parsing)
│   ├── Utils.cpp               # Implementation of utility functions
│   └── main.cpp                # Entry point with CLI menu
│
├── data/
│   └── expenses.csv            # Persistent data file (auto-created)
│
├── Makefile                    # Optional: for building on Linux/macOS
└── README.md                   # Project documentation
```

---

## 🧱 Key Components

| Component          | Description                                                                       |
| ------------------ | --------------------------------------------------------------------------------- |
| **Expense**        | Represents a single expense entry (id, date, category, description, amount).      |
| **ExpenseManager** | Core class that manages all expenses, including CRUD, file I/O, and calculations. |
| **Utils**          | Provides helper functions like CSV parsing, trimming, and ID management.          |
| **main.cpp**       | User interface (CLI) that interacts with the ExpenseManager.                      |

---

## ⚙️ Implementation Details

### **Expense Class**

File: `src/Expense.h` / `src/Expense.cpp`

Represents a single expense with fields:

```cpp
int id;
std::string date;
std::string category;
std::string description;
double amount;
```

**Key Methods:**

* `Expense::toCSV()` — Converts an expense into a CSV string.
* `Expense::fromCSV()` — Parses a CSV row into an Expense object.

**Logic:**
Encapsulates serialization and deserialization, making `ExpenseManager` cleaner.

---

### **ExpenseManager Class**

File: `src/ExpenseManager.h` / `src/ExpenseManager.cpp`

Handles:

* Expense storage (`std::vector<Expense>`)
* CRUD operations
* CSV read/write
* Filters and summaries

**Core Methods:**

```cpp
void addExpense(...);
std::vector<Expense> listExpenses() const;
bool deleteExpenseById(int id);
double totalAmount() const;
std::vector<Expense> filterByCategory(const std::string&) const;
```

**Logic Flow:**

1. On creation → loads existing expenses from CSV.
2. On each operation → updates in-memory vector.
3. On exit or mutation → saves all data back to file.

---

### **Utils Namespace**

File: `src/Utils.h` / `src/Utils.cpp`

Provides lightweight helpers:

* `splitCSV()` — Parses a CSV line into fields.
* `trim()` — Removes whitespace.
* `nextId()` / `setNextIdStart()` — Maintains unique incremental IDs.

---

### **Main CLI Program**

File: `src/main.cpp`

Provides a menu-based interface for user interaction.

**Menu Options:**

```
1. Add expense
2. List all expenses
3. Delete expense by ID
4. Total expenses
5. Total by category
6. Filter by category
7. Filter by date
8. Exit
```

Each option calls a corresponding method in `ExpenseManager`.

---

## 🧰 Libraries Used

| Library       | Purpose                                      |
| ------------- | -------------------------------------------- |
| `<iostream>`  | Input/Output stream for console interactions |
| `<fstream>`   | File I/O for CSV persistence                 |
| `<iomanip>`   | Formatted output (tables, precision)         |
| `<sstream>`   | String stream manipulation for CSV handling  |
| `<vector>`    | Dynamic container for storing expenses       |
| `<string>`    | String handling                              |
| `<algorithm>` | Utility functions like `find`, `erase`, etc. |

No external dependencies — only **standard C++ STL**.

---

## 🔍 Core Functions and Logic

### **File Handling**

```cpp
std::ofstream file(filename);
file << "id,date,category,description,amount\n";
for (const auto &e : expenses)
    file << e.toCSV() << "\n";
```

### **Adding an Expense**

```cpp
void ExpenseManager::addExpense(...) {
    int id = utils::nextId();
    Expense e(id, date, category, description, amount);
    expenses.push_back(e);
    save();
}
```

### **Deleting by ID**

```cpp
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
```

### **Filtering**

```cpp
std::vector<Expense> ExpenseManager::filterByCategory(const std::string &cat) const {
    std::vector<Expense> result;
    for (const auto &e : expenses)
        if (e.category == cat)
            result.push_back(e);
    return result;
}
```

---

## 🚀 How to Run

### **Using g++ (Windows or Linux)**

1. Open terminal or PowerShell in your project root directory:

   ```
   cd "C:\Users\hrida\OneDrive\Desktop\Expence manager"
   ```

2. Compile all source files:

   ```
   g++ src\*.cpp -o ExpenseManager.exe
   ```

3. Run the program:

   ```
   .\ExpenseManager.exe
   ```

4. The app will create (if missing):

   ```
   data\expenses.csv
   ```

---

### **Using Makefile (Linux/macOS)**

Run:

```bash
make
./ExpenseManager
```

---

## 💡 Use Cases

| Use Case                   | Description                                                           |
| -------------------------- | --------------------------------------------------------------------- |
| **Daily Expense Tracking** | Record food, transport, and utilities on a daily basis.               |
| **Budget Analysis**        | Calculate total spending or category-wise totals.                     |
| **Filtering Reports**      | Quickly filter by date or category to review specific periods.        |
| **Data Export**            | All data is stored in CSV, easily readable by Excel or Google Sheets. |

---

## 🧠 Future Improvements

1. **Edit/Update existing expenses**
2. **Add monthly and yearly summaries**
3. **Visualize data (charts, graphs)**
4. **Migrate to SQLite or MySQL for scalability**
5. **Add GUI (Qt or ImGui)**
6. **User authentication and multiple profiles**

---