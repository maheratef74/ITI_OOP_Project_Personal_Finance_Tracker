#ifndef EXPENSEREPOSITORY_H
#define EXPENSEREPOSITORY_H

#include "../Interfaces/IExpenseRepository.h"
#include "../Database/DatabaseConnection.h"
#include "../Entities/Expense.h"
#include <sqlite3.h>
#include <vector>
#include <sstream>
#include <set>

using namespace std;


class ExpenseRepository : public IExpenseRepository {
private:
    DatabaseConnection* dbConnection;

public:
    ExpenseRepository() {
        dbConnection = DatabaseConnection::getInstance();
    }

    void add(const Expense& expense) override {
        stringstream sql;
        sql << "insert into Expense (amount, category, date, description) values ("
            << expense.getAmount() << ", '"
            << expense.getCategory() << "', '"
            << expense.getDate() << "', '"
            << expense.getDescription() << "');";

        if (dbConnection->executeNonQuery(sql.str())) cout << "expense added successfully" << '\n';
        else cerr << "Failed to add expense." << '\n';   
    }

    Expense getById(int id) override {
        stringstream sql;
        sql << "select * from Expense where id = " << id << ";";

        sqlite3_stmt* stmt;
        Expense expense;

        if (sqlite3_prepare_v2(dbConnection->getDatabase(), sql.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            if (sqlite3_step(stmt) == SQLITE_ROW) {
                expense.setId(sqlite3_column_int(stmt, 0));
                expense.setAmount(sqlite3_column_double(stmt, 1));
                expense.setCategory(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)));
                expense.setDate(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
                
                const unsigned char* desc = sqlite3_column_text(stmt, 4);
                if (desc != nullptr) {
                    expense.setDescription(reinterpret_cast<const char*>(desc));
                }
            } else {
                cerr << "Expense with ID " << id << " not found." << '\n';
            }
            sqlite3_finalize(stmt);
        }

        return expense;
    }

    vector<Expense> getAll() override {
        vector<Expense> expenses;
        string sql = "select * from Expense order by date desc;";

        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(dbConnection->getDatabase(), sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            while (sqlite3_step(stmt) == SQLITE_ROW) {
                Expense expense;
                expense.setId(sqlite3_column_int(stmt, 0));
                expense.setAmount(sqlite3_column_double(stmt, 1));
                expense.setCategory(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)));
                expense.setDate(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
                
                const unsigned char* desc = sqlite3_column_text(stmt, 4);
                if (desc != nullptr) {
                    expense.setDescription(reinterpret_cast<const char*>(desc));
                }
                
                expenses.push_back(expense);
            }
            sqlite3_finalize(stmt);
        }

        return expenses;
    }

    void update(const Expense& expense) override {
        stringstream sql;
        sql << "update Expense set "
            << "amount = " << expense.getAmount() << ", "
            << "category = '" << expense.getCategory() << "', "
            << "date = '" << expense.getDate() << "', "
            << "description = '" << expense.getDescription() << "' "
            << "where id = " << expense.getId() << ";";

        if (dbConnection->executeNonQuery(sql.str())) cout << "expense updated successfully" << '\n';
        else cerr << "Failed to update expense." << '\n';
    }

    void deleteById(int id) override {
        stringstream sql;
        sql << "delete from Expense where id = " << id << ";";

        if (dbConnection->executeNonQuery(sql.str())) cout << "expense deleted successfully" << '\n';
        else cerr << "Failed to delete expense." << '\n';
    }

    int count() override {
        string sql = "select count(*) from Expense;";
        sqlite3_stmt* stmt;
        int total = 0;

        if (sqlite3_prepare_v2(dbConnection->getDatabase(), sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            if (sqlite3_step(stmt) == SQLITE_ROW) {
                total = sqlite3_column_int(stmt, 0);
            }
            sqlite3_finalize(stmt);
        }

        return total;
    }

    vector<Expense> getByCategory(const string& category) override {
        vector<Expense> expenses;
        stringstream sql;
        sql << "select * from Expense where category = '" << category << "' order by date desc;";

        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(dbConnection->getDatabase(), sql.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            while (sqlite3_step(stmt) == SQLITE_ROW) {
                Expense expense;
                expense.setId(sqlite3_column_int(stmt, 0));
                expense.setAmount(sqlite3_column_double(stmt, 1));
                expense.setCategory(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)));
                expense.setDate(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
                
                const unsigned char* desc = sqlite3_column_text(stmt, 4);
                if (desc != nullptr) {
                    expense.setDescription(reinterpret_cast<const char*>(desc));
                }
                
                expenses.push_back(expense);
            }
            sqlite3_finalize(stmt);
        }

        return expenses;
    }

    vector<Expense> getByDateRange(const string& startDate, const string& endDate) override {
        vector<Expense> expenses;
        stringstream sql;
        sql << "select * from Expense where date between '" << startDate 
            << "' and '" << endDate << "' order by date desc;";

        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(dbConnection->getDatabase(), sql.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            while (sqlite3_step(stmt) == SQLITE_ROW) {
                Expense expense;
                expense.setId(sqlite3_column_int(stmt, 0));
                expense.setAmount(sqlite3_column_double(stmt, 1));
                expense.setCategory(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)));
                expense.setDate(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
                
                const unsigned char* desc = sqlite3_column_text(stmt, 4);
                if (desc != nullptr) {
                    expense.setDescription(reinterpret_cast<const char*>(desc));
                }
                
                expenses.push_back(expense);
            }
            sqlite3_finalize(stmt);
        }

        return expenses;
    }

    double getTotalExpense() override {
        string sql = "select sum(amount) from Expense;";
        sqlite3_stmt* stmt;
        double total = 0.0;

        if (sqlite3_prepare_v2(dbConnection->getDatabase(), sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            if (sqlite3_step(stmt) == SQLITE_ROW) {
                total = sqlite3_column_double(stmt, 0);
            }
            sqlite3_finalize(stmt);
        }

        return total;
    }

    double getTotalExpenseByCategory(const string& category) override {
        stringstream sql;
        sql << "select sum(amount) from Expense where category = '" << category << "';";
        
        sqlite3_stmt* stmt;
        double total = 0.0;

        if (sqlite3_prepare_v2(dbConnection->getDatabase(), sql.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            if (sqlite3_step(stmt) == SQLITE_ROW) {
                total = sqlite3_column_double(stmt, 0);
            }
            sqlite3_finalize(stmt);
        }

        return total;
    }

    double getTotalExpenseByDateRange(const string& startDate, const string& endDate) override {
        stringstream sql;
        sql << "select sum(amount) from Expense where date between '" 
            << startDate << "' and '" << endDate << "';";
        
        sqlite3_stmt* stmt;
        double total = 0.0;

        if (sqlite3_prepare_v2(dbConnection->getDatabase(), sql.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            if (sqlite3_step(stmt) == SQLITE_ROW) {
                total = sqlite3_column_double(stmt, 0);
            }
            sqlite3_finalize(stmt);
        }

        return total;
    }

    vector<string> getAllCategories() override {
        vector<string> categories;
        string sql = "select distinct category from Expense order by category;";

        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(dbConnection->getDatabase(), sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            while (sqlite3_step(stmt) == SQLITE_ROW) {
                categories.push_back(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0)));
            }
            sqlite3_finalize(stmt);
        }

        return categories;
    }
};

#endif