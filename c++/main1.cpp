#include <iostream>
#include "Box.h"
using namespace std;

int main()
{
    Box b(80.0, 50.0, 40.0);
    cout << "Volume of box: " << b.volume() << endl;
    return 0;
}