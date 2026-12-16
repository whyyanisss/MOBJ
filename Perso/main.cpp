#include "Point.h"
#include <iostream>
#include <string>


int main()
{
    std::string name;
    float x, y;
    std::cin >> name;
    std::cin >> x;
    std::cin >> y;

    A::Point p0;
    A::Point p1(name, x, y);
    A::Point p2(p1);
    return 0;
}