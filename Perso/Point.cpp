#include "Point.h"

namespace A
{
    Point::Point()
        : name_("origin"), x_(0), y_(0)
    {
        std::cout << "Debug : Point::Point() \"" << name_ << "\" x\"" << x_ << "\" y\"" << y_ << "\"" << std::endl;
    }
    Point::Point(const std::string &name, float x, float y)
        : name_(name), x_(x), y_(y)
    {
        std::cout << "Debug : Point::Point(std::string& name, float x, float y) \"" << name_ << "\" x\"" << x_ << "\" y\"" << y_ << "\"" << std::endl;
    }
    Point::Point(const Point &p)
        : name_(p.name_), x_(p.x_), y_(p.y_)
    {
        std::cout << "Debug : Point::Point(std::string& name, float x, float y) \"" << name_ << "\" x\"" << x_ << "\" y\"" << y_ << "\"" << std::endl;
    }
    Point::~Point()
    {
    }

    const std::string &Point::getNAME() const
    {
        return name_;
    }
    float Point::getX() const
    {
        return x_;
    }
    float Point::getY() const
    {
        return y_;
    }
}