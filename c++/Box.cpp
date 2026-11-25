#include <iostream>
#include "Box.h"
using namespace std;

Box::Box(double l, double b, double h)
{
    length = l;
    breadth = b;
    height = h;
}

double Box::volume()
{
    return length * breadth * height;
}