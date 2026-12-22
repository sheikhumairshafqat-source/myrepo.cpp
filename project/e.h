#ifndef E_H
#define E_H

#include <iostream>
#include <string>
using namespace std;
class employee{
    private:
    int empID{};
    string name{};

    public:
    employee(int id , string n);
    virtual double calculatesalary()const=0;
    virtual string getcategory()const=0;
    void display()const;
    virtual ~employee();
};
#endif
