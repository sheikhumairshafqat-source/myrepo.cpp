#include<iostream>
#include <string>

#ifndef FEMPLOYEE_H
#define FEMPLOYEE_H
#include"e.h"
class femployee:public employee{

private:
double monthlysalary{};
public:
femployee(int id , string n , double salary);
double calculatesalary()const override;
string getcategory()const override;



};
#endif
