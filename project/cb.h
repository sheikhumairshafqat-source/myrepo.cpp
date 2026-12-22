#include<iostream>
#include <string>

#ifndef CEMPLOYEE_H
#define CEMPLOYEE_H
#include"e.h"
class cemployee:public employee{

private:
double basesalary{};
double totalsales{};
public:
cemployee(int id , string n ,double base, double sales);
double calculatesalary()const override;
string getcategory()const override;

};
#endif
