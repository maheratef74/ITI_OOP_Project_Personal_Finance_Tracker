#ifndef REPORTSERVICE_H
#define REPORTSERVICE_H

#include "../Interfaces/IIncomeRepository.h"
#include "../Interfaces/IExpenseRepository.h"
#include "../Interfaces/IBudgetRepository.h"
#include "../Entities/Income.h"
#include "../Entities/Expense.h"
#include "../Entities/Budget.h"
#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>

using namespace std;

class ReportService {
private:
    IIncomeRepository* incomeRepo;
    IExpenseRepository* expenseRepo;
    IBudgetRepository* budgetRepo;

    // helper methods
    void printLine(int w = 50) const{
        for (int i = 0; i < w; ++i) cout << "=";
        cout << '\n';
    }

    string formatCurrency(double amount) const {
        stringstream ss;
        ss << fixed << setprecision(2) << "$" << amount;
        return ss.str();
    }

public:
    ReportService(IIncomeRepository* incomeRepository,
                  IExpenseRepository* expenseRepository,
                  IBudgetRepository* budgetRepository)
        : incomeRepo(incomeRepository),
          expenseRepo(expenseRepository),
          budgetRepo(budgetRepository) {}

    ~ReportService() {

    }

    void generateSummaryReport() const {
        cout << '\n';
        printLine(60);
        cout << "                    FINANCIAL SUMMARY REPORT" << '\n';
        printLine(60);

        vector<Income> incomes = incomeRepo->getAll();
        vector<Expense> expenses = expenseRepo->getAll();
        vector<Budget> budgets = budgetRepo->getAll();

        double totalIncome = 0.0;
        double totalExpense = 0.0;

        for (const auto& income : incomes) totalIncome += income.getAmount();

        for (const auto& expense : expenses) totalExpense += expense.getAmount();

        double netBalance = totalIncome - totalExpense;

        cout << "\n" << left << setw(30) << "Total Income:" << right << setw(20) << formatCurrency(totalIncome) << '\n';
        cout << left << setw(30) << "Total Expenses:" << right << setw(20) << formatCurrency(totalExpense) << '\n';
        printLine(60);
        cout << left << setw(30) << "Net Balance:" << right << setw(20) << formatCurrency(netBalance) << '\n';
        printLine(60);

        cout << "\n" << left << setw(30) << "Income Records:" << right << setw(20) << incomes.size() << '\n';
        cout << left << setw(30) << "Expense Records:" << right << setw(20) << expenses.size() << '\n';
        cout << left << setw(30) << "Budget Categories:" << right << setw(20) << budgets.size() << '\n';

        vector<Budget> exceededBudgets = budgetRepo->getExceededBudgets();
        if (!exceededBudgets.empty()) 
            cout << "\n  WARNING: " << exceededBudgets.size() << " budget(s) exceeded!" << '\n';

        printLine(60);
        cout << '\n';
    }

    void generateCategoryReport() const {
        cout << "\n";
        printLine(60);
        cout << "               EXPENSE CATEGORY BREAKDOWN REPORT" << '\n';
        printLine(60);

        vector<Expense> expenses = expenseRepo->getAll();

        if (expenses.empty()) {
            cout << "\n no expense records found." << '\n';
            printLine(60);
            return;
        }

        vector<string> categories = expenseRepo->getAllCategories();

        cout << "\n" << left << setw(20) << "Category"
             << right << setw(15) << "Amount"
             << setw(15) << "Percentage" << '\n';
        printLine(60);

        double totalExpense = 0.0;
        for (const auto& expense : expenses) totalExpense += expense.getAmount();
        
        for (const auto& category : categories) {
            double categoryTotal = expenseRepo->getTotalExpenseByCategory(category);
            double percentage = (totalExpense > 0) ? (categoryTotal / totalExpense) * 100.0 : 0.0;

            cout << left << setw(20) << category
                 << right << setw(15) << formatCurrency(categoryTotal)
                 << setw(15) << fixed << setprecision(1) << percentage << "%" << '\n';
        }

        printLine(60);
        cout << left << setw(20) << "TOTAL"
             << right << setw(15) << formatCurrency(totalExpense) << '\n';
        printLine(60);
        cout << '\n';
    }

