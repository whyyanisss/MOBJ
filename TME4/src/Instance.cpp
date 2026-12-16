
#include "Instance.h"
#include "Term.h"
#include "Cell.h"

#include <string>
#include <vector>

namespace Netlist {

    Instance::Instance( Cell* owner, Cell* masterCell, std::string name )
    :owner_(owner), masterCell_(masterCell), name_(name)
    {}

    Instance::~Instance()
    {}

    std:: string Instance::getName() const 
    {}

    Cell* Instance::getCell() const 
    {}

    Cell* Instance::getMasterCell() const 
    {}

    const std::vector<Term*>& Instance::getTerms() const
    {}

    Term* Instance::getTerm(std::string name) const
    {}

    bool Instance::connect(std::string name, Net*)
    {}

    void Instance::add(Term* term)
    {}

    void Instance::remove(Term* term)
    {}

    void Instance::setPosition(const Point&)
    {}

    void Instance::setPosition(int x, int y)
    {}
}
