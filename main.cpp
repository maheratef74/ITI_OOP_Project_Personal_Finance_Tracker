#include <iostream>
#include <sys/stat.h>
#include "src/Database/DatabaseConnection.h"
#include "src/Database/DatabaseConfig.h"
#include "src/Repositories/IncomeRepository.h"
#include "src/Repositories/ExpenseRepository.h"
#include "src/Repositories/BudgetRepository.h"
#include "src/Interfaces/IIncomeRepository.h"
#include "src/Services/ReportService.h"
#include "src/UI/ConsoleUI.h"

using namespace std;

// Helper function to check if file exists
bool fileExists(const string& filename) {
    struct stat buffer;
    return (stat(filename.c_str(), &buffer) == 0);
}

int main() {
    cout << "  Personal Finance Tracker         " << '\n';
    cout << "oop project - ITI 2026" << '\n';
    cout << '\n';

    string dbFileName = "finance_tracker.db";
    
    bool isNewDatabase = !fileExists(dbFileName);
    
    if (isNewDatabase) cout << "Creating new database: " << dbFileName << '\n';
    else cout << "Using existing database: " << dbFileName << '\n';
    
    cout << "Connecting to database..." << '\n';
    
    DatabaseConnection* dbConnection = DatabaseConnection::getInstance();
    
    if (!dbConnection->connect(dbFileName)) {
        cerr << "Failed to connect to database!" << '\n';
        cerr << "Please check if you have write permissions in this directory." << '\n';
        return 1;
    }

    if (isNewDatabase) {
        cout << "Initializing database schema..." << '\n';

        string createIncomeTable = R"(
            CREATE TABLE IF NOT EXISTS Income (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                amount REAL NOT NULL CHECK(amount > 0),
                source VARCHAR(100) NOT NULL,
                date DATE NOT NULL,
                description TEXT,
                created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
            );
        )";

        string createExpenseTable = R"(
            CREATE TABLE IF NOT EXISTS Expense (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                amount REAL NOT NULL CHECK(amount > 0),
                category VARCHAR(50) NOT NULL,
                date DATE NOT NULL,
                description TEXT,
                created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
            );
        )";

        string createBudgetTable = R"(
            CREATE TABLE IF NOT EXISTS Budget (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                category VARCHAR(50) NOT NULL UNIQUE,
                limit_amount REAL NOT NULL CHECK(limit_amount > 0),
                current_spent REAL DEFAULT 0 CHECK(current_spent >= 0),
                period VARCHAR(20) DEFAULT 'MONTHLY',
                created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
                updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
            );
        )";

        if (!dbConnection->executeNonQuery(createIncomeTable) ||
            !dbConnection->executeNonQuery(createExpenseTable) ||
            !dbConnection->executeNonQuery(createBudgetTable)) {
            cerr << "Failed to create database schema!" << '\n';
            return 1;
        }

        cout << "Database schema created successfully!" << '\n';
        
        cout << "Adding sample data..." << '\n';
        
        string insertSampleIncome = R"(
            INSERT INTO Income (amount, source, date, description) VALUES
            (5000.00, 'Salary', '2025-01-01', 'Monthly salary'),
            (500.00, 'Freelance', '2025-01-05', 'Web development project');
        )";
        
        string insertSampleExpense = R"(
            INSERT INTO Expense (amount, category, date, description) VALUES
            (200.00, 'Food', '2025-01-02', 'Groceries'),
            (50.00, 'Transportation', '2025-01-03', 'Gas'),
            (100.00, 'Entertainment', '2025-01-04', 'Movie tickets');
        )";
        
        string insertSampleBudget = R"(
            INSERT INTO Budget (category, limit_amount, current_spent) VALUES
            ('Food', 500.00, 200.00),
            ('Transportation', 300.00, 50.00),
            ('Entertainment', 200.00, 100.00),
            ('Utilities', 400.00, 0.00);
        )";
        
        dbConnection->executeNonQuery(insertSampleIncome);
        dbConnection->executeNonQuery(insertSampleExpense);
        dbConnection->executeNonQuery(insertSampleBudget);
        
        cout << "Sample data added successfully!" << '\n';
    }
    
    cout << '\n';

    IIncomeRepository* incomeRepo = new IncomeRepository();
    IExpenseRepository* expenseRepo = new ExpenseRepository();
    IBudgetRepository* budgetRepo = new BudgetRepository();

    FinanceService* financeService = new FinanceService(incomeRepo, expenseRepo, budgetRepo);
    ReportService* reportService = new ReportService(incomeRepo, expenseRepo, budgetRepo);

    ConsoleUI* ui = new ConsoleUI(financeService, reportService);

    ui->run();

    delete ui;
    delete reportService;
    delete financeService;
    delete budgetRepo;
    delete expenseRepo;
    delete incomeRepo;

    dbConnection->disconnect();

    cout << "\nDatabase file saved as: " << dbFileName << '\n';
    cout << "You can backup this file to preserve your data." << '\n';

    return 0;
}