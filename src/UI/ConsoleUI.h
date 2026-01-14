#ifndef CONSOLEUI_H
#define CONSOLEUI_H

#include "../Services/FinanceService.h"
#include "../Services/ReportService.h"
#include <iostream>
#include <string>
#include <limits>

using namespace std;

class ConsoleUI {
private:
    FinanceService* financeService;
    ReportService* reportService;
    bool running;

    void clearInputBuffer() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    void pause() {
        cout << "\n press enter to continue...";
        cin.get();
    }

public:
    ConsoleUI(FinanceService* fs, ReportService* rs) 
        : financeService(fs), reportService(rs), running(true) {}

    void displayMainMenu() {
      
        cout << "    PERSONAL FINANCE TRACKER             " << '\n';
        cout << "\n1.  Income Management" << '\n';
        cout << "2.  Expense Management" << '\n';
        cout << "3.  Budget Management" << '\n';
        cout << "4.  Financial Reports" << '\n';
        cout << "5.  View Summary" << '\n';
        cout << "0.  Exit" << '\n';
        cout << "\nEnter your choice: ";
    }

    void displayIncomeMenu() {
        cout << "\n========== Income Management ==========" << '\n';
        cout << "1. Add Income" << '\n';
        cout << "2. View All Incomes" << '\n';
        cout << "3. Update Income" << '\n';
        cout << "4. Delete Income" << '\n';
        cout << "0. Back to Main Menu" << '\n';
        cout << "\nEnter your choice: ";
    }

    void displayExpenseMenu() {
        cout << "\n========== Expense Management ==========" << '\n';
        cout << "1. Add Expense" << '\n';
        cout << "2. View All Expenses" << '\n';
        cout << "3. View Expenses by Category" << '\n';
        cout << "4. Update Expense" << '\n';
        cout << "5. Delete Expense" << '\n';
        cout << "0. Back to Main Menu" << '\n';
        cout << "\nEnter your choice: ";
    }

    void displayBudgetMenu() {
        cout << "\n========== Budget Management ==========" << '\n';
        cout << "1. Set Budget" << '\n';
        cout << "2. View All Budgets" << '\n';
        cout << "3. Update Budget" << '\n';
        cout << "4. Delete Budget" << '\n';
        cout << "5. Check Budget Alerts" << '\n';
        cout << "6. Reset All Budgets" << '\n';
        cout << "0. Back to Main Menu" << '\n';
        cout << "\nEnter your choice: ";
    }

    void displayReportMenu() {
        cout << "\n========== Financial Reports ==========" << '\n';
        cout << "1. Summary Report" << '\n';
        cout << "2. Category Report" << '\n';
        cout << "3. Budget Status Report" << '\n';
        cout << "4. Date Range Report" << '\n';
        cout << "5. Detailed Report (All)" << '\n';
        cout << "0. Back to Main Menu" << '\n';
        cout << "\nEnter your choice: ";
    }

    void handleAddIncome() {
        double amount;
        string source, date, description;

        cout << "\n--- Add Income ---" << '\n';
        cout << "Enter amount: $";
        cin >> amount;
        clearInputBuffer();

        cout << "Enter source: ";
        getline(cin, source);

        cout << "Enter date (YYYY-MM-DD): ";
        getline(cin, date);

        cout << "Enter description (optional): ";
        getline(cin, description);

        financeService->addIncome(amount, source, date, description);
        pause();
    }

    void handleViewAllIncomes() {
        financeService->viewAllIncomes();
        pause();
    }

    void handleUpdateIncome() {
        int id;
        double amount;
        string source, date, description;

        cout << "\n--- Update Income ---" << '\n';
        cout << "Enter Income ID: ";
        cin >> id;
        clearInputBuffer();

        Income income = financeService->getIncomeById(id);
        if (income.getId() == 0) {
            cout << "Income not found!" << '\n';
            pause();
            return;
        }

        cout << "Current Details:" << '\n';
        income.display();

        cout << "\nEnter new amount: $";
        cin >> amount;
        clearInputBuffer();

        cout << "enter new source: ";
        getline(cin, source);

        cout << "Enter new date (YYYY-MM-DD): ";
        getline(cin, date);

        cout << "enter new description: ";
        getline(cin, description);

        financeService->updateIncome(id, amount, source, date, description);
        pause();
    }

