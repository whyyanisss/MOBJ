
#include "Instance.h"
#include "Term.h"
#include "Cell.h"

#include <string>
#include <vector>

namespace Netlist {
    std::vector<Term*> V;
    Instance::Instance( Cell* owner, Cell* masterCell, std::string name )
    :owner_(owner), masterCell_(masterCell), name_(name)
    {}

    Instance::~Instance()
    {}

    const std:: string& Instance::getName() const 
    {
        return name_;
    }

    Cell* Instance::getCell() const 
    {
        return owner_;
    }

    Cell* Instance::getMasterCell() const 
    {
        return masterCell_;
    }

    const std::vector<Term*>& Instance::getTerms() const
    {
        return V;
    }

    Term* Instance::getTerm(const std::string& name) const
    {
        return nullptr;
    }

    bool Instance::connect(const std::string& name, Net*)
    {
        return false;
    }

    void Instance::add(Term* term)
    {}

    void Instance::remove(Term* term)
    {}

    void Instance::setPosition(const Point&)
    {}

    void Instance::setPosition(int x, int y)
    {}

    Point Instance::getPosition()
    {
        return Point();
    }
}
