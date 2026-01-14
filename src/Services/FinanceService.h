#ifndef FINANCESERVICE_H
#define FINANCESERVICE_H

#include "../Interfaces/IIncomeRepository.h"
#include "../Interfaces/IExpenseRepository.h"
#include "../Interfaces/IBudgetRepository.h"
#include "../Repositories/IncomeRepository.h"
#include "../Repositories/ExpenseRepository.h"
#include "../Repositories/BudgetRepository.h"
#include "../Entities/Income.h"
#include "../Entities/Expense.h"
#include "../Entities/Budget.h"
#include <iostream>
#include <memory>

using namespace std;

class FinanceService {
private:
    IIncomeRepository* incomeRepo;
    IExpenseRepository* expenseRepo;
    IBudgetRepository* budgetRepo;

public:
    FinanceService(IIncomeRepository* incomeRepository, 
                   IExpenseRepository* expenseRepository,
                   IBudgetRepository* budgetRepository) 
        : incomeRepo(incomeRepository), 
          expenseRepo(expenseRepository),
          budgetRepo(budgetRepository) {}

    FinanceService() {
        incomeRepo = new IncomeRepository();
        expenseRepo = new ExpenseRepository();
        budgetRepo = new BudgetRepository();
    }

   
    ~FinanceService() {
    }

    void addIncome(double amount, const string& source, const string& date, const string& description = "") {
        try {
            Income income(amount, source, date, description);
            incomeRepo->add(income);
        } 
        catch (const exception& e) {
            cerr << "error adding income: " << e.what() << '\n';
        }
    }

    void viewAllIncomes() {
        vector<Income> incomes = incomeRepo->getAll();
        
        if (incomes.size() == 0) {
            cout << "\n no income records found." << '\n';
            return;
        }

        cout << "\n========== All Income Records ==========" << '\n';

        for (const auto& income : incomes) income.display();
        
        cout << "========================================" << '\n';
        cout << "total incomes: " << incomes.size() << '\n';
    }

    void updateIncome(int id, double amount, const string& source, const string& date, const string& description = "") {
        try {
            Income income(id, amount, source, date, description);
            incomeRepo->update(income);
        } 
        catch (const exception& e) {
            cerr << "error updating income: " << e.what() << '\n';
        }
    }

    void deleteIncome(int id){
        incomeRepo->deleteById(id);
    }

    Income getIncomeById(int id) {
        return incomeRepo->getById(id);
    }

    // ========== Expense Operations ==========
    
    void addExpense(double amount, const string& category, const string& date, const string& description = "") {
        try {
            Expense expense(amount, category, date, description);
            expenseRepo->add(expense);
            
            if (budgetRepo->categoryExists(category)) {
                budgetRepo->updateCurrentSpent(category, amount);
                checkBudgetAlert(category);
            }
        } 
        catch (const exception& e) {
            cerr << "error adding expense: " << e.what() << '\n';
        }
    }

    void viewAllExpenses() {
        vector<Expense> expenses = expenseRepo->getAll();
        
        if (expenses.size() == 0) {
            cout << "\n no expense records found." << '\n';
            return;
        }

        cout << "\n========== All Expense Records ==========" << '\n';
        
        for (const auto& expense : expenses) expense.display();
        
        cout << "========================================" << '\n';
        cout << "Total Expenses: " << expenses.size() << '\n';
    }

    void updateExpense(int id, double amount, const string& category, const string& date, const string& description = "") {
        try {
            Expense expense(id, amount, category, date, description);
            expenseRepo->update(expense);
        } 
        catch (const exception& e) {
            cerr << "error updating expense: " << e.what() << '\n';
        }
    }

    void deleteExpense(int id) {
        expenseRepo->deleteById(id);
    }

    Expense getExpenseById(int id) {
        return expenseRepo->getById(id);
    }

    void viewExpensesByCategory(const string& category) {
        vector<Expense> expenses = expenseRepo->getByCategory(category);

        if (expenses.size() == 0) {
            cout << "\n no expenses found for category: " << category << '\n';
            return;
        }

        cout << "\n========== Expenses for " << category << " ==========" << '\n';

        for (const auto& expense : expenses) expense.display();
        
        cout << "Total: $" << expenseRepo->getTotalExpenseByCategory(category) << '\n';
    }

