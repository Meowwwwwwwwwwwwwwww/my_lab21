#include "average.h"

Average::Average(int x, int y){
    a = x;
    b = y;
}

float Average::getAverage(){
    return (a + b) / 2.0;
}
