#ifndef BUDGET_H
#define BUDGET_H

#include <string>
#include <iostream>

using namespace std;

class Budget {
private:
    int id;
    string category;
    double limitAmount;
    double currentSpent;
    string period;

public:
    Budget() : id(0), category(""), limitAmount(0.0), currentSpent(0.0), period("MONTHLY") {}
    
    Budget(const string& cat, double limit, double spent = 0.0, const string& per = "MONTHLY")
        : id(0), category(cat), limitAmount(limit), currentSpent(spent), period(per) {}
    
    Budget(int _id, const string& cat, double limit, double spent, const string& per = "MONTHLY")
        : id(_id), category(cat), limitAmount(limit), currentSpent(spent), period(per) {}

    int getId() const { return id; }
    string getCategory() const { return category; }
    double getLimitAmount() const { return limitAmount; }
    double getCurrentSpent() const { return currentSpent; }
    string getPeriod() const { return period; }
    
    double getRemainingAmount() const { 
        return limitAmount - currentSpent; 
    }
    
    double getPercentageUsed() const {
        if (limitAmount == 0) return 0.0;
        return (currentSpent / limitAmount) * 100.0;
    }
    
    bool isExceeded() const {
        return currentSpent > limitAmount;
    }
    
    bool isCloseToLimit(double threshold = 0.9) const {
        if (limitAmount == 0) return false;
        return (currentSpent / limitAmount) >= threshold;
    }

    void setId(int _id) { id = _id; }
    
    void setCategory(const string& cat) {
        if (!cat.empty())  category = cat;
        else throw invalid_argument("category must not be empty");
    }
    
    void setLimitAmount(double limit) {
        if (limit > 0) limitAmount = limit;
        else throw invalid_argument("limit amount must be positive");
    }
    
    void setCurrentSpent(double spent) {
        if (spent >= 0) currentSpent = spent;
        else throw invalid_argument("current spent must not be negative");
    }
    
    void setPeriod(const string& per) {
        period = per;
    }
    
    void addExpense(double amount) {
        if (amount > 0) currentSpent += amount;
    }
    
    void resetSpent() {
        currentSpent = 0.0;
    }

    void display() const {
        cout << "ID: " << id 
             << "         | Category: " << category 
             << "         | Limit: $" << limitAmount 
             << "         | Spent: $" << currentSpent 
             << "         | Remaining: $" << getRemainingAmount()
             << "         | Used: " << getPercentageUsed() << "%"
             << "         | Period: " << period;
        
        if (isExceeded()) cout << " [EXCEEDED]";
        else if (isCloseToLimit())cout << " [WARNING]";
        
        cout << '\n';
    }

    bool operator==(const Budget& other) const {
        return id == other.id;
    }
};

#endif