    // ========== Budget Operations ==========
    
    void setBudget(const string& category, double limitAmount, const string& period = "MONTHLY") {
        try {
            if (budgetRepo->categoryExists(category)) {
                cout << "Budget already exists for category: " << category << '\n';
                cout << "use update budget option to move it." << '\n';
                return;
            }

            double currentSpent = expenseRepo->getTotalExpenseByCategory(category);
            Budget budget(category, limitAmount, currentSpent, period);
            budgetRepo->add(budget);
            
            checkBudgetAlert(category);
        } 
        catch (const exception& e) {
            cerr << "error setting budget: " << e.what() << '\n';
        }
    }

    void viewAllBudgets() {
        vector<Budget> budgets = budgetRepo->getAll();
        
        if (budgets.size() == 0) {
            cout << "\n no budgets found." << '\n';
            return;
        }

        cout << "\n========== All Budgets ==========" << '\n';

        for (const auto& budget : budgets) budget.display();
        
        cout << "================================" << '\n';
    }

    void updateBudget(int id, const string& category, double limitAmount, const string& period = "MONTHLY") {
        try {
            Budget budget = budgetRepo->getById(id);
            if (budget.getId() == 0) {
                cout << "budget not found!" << '\n';
                return;
            }

            budget.setCategory(category);
            budget.setLimitAmount(limitAmount);
            budget.setPeriod(period);
            budgetRepo->update(budget);
        } catch (const exception& e) {
            cerr << "error updating budget: " << e.what() << '\n';
        }
    }

    void deleteBudget(int id) {
        budgetRepo->deleteById(id);
    }

    void checkBudgetAlert(const string& category) {
        if (!budgetRepo->categoryExists(category)) {
            return;
        }

        Budget budget = budgetRepo->getByCategory(category);
        
        if (budget.isExceeded()) {
            cout << "\n  ALERT: Budget EXCEEDED for " << category << "!" << '\n';
            cout << "Limit: $" << budget.getLimitAmount() 
                 << " | Spent: $" << budget.getCurrentSpent() 
                 << " | Over: $" << (budget.getCurrentSpent() - budget.getLimitAmount()) << '\n';
        } 
        else if (budget.isCloseToLimit(0.9)) {
            cout << "\n  WARNING: Budget for " << category << " is at " 
                 << budget.getPercentageUsed() << "%!" << '\n';
            cout << "Remaining: $" << budget.getRemainingAmount() << '\n';
        }
    }

    void checkAllBudgetAlerts() {
        vector<Budget> exceeded = budgetRepo->getExceededBudgets();
        vector<Budget> warnings = budgetRepo->getWarningBudgets(0.9);

        if (!exceeded.empty()) {
            cout << "\n========== EXCEEDED BUDGETS ==========" << '\n';
           
            for (const auto& budget : exceeded) budget.display();
        }

        if (!warnings.empty()) {
            cout << "\n========== WARNING BUDGETS (>90%) ==========" << '\n';
            
            for (const auto& budget : warnings) budget.display();
        }

        if (exceeded.empty() && warnings.empty()) {
            cout << "\n✓ All budgets are within limits!" << '\n';
        }
    }
    
    double getTotalIncome() {
        return incomeRepo->getTotalIncome();
    }

    double getTotalExpense() {
        return expenseRepo->getTotalExpense();
    }

    double getNetBalance() {
        return getTotalIncome() - getTotalExpense();
    }

    void viewFinancialSummary() {
        cout << "\n========== Financial Summary ==========" << '\n';
        cout << "Total Income:   $" << getTotalIncome() << '\n';
        cout << "Total Expense:  $" << getTotalExpense() << '\n';
        cout << "Net Balance:    $" << getNetBalance() << '\n';
        cout << "=======================================" << '\n';
        checkAllBudgetAlerts();
    }
    
    vector<string> getAllExpenseCategories() {
        return expenseRepo->getAllCategories();
    }

    void resetAllBudgets() {
        budgetRepo->resetAllSpent();
    }
};

#endif 