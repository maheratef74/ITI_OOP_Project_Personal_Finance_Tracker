#ifndef DATABASECONFIG_H
#define DATABASECONFIG_H

#include <string>

using namespace std;

// Database Configuration Class
// Encapsulates database connection settings
class DatabaseConfig {
private:
    string connectionString;
    string databasePath;
    bool isInitialized;

public:
    DatabaseConfig() : connectionString(""), databasePath(""), isInitialized(false) {}

    // Set connection string (can be file path for SQLite or connection URL for MySQL)
    void setConnectionString(const string& connStr) {
        connectionString = connStr;
        isInitialized = true;
    }

    string getConnectionString() const {
        return connectionString;
    }

    void setDatabasePath(const string& path) {
        databasePath = path;
    }

    string getDatabasePath() const {
        return databasePath;
    }

    bool getIsInitialized() const {
        return isInitialized;
    }

    // Default SQLite configuration
    static DatabaseConfig createSQLiteConfig(const string& dbPath = "finance_tracker.db") {
        DatabaseConfig config;
        config.setDatabasePath(dbPath);
        config.setConnectionString(dbPath);
        return config;
    }
};

#endif // DATABASECONFIG_H