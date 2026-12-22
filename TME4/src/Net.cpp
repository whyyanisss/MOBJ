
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

    size_t Net::getFreeNodeId() const
    {
        for( size_t i = 0; i != nodes_.size(); ++i)
            if( nodes_.at(i) == nullptr)
                return i;
        return nodes_.size();
    }

    void Net::add(Node* node) 
    {
        if(node == nullptr) return;
        size_t FreeNodeId = getFreeNodeId();
        if(node-> getId() == Node::noid) node -> setId(FreeNodeId);

        if( node-> getId() >= nodes_.size()) nodes_.resize(node-> getId() +1);

        nodes_.at(node-> getId()) = node;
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

    void Net::toXml(std::ostream& stream) const 
    {
        stream << indent << "<net name=\"" << name_ << "\" type=\"" << Term::toString(type_) << "\">\n" ;
        stream << indent++;
        for(size_t i = 0; i != nodes_.size(); ++i)
        {
            if(nodes_.at(i) != nullptr)
            {
                nodes_.at(i) -> toXml(stream);
            }
        }
        stream << --indent;
    }

}