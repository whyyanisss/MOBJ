#include "Box.h"
#include <iostream>

namespace tme2 
{

    Box::Box()
    : name_("unknown") , x1_(1) , y1_(1), x2_(-1), y2_(-1)
    {
        //Debug: Box::Box() <"NAME" [x1 y1 x2 y2]>
        //std::cerr << "Debug: Box::Box()" << "<\"" << name_ << "\"" << "[ "<< x1_  << " "<< y1_  << " "<< x2_  << " "<< y2_ << "]>" << std::endl;
        std::cerr << "Debug: Box::Box()" << *this << std::endl;
    }

    Box::Box( const std::string& name, long x1, long y1, long x2, long y2)
    : name_(name), x1_(x1), y1_(y1), x2_(x2), y2_(y2)
    {   
        if (x1_ > x2_) std::swap(x1_, x2_);
        if (y1_ > y2_) std::swap(y1_, y2_);
        //std::cerr << "Debug: Box::Box(const std::string& name, int x1, int y1, int x2, int y2)" << "<\"" << name_ << "\"" << "[ "<< x1_  << " "<< y1_  << " "<< x2_  << " "<< y2_ << "]>" << std::endl;
        std::cerr << "Debug: Box::Box(const std::string& name, int x1, int y1, int x2, int y2)" << *this << std::endl;
    }

    Box::Box( const Box& other)
    : name_(other.name_), x1_(other.x1_), y1_(other.y1_), x2_(other.x2_), y2_(other.y2_)
    {
        //std::cerr << "Debug: Box::Box(const Box& other)" << "<\"" << name_ << "\"" << "[ "<< x1_  << " "<< y1_  << " "<< x2_  << " "<< y2_ << "]>" << std::endl;
        std::cerr << "Debug: Box::Box(const Box& other)" << *this << std::endl;
    }

    Box::~Box()
    {
        //std::cerr << "Debug: Box::~Box()" << "<\"" << name_ << "\"" << "[ "<< x1_  << " "<< y1_  << " "<< x2_  << " "<< y2_ << "]>" << std::endl;
        std::cerr << "Debug: Box::~Box()" << *this << std::endl;
    }


    bool Box::intersect( const Box& other) const
    {
        if ( isEmpty() or other.isEmpty()) return false;
        if ((x2_ <= other.x1_) or (x1_ <= other.x2_) or (y2_ <= other.y1_) or (y1_ <= other.y2_) ) return false;
        return true;
    }

    Box Box::getIntersection( const Box& other) const
    {
        if ( not intersect(other)) return Box();
        std::string new_name  = name_ + "." + other.name_;
        return Box( new_name, std::max(x1_, other.x1_), std::max(y1_, other.y1_), std::max(x2_, other.x2_), std::max(y2_, other.y2_));
    }

    Box& Box::inflate( long dxy)
    {
        x1_ -= dxy;
        y1_ -= dxy;
        x2_ += dxy;
        y2_ += dxy;

        return *this;
    }

    Box& Box::inflate(long dx, long dy)
    {
        x1_ -= dx;
        y1_ -= dy;
        x2_ += dx;
        y2_ += dy;

        return *this;
    }

    Box& Box::inflate(long dx1, long dy1, long dx2, long dy2)
    {
        x1_ -= dx1;
        y1_ -= dy1;
        x2_ += dx2;
        y2_ += dy2;

        return *this;
    }

    void Box::makeEmpty()
    {
        x1_ = 1;
        y1_ = 1;
        x2_ = -1;
        y2_ = -1;
    }

    void Box::print(std::ostream& os) const
    {
        os << "<\"" << name_ << "\"" << " " << x1_  << " "<< y1_  << " "<< x2_  << " "<< y2_ << ">" ;
    }

    std::ostream& operator<<(std::ostream& os, const Box& box)
    {
        box.print(os);
        return os;
    }
    // Question 4
    Box Box::operator&&(const Box& other) const 
    {
        return getIntersection(other);
    }

    // Question 5
    size_t Box::box_allocateds = 0; 
    size_t Box::getAllocateds()
    {
        return box_allocateds;
    }
}