    void handleDeleteIncome() {
        int id;
        cout << "\n--- Delete Income ---" << '\n';
        cout << "Enter Income ID: ";
        cin >> id;
        clearInputBuffer();

        financeService->deleteIncome(id);
        pause();
    }

    void handleAddExpense() {
        double amount;
        string category, date, description;

        cout << "\n--- Add Expense ---" << '\n';
        cout << "Enter amount: $";
        cin >> amount;
        clearInputBuffer();

        cout << "Enter category: ";
        getline(cin, category);

        cout << "Enter date (YYYY-MM-DD): ";
        getline(cin, date);

        cout << "Enter description (optional): ";
        getline(cin, description);

        financeService->addExpense(amount, category, date, description);
        pause();
    }

    void handleViewAllExpenses() {
        financeService->viewAllExpenses();
        pause();
    }

    void handleViewExpensesByCategory() {
        string category;
        cout << "\n--- View Expenses by Category ---" << '\n';
        cout << "Enter category: ";
        getline(cin, category);

        financeService->viewExpensesByCategory(category);
        pause();
    }

    void handleUpdateExpense() {
        int id;
        double amount;
        string category, date, description;

        cout << "\n--- Update Expense ---" << '\n';
        cout << "Enter Expense ID: ";
        cin >> id;
        clearInputBuffer();

        Expense expense = financeService->getExpenseById(id);
        if (expense.getId() == 0) {
            cout << "Expense not found!" << '\n';
            pause();
            return;
        }

        cout << "Current Details:" << '\n';
        expense.display();

        cout << "\nEnter new amount: $";
        cin >> amount;
        clearInputBuffer();

        cout << "Enter new category: ";
        getline(cin, category);

        cout << "Enter new date (YYYY-MM-DD): ";
        getline(cin, date);

        cout << "Enter new description: ";
        getline(cin, description);

        financeService->updateExpense(id, amount, category, date, description);
        pause();
    }

    void handleDeleteExpense() {
        int id;
        cout << "\n--- Delete Expense ---" << '\n';
        cout << "Enter Expense ID: ";
        cin >> id;
        clearInputBuffer();

        financeService->deleteExpense(id);
        pause();
    }

    void handleSetBudget() {
        string category, period;
        double limitAmount;

        cout << "\n--- Set Budget ---" << '\n';
        cout << "Enter category: ";
        getline(cin, category);

        cout << "Enter limit amount: $";
        cin >> limitAmount;
        clearInputBuffer();

        cout << "Enter period (MONTHLY/YEARLY): ";
        getline(cin, period);
        if (period.empty()) period = "MONTHLY";

        financeService->setBudget(category, limitAmount, period);
        pause();
    }

    void handleViewAllBudgets() {
        financeService->viewAllBudgets();
        pause();
    }

    void handleUpdateBudget() {
        int id;
        string category, period;
        double limitAmount;

        cout << "\n--- Update Budget ---" << '\n';
        cout << "Enter Budget ID: ";
        cin >> id;
        clearInputBuffer();

        cout << "Enter new category: ";
        getline(cin, category);

        cout << "Enter new limit amount: $";
        cin >> limitAmount;
        clearInputBuffer();

        cout << "Enter period (MONTHLY/YEARLY): ";
        getline(cin, period);

        financeService->updateBudget(id, category, limitAmount, period);
        pause();
    }

    void handleDeleteBudget() {
        int id;
        cout << "\n--- Delete Budget ---" << '\n';
        cout << "Enter Budget ID: ";
        cin >> id;
        clearInputBuffer();

        financeService->deleteBudget(id);
        pause();
    }

    void handleCheckBudgetAlerts() {
        financeService->checkAllBudgetAlerts();
        pause();
    }

