#include<iostream>
#include <string>

#ifndef PEMPLOYEE_H
#define PEMPLOYEE_H
#include"e.h"
class pemployee:public employee{

private:
int hoursworked{};
double hourlyrate{};
public:
pemployee(int id , string n ,int hours, double rate);
double calculatesalary()const override;
string getcategory()const override;



};
#endif
