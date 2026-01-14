#ifndef INCOMEREPOSITORY_H
#define INCOMEREPOSITORY_H

#include "../Interfaces/IIncomeRepository.h"
#include "../Database/DatabaseConnection.h"
#include "../Entities/Income.h"
#include <sqlite3.h>
#include <vector>
#include <sstream>
#include <iomanip>

using namespace std;

class IncomeRepository : public IIncomeRepository {
private:
    DatabaseConnection* dbConnection;

public:
    IncomeRepository() {
        dbConnection = DatabaseConnection::getInstance();
    }

    void add(const Income& income) override {
        stringstream sql;
        sql << "insert into Income (amount, source, date, description) values ("
            << income.getAmount() << ", '"
            << income.getSource() << "', '"
            << income.getDate() << "', '"
            << income.getDescription() << "');";

        if (dbConnection->executeNonQuery(sql.str())) 
            cout << "Income added successfully! ID: " << dbConnection->getLastInsertId() << '\n';
        else cerr << "Failed to add income." << '\n';
        
    }

    Income getById(int id) override {
        stringstream sql;
        sql << "select * from Income where id = " << id << ";";

        sqlite3_stmt* stmt;
        Income income;

        if (sqlite3_prepare_v2(dbConnection->getDatabase(), sql.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            if (sqlite3_step(stmt) == SQLITE_ROW) {
                income.setId(sqlite3_column_int(stmt, 0));
                income.setAmount(sqlite3_column_double(stmt, 1));
                income.setSource(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)));
                income.setDate(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
                
                const unsigned char* desc = sqlite3_column_text(stmt, 4);
                if (desc != nullptr) {
                    income.setDescription(reinterpret_cast<const char*>(desc));
                }
            } 
            else cerr << "Income with ID " << id << " not found." << '\n';
            
            sqlite3_finalize(stmt);
        }

        return income;
    }

    vector<Income> getAll() override {
        vector<Income> incomes;
        string sql = "select * from Income order by date desc;";

        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(dbConnection->getDatabase(), sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            while (sqlite3_step(stmt) == SQLITE_ROW) {
                Income income;
                income.setId(sqlite3_column_int(stmt, 0));
                income.setAmount(sqlite3_column_double(stmt, 1));
                income.setSource(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)));
                income.setDate(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
                
                const unsigned char* desc = sqlite3_column_text(stmt, 4);
                if (desc != nullptr) {
                    income.setDescription(reinterpret_cast<const char*>(desc));
                }
                
                incomes.push_back(income);
            }
            sqlite3_finalize(stmt);
        }

        return incomes;
    }

    void update(const Income& income) override {
        stringstream sql;
        sql << "update Income set "
            << "amount = " << income.getAmount() << ", "
            << "source = '" << income.getSource() << "', "
            << "date = '" << income.getDate() << "', "
            << "description = '" << income.getDescription() << "' "
            << "where id = " << income.getId() << ";";

        if (dbConnection->executeNonQuery(sql.str())) cout << "Income updated successfully" << '\n';
        else cerr << "Failed to update income." << '\n';
    }

    void deleteById(int id) override {
        stringstream sql;
        sql << "delete from Income where id = " << id << ";";

        if (dbConnection->executeNonQuery(sql.str())) cout << "Income deleted successfully!" << '\n';
        else cerr << "Failed to delete income." << '\n';
    }

    int count() override {
        string sql = "select count(*) from Income;";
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

    vector<Income> getBySource(const string& source) override {
        vector<Income> incomes;
        stringstream sql;
        sql << "select * from Income where source = '" << source << "' order by date desc;";

        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(dbConnection->getDatabase(), sql.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            while (sqlite3_step(stmt) == SQLITE_ROW) {
                Income income;
                income.setId(sqlite3_column_int(stmt, 0));
                income.setAmount(sqlite3_column_double(stmt, 1));
                income.setSource(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)));
                income.setDate(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
                
                const unsigned char* desc = sqlite3_column_text(stmt, 4);
                if (desc != nullptr) {
                    income.setDescription(reinterpret_cast<const char*>(desc));
                }
                
                incomes.push_back(income);
            }
            sqlite3_finalize(stmt);
        }

        return incomes;
    }

    vector<Income> getByDateRange(const string& startDate, const string& endDate) override {
        vector<Income> incomes;
        stringstream sql;
        sql << "select * from Income where date between '" << startDate 
            << "' and '" << endDate << "' order by date desc;";

        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(dbConnection->getDatabase(), sql.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            while (sqlite3_step(stmt) == SQLITE_ROW) {
                Income income;
                income.setId(sqlite3_column_int(stmt, 0));
                income.setAmount(sqlite3_column_double(stmt, 1));
                income.setSource(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)));
                income.setDate(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
                
                const unsigned char* desc = sqlite3_column_text(stmt, 4);
                if (desc != nullptr) {
                    income.setDescription(reinterpret_cast<const char*>(desc));
                }
                
                incomes.push_back(income);
            }
            sqlite3_finalize(stmt);
        }

        return incomes;
    }

    double getTotalIncome() override {
        string sql = "select sum(amount) from Income;";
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

    double getTotalIncomeBySource(const string& source) override {
        stringstream sql;
        sql << "select sum(amount) from Income where source = '" << source << "';";
        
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

    double getTotalIncomeByDateRange(const string& startDate, const string& endDate) override {
        stringstream sql;
        sql << "select sum(amount) from Income where date between '" 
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
};

#endif