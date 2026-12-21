
#include "Term.h"
#include "Net.h"
#include "Cell.h"
#include "Instance.h"
#include "Node.h"

#include <string>



namespace Netlist {

    Term::Term( Cell* cell, const std::string& name, Direction direction)
    :owner_(cell), name_(name), direction_(direction), type_(External), net_(nullptr), node_(this)
    {
        cell -> add(this);
    }

    Term::Term( Instance* instance, const Term* modelTerm)
    :owner_(instance), name_(modelTerm-> getName()), direction_(modelTerm->getDirection()), type_(Internal), net_(nullptr), node_(this)
    {
        instance -> add(this);
    }

    Term::~Term() {
        setNet(nullptr);
        if(type_ == External)
        {
            getCell() -> remove(this);
        } else {
            getInstance() -> remove(this);
        }
    }

    std::string Term::toString(Type type){
        return (type == External)? "External":"Internal";
    }

    std::string Term::toString(Direction direction)
    {
        switch(direction) {
            case In:        return "In";        
            case Out:       return "Out";       
            case Inout:     return "Inout";     
            case Tristate:  return "Tristate";  
            case Transcv:   return "Transcv";   
            default:        return "Unknown";   
        }
    }

    Term::Direction Term::toDirection(std::string direction)
    {
        if(direction == "In")       return In;
        if(direction == "Out")      return Out;
        if(direction == "Inout")    return Inout;
        if(direction == "Tristate") return Tristate;
        if(direction == "Transcv")  return Transcv;
        if(direction == "Unknown")  return Unknown;

        return Unknown;
    }

    Cell* Term::getOwnerCell() const 
    {
        if (type_ == External)
            return getCell();
        
        return getInstance()->getCell();
    }


    void Term::setNet(Net* net)
    {
        if( net_ == net) return ;
        if( net_ != nullptr) net_->remove(&node_);
        net_ = net;
        if( net_ != nullptr) net_->add(&node_);
    }

    void Term::setNet(const std::string& name) 
    {
        setNet(getOwnerCell()-> getNet(name));
    }

    void Term::setPosition( const Point& point) {
        node_.setPosition(point);
    }

    void Term::setPosition( int x, int y) {
        node_.setPosition(x, y);
    }
}


