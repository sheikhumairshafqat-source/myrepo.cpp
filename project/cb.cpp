#include<iostream>
#include"cb.h"
#include <string>

cemployee::cemployee(int id , string n ,double base, double sales):employee(id ,n)
,basesalary(base), totalsales(sales){};
double cemployee::calculatesalary()const{
    return basesalary + (0.10 * totalsales);
}
string cemployee::getcategory()const{
    return "Commission_Based";
}
