-- Personal Finance Tracker Database Schema

DROP TABLE IF EXISTS Income;
DROP TABLE IF EXISTS Expense;
DROP TABLE IF EXISTS Budget;

CREATE TABLE Income (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    amount REAL NOT NULL CHECK(amount > 0),
    source VARCHAR(100) NOT NULL,
    date DATE NOT NULL,
    description TEXT,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

CREATE TABLE Expense (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    amount REAL NOT NULL CHECK(amount > 0),
    category VARCHAR(50) NOT NULL,
    date DATE NOT NULL,
    description TEXT,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

CREATE TABLE Budget (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    category VARCHAR(50) NOT NULL UNIQUE,
    limit_amount REAL NOT NULL CHECK(limit_amount > 0),
    current_spent REAL DEFAULT 0 CHECK(current_spent >= 0),
    period VARCHAR(20) DEFAULT 'MONTHLY',
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);


INSERT INTO Income (amount, source, date, description) VALUES
(5000.00, 'Salary', '2025-01-01', 'Monthly salary'),
(500.00, 'Freelance', '2025-01-05', 'Web development project');

INSERT INTO Expense (amount, category, date, description) VALUES
(200.00, 'Food', '2025-01-02', 'Groceries'),
(50.00, 'Transportation', '2025-01-03', 'Gas'),
(100.00, 'Entertainment', '2025-01-04', 'Movie tickets');

INSERT INTO Budget (category, limit_amount, current_spent) VALUES
('Food', 500.00, 200.00),
('Transportation', 300.00, 50.00),
('Entertainment', 200.00, 100.00),
('Utilities', 400.00, 0.00);