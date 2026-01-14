#ifndef IEXPENSEREPOSITORY_H
#define IEXPENSEREPOSITORY_H

#include "IRepository.h"
#include "../Entities/Expense.h"
#include <vector>
#include <string>

using namespace std;

class IExpenseRepository : public IRepository<Expense> {
public:
    virtual vector<Expense> getByCategory(const string& category) = 0;
    virtual vector<Expense> getByDateRange(const string& startDate, const string& endDate) = 0;
    virtual double getTotalExpense() = 0;
    virtual double getTotalExpenseByCategory(const string& category) = 0;
    virtual double getTotalExpenseByDateRange(const string& startDate, const string& endDate) = 0;
    virtual vector<string> getAllCategories() = 0;
    
    virtual ~IExpenseRepository() = default;
};

#endif // IEXPENSEREPOSITORY_H