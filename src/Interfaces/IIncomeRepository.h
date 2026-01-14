#ifndef IINCOMEREPOSITORY_H
#define IINCOMEREPOSITORY_H

#include "IRepository.h"
#include "../Entities/Income.h"
#include <vector>
#include <string>

using namespace std;

class IIncomeRepository : public IRepository<Income> {
public:
    virtual vector<Income> getBySource(const string& source) = 0;
    virtual vector<Income> getByDateRange(const string& startDate, const string& endDate) = 0;
    virtual double getTotalIncome() = 0;
    virtual double getTotalIncomeBySource(const string& source) = 0;
    virtual double getTotalIncomeByDateRange(const string& startDate, const string& endDate) = 0;
    
    virtual ~IIncomeRepository() = default;
};

#endif 