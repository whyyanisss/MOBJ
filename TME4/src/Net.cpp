
#include "Net.h"
#include "Cell.h"
#include "Term.h"
#include "Node.h"

#include <vector>
#include <string>


namespace Netlist {
    std::vector<Node*> V2;
    Cell* Net::getCell() const
    { 
        return owner_;
    }

    const std::string& Net::getName() const
    { 
        return name_; 
    }

    unsigned int Net::getId() const
    { 
        return id_;
    }

    Term::Type Net::getType() const
    {
        return type_;
    }
    
    const std::vector<Node*>& Net::getNodes() const
    {
        return V2;
    }

    size_t Net::getFreeNodeId() const
    {
        return 0;
    }

    void Net::add(Node* node) 
    {}

    bool Net::remove(Node* node)
    {
        return false;
    }

}