    void generateBudgetStatusReport() const {
        cout << "\n";
        printLine(70);
        cout << "                      BUDGET STATUS REPORT" << '\n';
        printLine(70);

        vector<Budget> budgets = budgetRepo->getAll();

        if (budgets.empty()) {
            cout << "\nNo budgets configured." << '\n';
            printLine(70);
            return;
        }

        cout << "\n" << left << setw(15) << "Category"
             << setw(12) << "Limit"
             << setw(12) << "Spent"
             << setw(12) << "Remaining"
             << setw(12) << "% Used"
             << setw(10) << "Status" << '\n';
        printLine(70);

        vector<Budget> exceededBudgets;

        for (const auto& budget : budgets) {
            double remaining = budget.getRemainingAmount();
            double percentUsed = budget.getPercentageUsed();
            string status = budget.isExceeded() ? " EXCEEDED" : 
                           budget.isCloseToLimit() ? " WARNING" : "✓ OK";

            if (budget.isExceeded()) {
                exceededBudgets.push_back(budget);
            }

            cout << left << setw(15) << budget.getCategory()
                 << setw(12) << formatCurrency(budget.getLimitAmount())
                 << setw(12) << formatCurrency(budget.getCurrentSpent())
                 << setw(12) << formatCurrency(remaining)
                 << setw(12) << fixed << setprecision(1) << percentUsed << "%"
                 << setw(10) << status << '\n';
        }

        printLine(70);

        if (!exceededBudgets.empty()) {
            cout << "\n  EXCEEDED BUDGETS: " << exceededBudgets.size() << '\n';
            for (const auto& budget : exceededBudgets) {
                double excess = budget.getCurrentSpent() - budget.getLimitAmount();
                cout << "   - " << budget.getCategory() << ": Over by " << formatCurrency(excess) << '\n';
            }
        }
        cout << '\n';
    }

    void generateDateRangeReport(const string& startDate, const string& endDate) const {
        cout << '\n';
        printLine(60);
        cout << "           DATE RANGE REPORT (" << startDate << " to " << endDate << ")" << '\n';
        printLine(60);

        vector<Income> incomes = incomeRepo->getByDateRange(startDate, endDate);
        vector<Expense> expenses = expenseRepo->getByDateRange(startDate, endDate);

        double totalIncome = 0.0;
        double totalExpense = 0.0;

        for (const auto& income : incomes) totalIncome += income.getAmount();
        
        for (const auto& expense : expenses) totalExpense += expense.getAmount();
        
        double netBalance = totalIncome - totalExpense;

        cout << "\n" << left << setw(30) << "Total Income:" << right << setw(20) << formatCurrency(totalIncome) << '\n';
        cout << left << setw(30) << "Total Expenses:" << right << setw(20) << formatCurrency(totalExpense) << '\n';
        printLine(60);
        cout << left << setw(30) << "Net Balance:" << right << setw(20) << formatCurrency(netBalance) << '\n';
        printLine(60);

        cout << "\n" << left << setw(30) << "Income Transactions:" << right << setw(20) << incomes.size() << '\n';
        cout << left << setw(30) << "Expense Transactions:" << right << setw(20) << expenses.size() << '\n';
        printLine(60);
        cout << endl;
    }

    void generateDetailedReport() const {
        cout << "\n";
        printLine(70);
        cout << "                      DETAILED FINANCIAL REPORT" << '\n';
        printLine(70);

        cout << "\n" << left << setw(25) << "INCOME RECORDS" << '\n';
        printLine(70);

        vector<Income> incomes = incomeRepo->getAll();
        if (!incomes.empty()) {
            cout << left << setw(5) << "ID"
                 << setw(15) << "Source"
                 << setw(15) << "Amount"
                 << setw(15) << "Date"
                 << setw(20) << "Description" << '\n';
            printLine(70);

            for (const auto& income : incomes) {
                cout << left << setw(5) << income.getId()
                     << setw(15) << income.getSource()
                     << setw(15) << formatCurrency(income.getAmount())
                     << setw(15) << income.getDate()
                     << setw(20) << income.getDescription() << '\n';
            }
        } 
        else 
            cout << "No income records found." << '\n';
        
        cout << "\n" << left << setw(25) << "EXPENSE RECORDS" << '\n';
        printLine(70);

        vector<Expense> expenses = expenseRepo->getAll();
        if (!expenses.empty()) {
            cout << left << setw(5) << "ID"
                 << setw(15) << "Category"
                 << setw(15) << "Amount"
                 << setw(15) << "Date"
                 << setw(20) << "Description" << '\n';
            printLine(70);

            for (const auto& expense : expenses) {
                cout << left << setw(5) << expense.getId()
                     << setw(15) << expense.getCategory()
                     << setw(15) << formatCurrency(expense.getAmount())
                     << setw(15) << expense.getDate()
                     << setw(20) << expense.getDescription() << '\n';
            }
        } 
        else 
            cout << "no expense records found." << '\n';
        
        cout << "\n" << left << setw(25) << "BUDGET RECORDS" << '\n';
        printLine(70);

        vector<Budget> budgets = budgetRepo->getAll();
        if (!budgets.empty()) {
            cout << left << setw(15) << "Category"
                 << setw(15) << "Limit"
                 << setw(15) << "Spent"
                 << setw(15) << "Remaining"
                 << setw(10) << "Period" << '\n';
            printLine(70);

            for (const auto& budget : budgets) {
                cout << left << setw(15) << budget.getCategory()
                     << setw(15) << formatCurrency(budget.getLimitAmount())
                     << setw(15) << formatCurrency(budget.getCurrentSpent())
                     << setw(15) << formatCurrency(budget.getRemainingAmount())
                     << setw(10) << budget.getPeriod() << '\n';
            }
        } else {
            cout << "no budgets configured." << '\n';
        }

        printLine(70);
        cout << '\n';
    }
};

#endif 
