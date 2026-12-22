#include<iostream>
#include <string>

#include"pt.h"

pemployee::pemployee(int id , string n , int hours, double rate):employee(id ,n)
,hoursworked(hours), hourlyrate(rate){};
double pemployee::calculatesalary()const{
    return hoursworked* hourlyrate ;
}
string pemployee::getcategory()const{
    return "Part_Time ";
}
