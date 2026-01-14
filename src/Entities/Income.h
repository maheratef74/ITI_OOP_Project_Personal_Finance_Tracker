#ifndef INCOME_H
#define INCOME_H

#include <string>
#include <iostream>

using namespace std;

class Income {
private:
    int id;
    double amount;
    string source;
    string date;
    string description;

public:
    Income() : id(0), amount(0.0), source(""), date(""), description("") {}
    
    Income(double amt, const string& src, const string& dt, const string& desc = "")
        : id(0), amount(amt), source(src), date(dt), description(desc) {}
    
    Income(int _id, double amt, const string& src, const string& dt, const string& desc = "")
        : id(_id), amount(amt), source(src), date(dt), description(desc) {}

    int getId() const { return id; }
    double getAmount() const { return amount; }
    string getSource() const { return source; }
    string getDate() const { return date; }
    string getDescription() const { return description; }

    void setId(int _id) { id = _id; }
    
    void setAmount(double amt) {
        if (amt > 0) amount = amt;
        else throw invalid_argument("amount must be positive");
    }
    
    void setSource(const string& src) {
        if (!src.empty()) source = src;
        else throw invalid_argument("source must not be empty");
    }
    
    void setDate(const string& dt) {
        if (!dt.empty()) date = dt;
        else throw invalid_argument("Date must not be empty");
    }
    
    void setDescription(const string& desc) {
        description = desc;
    }

    void display() const {
        cout << "ID: " << id 
             << "         | Amount: $" << amount 
             << "         | Source: " << source 
             << "         | Date: " << date;

        if (!description.empty()) cout << "         | Description: " << description;
        
        cout << '\n';
    }

    bool operator==(const Income& other) const {
        return id == other.id;
    }
};

#endif