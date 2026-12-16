
#include "Net.h"
#include "Cell.h"
#include "Term.h"
#include "Node.h"

#include <vector>
#include <string>

namespace Netlist {

    Cell* Net::getCell() const
    {}

    const std::string& Net::getName() const
    {}

    unsigned int Net::getId() const
    {}

    Term::Type Net::getType() const
    {}
    
    const std::vector<Node*>& Net::getNodes() const
    {}

    size_t Net::getFreeNodeId() const
    {}

    void Net::add(Node* node) 
    {}

    bool Net::remove(Node* node)
    {}

}