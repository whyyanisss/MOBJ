
#include "Net.h"
#include "Cell.h"
#include "Term.h"
#include "Node.h"

#include <vector>
#include <string>


namespace Netlist {
    
    Net::Net(Cell* cell, const std::string& name, Term::Type type)
    :owner_(cell), name_(name), id_(cell-> newNetId()), type_(type)
    {
        cell -> add(this);
    }
    Net::~Net()
    {
        for( size_t i = 0 ; i != nodes_.size() ; ++i )
        {   
            Node* currentNode = nodes_.at(i);
            if( currentNode != nullptr) 
            {
                currentNode -> getTerm() -> setNet(nullptr); 
            }
        }
        owner_ -> remove(this);
    }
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
        return nodes_;
    }

    size_t Net::getFreeNodeId() const
    {
        for( size_t i = 0; i != nodes_.size(); ++i)
            if( nodes_.at(i) == nullptr)
                return i;
        return nodes_.size();
    }

    void Net::add(Node* node) 
    {
        size_t nodeId = node-> getId() ;
        
        if(node == nullptr) return;
        size_t FreeNodeId = getFreeNodeId();
        if(nodeId == Node::noid) 
        {
            node -> setId(FreeNodeId);
        } else {
            nodes_.at(nodeId) = node ;
        }

        if( FreeNodeId == nodes_.size()) nodes_.push_back(node);
        else  nodes_.at(FreeNodeId) = node;

        if( nodeId >= nodes_.size()) nodes_.resize(nodeId +1);
    }

    bool Net::remove(Node* node)
    {
        for( size_t i = 0; i!= nodes_.size(); ++i)
        {
            if( nodes_.at(i) == node )
            {
                nodes_.at(i) = nullptr ;
                node ->setId(Node::noid);
                return true;            
            }
        }
        return false;
    }

}