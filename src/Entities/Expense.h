#ifndef EXPENSE_H
#define EXPENSE_H

#include <string>
#include <iostream>

using namespace std;

class Expense {
private:
    int id;
    double amount;
    string category;
    string date;
    string description;

public:
    Expense() : id(0), amount(0.0), category(""), date(""), description("") {}
    
    Expense(double amt, const string& cat, const string& dt, const string& desc = "")
        : id(0), amount(amt), category(cat), date(dt), description(desc) {}
    
    Expense(int _id, double amt, const string& cat, const string& dt, const string& desc = "")
        : id(_id), amount(amt), category(cat), date(dt), description(desc) {}

    int getId() const { return id; }
    double getAmount() const { return amount; }
    string getCategory() const { return category; }
    string getDate() const { return date; }
    string getDescription() const { return description; }

    void setId(int _id) { id = _id; }
    
    void setAmount(double amt) {
        if (amt > 0)amount = amt;
        else throw invalid_argument("Amount must be positive");
    }
    
    void setCategory(const string& cat) {
        if (!cat.empty())category = cat;
        else throw invalid_argument("Category cannot be empty");
    }
    
    void setDate(const string& dt) {
        if (!dt.empty()) date = dt;
        else throw invalid_argument("Date cannot be empty");
    }
    
    void setDescription(const string& desc) {
        description = desc;
    }

    void display() const {
        cout << "ID: " << id 
             << "         | Amount: $" << amount 
             << "         | Category: " << category 
             << "         | Date: " << date;
             
        if (!description.empty()) cout << "         | Description: " << description;
        
        cout << '\n';
    }

    bool operator==(const Expense& other) const {
        return id == other.id;
    }
};

#endif