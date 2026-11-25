#ifndef BOX_H
#define BOX_H

class Box
{
public:
    double length;
    double breadth;
    double height;
    Box(double l, double b, double h);
    double volume();
};

#endif