#ifndef IBUDGETREPOSITORY_H
#define IBUDGETREPOSITORY_H

#include "IRepository.h"
#include "../Entities/Budget.h"
#include <vector>
#include <string>

using namespace std;

class IBudgetRepository : public IRepository<Budget> {
public:
    virtual Budget getByCategory(const string& category) = 0;
    virtual vector<Budget> getExceededBudgets() = 0;
    virtual vector<Budget> getWarningBudgets(double threshold = 0.9) = 0;
    virtual void updateCurrentSpent(const string& category, double amount) = 0;
    virtual void resetAllSpent() = 0;
    virtual bool categoryExists(const string& category) = 0;
    
    virtual ~IBudgetRepository() = default;
};

#endif 