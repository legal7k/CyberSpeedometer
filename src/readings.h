#pragma once
#include <cmath>
#include <algorithm>
inline int speedDisplay(double v,bool metric){
 if(!std::isfinite(v))return -1;
 return int(std::round(std::min(999.,std::abs(v)*(metric?3.6:3600./1609.344))));
}
inline int fuelPercent(double c,double l){
 if(!std::isfinite(l)||!std::isfinite(c)||c<0.1||l<0||l>c*1.02)return -1;
 return int(std::round(std::min(100.,100.*l/c)));
}
