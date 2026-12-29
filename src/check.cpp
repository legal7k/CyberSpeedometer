#include "readings.h"
#include <cstdio>
int main(){
 if(speedDisplay(0,true)!=0||speedDisplay(10,true)!=36||speedDisplay(10,false)!=22||
 speedDisplay(26.8224,false)!=60||speedDisplay(-26.8224,true)!=97||speedDisplay(1000,true)!=999)return 1;
 if(fuelPercent(0,0)!=-1||fuelPercent(60,15)!=25||fuelPercent(60,60)!=100||fuelPercent(60,0)!=0||fuelPercent(60,80)!=-1)return 2;
 puts("Speed units, rounding, reverse, tank and invalid values passed");
}
