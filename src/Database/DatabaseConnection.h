#ifndef DATABASECONNECTION_H
#define DATABASECONNECTION_H

#include <sqlite3.h>
#include <string>
#include <iostream>
#include <stdexcept>
#include "DatabaseConfig.h"

using namespace std;

// Singleton Database Connection Class
// Demonstrates: Singleton Pattern, Encapsulation
class DatabaseConnection {
private:
    static DatabaseConnection* instance;
    sqlite3* db;
    string databasePath;
    bool connected;

    // Private constructor (Singleton pattern)
    DatabaseConnection() : db(nullptr), databasePath(""), connected(false) {}

    // Delete copy constructor and assignment operator
    DatabaseConnection(const DatabaseConnection&) = delete;
    DatabaseConnection& operator=(const DatabaseConnection&) = delete;

public:
    // Get singleton instance
    static DatabaseConnection* getInstance() {
        if (instance == nullptr) {
            instance = new DatabaseConnection();
        }
        return instance;
    }

    // Initialize database connection
    bool connect(const string& dbPath) {
        if (connected) {
            cout << "Already connected to database." << endl;
            return true;
        }

        databasePath = dbPath;
        int result = sqlite3_open(dbPath.c_str(), &db);
        
        if (result != SQLITE_OK) {
            cerr << "Error opening database: " << sqlite3_errmsg(db) << endl;
            connected = false;
            return false;
        }

        connected = true;
        cout << "Successfully connected to database: " << dbPath << endl;
        
        // Enable foreign keys
        executeNonQuery("PRAGMA foreign_keys = ON;");
        
        return true;
    }

    // Close database connection
    void disconnect() {
        if (db != nullptr) {
            sqlite3_close(db);
            db = nullptr;
            connected = false;
            cout << "Database connection closed." << endl;
        }
    }

    // Get database pointer
    sqlite3* getDatabase() const {
        if (!connected || db == nullptr) {
            throw runtime_error("Database not connected");
        }
        return db;
    }

    // Check if connected
    bool isConnected() const {
        return connected;
    }

    // Execute non-query SQL (INSERT, UPDATE, DELETE)
    bool executeNonQuery(const string& sql) {
        if (!connected) {
            cerr << "Database not connected!" << endl;
            return false;
        }

        char* errorMessage = nullptr;
        int result = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errorMessage);

        if (result != SQLITE_OK) {
            cerr << "SQL Error: " << errorMessage << endl;
            sqlite3_free(errorMessage);
            return false;
        }

        return true;
    }

    // Get last inserted row ID
    int getLastInsertId() const {
        return sqlite3_last_insert_rowid(db);
    }

    // Begin transaction
    bool beginTransaction() {
        return executeNonQuery("BEGIN TRANSACTION;");
    }

    // Commit transaction
    bool commit() {
        return executeNonQuery("COMMIT;");
    }

    // Rollback transaction
    bool rollback() {
        return executeNonQuery("ROLLBACK;");
    }

    // Destructor
    ~DatabaseConnection() {
        disconnect();
    }
};

// Initialize static member
DatabaseConnection* DatabaseConnection::instance = nullptr;

#endif // DATABASECONNECTION_H