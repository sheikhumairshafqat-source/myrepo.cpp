#include<iostream>
#include <string>

#include"ft.h"

femployee::femployee(int id , string n , double salary):employee(id ,n),monthlysalary(salary){};
double femployee::calculatesalary()const{
    return monthlysalary;
}
string femployee::getcategory()const{
    return "Full_Time ";
}
