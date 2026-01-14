#ifndef IREPOSITORY_H
#define IREPOSITORY_H

#include <vector>

using namespace std;

template<typename T>
class IRepository {
public:
    virtual void add(const T& entity) = 0;
    virtual T getById(int id) = 0;
    virtual vector<T> getAll() = 0;
    virtual void update(const T& entity) = 0;
    virtual void deleteById(int id) = 0;
    virtual int count() = 0;
    
    virtual ~IRepository() = default;
};

#endif