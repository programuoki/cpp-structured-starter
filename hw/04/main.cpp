// Homework 4: The scholarship. The task is in topic 4's homework.
//
// A colleague's program compiles but calculates wrongly. Find the bugs
// with the debugger, fix them and tidy the code. Describe what you found
// in hw/04/DEBUGGING.md.
#include <iostream>
#include <iomanip>
#include "input.h"
int main(){
int n=read_int("How many grades? ");
int s=0;int m=0;
for(int i=0;i<=n;i++){int p=read_int("Grade: ");
s+=p;if(p<m)m=p;}
double v=s/n;
std::cout<<std::fixed<<std::setprecision(2)<<"Average: "<<v<<'\n';std::cout<<"Lowest: "<<m<<'\n';
if(v>=8.5&&m>=6)std::cout<<"Scholarship: yes\n";else std::cout<<"Scholarship: no\n";
return 0;}
