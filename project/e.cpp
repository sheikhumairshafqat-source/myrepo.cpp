#include<iostream>
#include <string>

using namespace std;
#include"e.h"
employee::employee(int id , string n):empID(id),name(n){};
void employee::display()const{

  cout<<"Name: "<<name<<endl<<"ID: "<<empID<<endl<<"Category: "<<getcategory()<<endl
  <<"Salary: "<<calculatesalary()<<endl;


}
  employee ::~employee(){};
