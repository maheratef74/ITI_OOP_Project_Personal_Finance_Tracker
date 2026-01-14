#ifndef BUDGETREPOSITORY_H
#define BUDGETREPOSITORY_H

#include "../Entities/Budget.h"
#include "../Interfaces/IBudgetRepository.h"
#include "../Database/DatabaseConnection.h"
#include <sqlite3.h>
#include <vector>
#include <sstream>

using namespace std;

class BudgetRepository : public IBudgetRepository {
private:
    DatabaseConnection* dbConnection;

public:
    BudgetRepository() {
        dbConnection = DatabaseConnection::getInstance();
    }

    void add(const Budget& budget) override {
        stringstream sql;
        sql << "insert into Budget (category, limit_amount, current_spent, period) values ('"
            << budget.getCategory() << "', "
            << budget.getLimitAmount() << ", "
            << budget.getCurrentSpent() << ", '"
            << budget.getPeriod() << "');";

        cout << "budget added successfully" << '\n';   
    }

    Budget getById(int id) override {
        stringstream sql;
        sql << "select * from Budget where id = " << id << ";";

        sqlite3_stmt* stmt;
        Budget budget;

        if (sqlite3_prepare_v2(dbConnection->getDatabase(), sql.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            if (sqlite3_step(stmt) == SQLITE_ROW) {
                budget.setId(sqlite3_column_int(stmt, 0));
                const unsigned char* cat = sqlite3_column_text(stmt, 1);
                if (cat != nullptr) budget.setCategory(string(reinterpret_cast<const char*>(cat)));
                budget.setLimitAmount(sqlite3_column_double(stmt, 2));
                budget.setCurrentSpent(sqlite3_column_double(stmt, 3));
                const unsigned char* per = sqlite3_column_text(stmt, 4);
                if (per != nullptr) budget.setPeriod(string(reinterpret_cast<const char*>(per)));
            } 
            else cerr << "Budget with ID " << id << " not found." << '\n';
            
            sqlite3_finalize(stmt);
        }

        return budget;
    }

    vector<Budget> getAll() override {
        vector<Budget> budgets;
        string sql = "select * from Budget order by category;";

        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(dbConnection->getDatabase(), sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            while (sqlite3_step(stmt) == SQLITE_ROW) {
                Budget budget;
                budget.setId(sqlite3_column_int(stmt, 0));
                const unsigned char* cat = sqlite3_column_text(stmt, 1);
                if (cat != nullptr) budget.setCategory(string(reinterpret_cast<const char*>(cat)));
                budget.setLimitAmount(sqlite3_column_double(stmt, 2));
                budget.setCurrentSpent(sqlite3_column_double(stmt, 3));
                const unsigned char* per = sqlite3_column_text(stmt, 4);
                if (per != nullptr) budget.setPeriod(string(reinterpret_cast<const char*>(per)));
                
                budgets.push_back(budget);
            }
            sqlite3_finalize(stmt);
        }

        return budgets;
    }

    void update(const Budget& budget) override {
        stringstream sql;
        sql << "update Budget set "
            << "category = '" << budget.getCategory() << "', "
            << "limit_amount = " << budget.getLimitAmount() << ", "
            << "current_spent = " << budget.getCurrentSpent() << ", "
            << "period = '" << budget.getPeriod() << "' "
            << "where id = " << budget.getId() << ";";

        cout << "budget updated successfully" << '\n';
    }

    void deleteById(int id) override {
        stringstream sql;
        sql << "delete from budget where id = " << id << ";";

        if (dbConnection->executeNonQuery(sql.str())) 
            cout << "Budget deleted successfully" << '\n';
       
    }

    int count() override {
        string sql = "select count(*) from Budget;";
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

    Budget getByCategory(const string& category) override {
        stringstream sql;
        sql << "select * from Budget where category = '" << category << "';";

        sqlite3_stmt* stmt;
        Budget budget;

        if (sqlite3_prepare_v2(dbConnection->getDatabase(), sql.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            if (sqlite3_step(stmt) == SQLITE_ROW) {
                budget.setId(sqlite3_column_int(stmt, 0));
                const unsigned char* cat = sqlite3_column_text(stmt, 1);
                if (cat != nullptr) budget.setCategory(string(reinterpret_cast<const char*>(cat)));
                budget.setLimitAmount(sqlite3_column_double(stmt, 2));
                budget.setCurrentSpent(sqlite3_column_double(stmt, 3));
                const unsigned char* per = sqlite3_column_text(stmt, 4);
                if (per != nullptr) budget.setPeriod(string(reinterpret_cast<const char*>(per)));
            } else 
                cerr << "budget for category '" << category << "' not found." << endl;
            
            sqlite3_finalize(stmt);
        }

        return budget;
    }

    vector<Budget> getExceededBudgets() override {
        vector<Budget> budgets;
        string sql = "select * from Budget where current_spent > limit_amount;";

        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(dbConnection->getDatabase(), sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            while (sqlite3_step(stmt) == SQLITE_ROW) {
                Budget budget;
                budget.setId(sqlite3_column_int(stmt, 0));
                const unsigned char* cat = sqlite3_column_text(stmt, 1);
                if (cat != nullptr) budget.setCategory(string(reinterpret_cast<const char*>(cat)));
                budget.setLimitAmount(sqlite3_column_double(stmt, 2));
                budget.setCurrentSpent(sqlite3_column_double(stmt, 3));
                const unsigned char* per = sqlite3_column_text(stmt, 4);
                if (per != nullptr) budget.setPeriod(string(reinterpret_cast<const char*>(per)));
                
                budgets.push_back(budget);
            }
            sqlite3_finalize(stmt);
        }

        return budgets;
    }

    vector<Budget> getWarningBudgets(double threshold) override {
        vector<Budget> budgets;
        stringstream sql;
        sql << "select * from Budget where (current_spent / limit_amount) >= " << threshold 
            << " and current_spent <= limit_amount;";

        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(dbConnection->getDatabase(), sql.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            while (sqlite3_step(stmt) == SQLITE_ROW) {
                Budget budget;
                budget.setId(sqlite3_column_int(stmt, 0));
                const unsigned char* cat = sqlite3_column_text(stmt, 1);
                if (cat != nullptr) budget.setCategory(string(reinterpret_cast<const char*>(cat)));
                budget.setLimitAmount(sqlite3_column_double(stmt, 2));
                budget.setCurrentSpent(sqlite3_column_double(stmt, 3));
                const unsigned char* per = sqlite3_column_text(stmt, 4);
                if (per != nullptr) budget.setPeriod(string(reinterpret_cast<const char*>(per)));
                
                budgets.push_back(budget);
            }
            sqlite3_finalize(stmt);
        }

        return budgets;
    }

    void updateCurrentSpent(const string& category, double amount) override {
        stringstream sql;
        sql << "update Budget set current_spent = current_spent + " << amount 
            << " where category = '" << category << "';";

        dbConnection->executeNonQuery(sql.str());
    }

    void resetAllSpent() override {
        string sql = "update Budget set current_spent = 0;";
        
        if (dbConnection->executeNonQuery(sql)) 
            cout << "all budget spending reset successfully" << '\n';
        else cerr << "Failed to reset budgets." << '\n';
    }

    bool categoryExists(const string& category) override {
        stringstream sql;
        sql << "select count(*) from Budget where category = '" << category << "';";

        sqlite3_stmt* stmt;
        int count = 0;

        if (sqlite3_prepare_v2(dbConnection->getDatabase(), sql.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            if (sqlite3_step(stmt) == SQLITE_ROW) {
                count = sqlite3_column_int(stmt, 0);
            }
            sqlite3_finalize(stmt);
        }

        return count > 0;
    }
};

#endif