    void handleResetAllBudgets() {
        char confirm;
        cout << "\n--- Reset All Budgets ---" << '\n';
        cout << "This will reset all budget spending to 0. Continue? (y/n): ";
        cin >> confirm;
        clearInputBuffer();

        if (confirm == 'y' || confirm == 'Y') financeService->resetAllBudgets();
        else cout << "Operation cancelled." << '\n';
    
        pause();
    }

    void handleSummaryReport() {
        reportService->generateSummaryReport();
        pause();
    }

    void handleCategoryReport() {
        reportService->generateCategoryReport();
        pause();
    }

    void handleBudgetStatusReport() {
        reportService->generateBudgetStatusReport();
        pause();
    }

    void handleDateRangeReport() {
        string startDate, endDate;
        cout << "\n--- Date Range Report ---" << endl;
        cout << "Enter start date (YYYY-MM-DD): ";
        getline(cin, startDate);
        cout << "Enter end date (YYYY-MM-DD): ";
        getline(cin, endDate);

        reportService->generateDateRangeReport(startDate, endDate);
        pause();
    }

    void handleDetailedReport() {
        reportService->generateDetailedReport();
        pause();
    }

    void handleViewSummary() {
        financeService->viewFinancialSummary();
        pause();
    }

    void handleIncomeManagement() {
        int choice;
        do {
            displayIncomeMenu();
            cin >> choice;
            clearInputBuffer();

            switch (choice) {
                case 1: handleAddIncome(); break;
                case 2: handleViewAllIncomes(); break;
                case 3: handleUpdateIncome(); break;
                case 4: handleDeleteIncome(); break;
                case 0: break;
                default: cout << "Invalid choice!" << '\n'; pause();
            }
        } while (choice != 0);
    }

    void handleExpenseManagement() {
        int choice;
        do {
            displayExpenseMenu();
            cin >> choice;
            clearInputBuffer();

            switch (choice) {
                case 1: handleAddExpense(); break;
                case 2: handleViewAllExpenses(); break;
                case 3: handleViewExpensesByCategory(); break;
                case 4: handleUpdateExpense(); break;
                case 5: handleDeleteExpense(); break;
                case 0: break;
                default: cout << "Invalid choice!" << '\n'; pause();
            }
        } while (choice != 0);
    }

    void handleBudgetManagement() {
        int choice;
        do {
            displayBudgetMenu();
            cin >> choice;
            clearInputBuffer();

            switch (choice) {
                case 1: handleSetBudget(); break;
                case 2: handleViewAllBudgets(); break;
                case 3: handleUpdateBudget(); break;
                case 4: handleDeleteBudget(); break;
                case 5: handleCheckBudgetAlerts(); break;
                case 6: handleResetAllBudgets(); break;
                case 0: break;
                default: cout << "Invalid choice!" << '\n'; pause();
            }
        } while (choice != 0);
    }

    void handleReports() {
        int choice;
        do {
            displayReportMenu();
            cin >> choice;
            clearInputBuffer();

            switch (choice) {
                case 1: handleSummaryReport(); break;
                case 2: handleCategoryReport(); break;
                case 3: handleBudgetStatusReport(); break;
                case 4: handleDateRangeReport(); break;
                case 5: handleDetailedReport(); break;
                case 0: break;
                default: cout << "Invalid choice!" << '\n'; pause();
            }
        } while (choice != 0);
    }

    void run() {
        int choice;
        
        while (running) {
            displayMainMenu();
            cin >> choice;
            clearInputBuffer();

            switch (choice) {
                case 1: handleIncomeManagement(); break;
                case 2: handleExpenseManagement(); break;
                case 3: handleBudgetManagement(); break;
                case 4: handleReports(); break;
                case 5: handleViewSummary(); break;
                case 0:
                    running = false;
                    cout << "\nThank you for using Personal Finance Tracker!" << '\n';
                    break;
                default:
                    cout << "Invalid choice! Please try again." << '\n';
                    pause();
            }
        }
    }
};

#endif 