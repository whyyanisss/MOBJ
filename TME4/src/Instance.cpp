
#include "Instance.h"
#include "Term.h"
#include "Cell.h"

#include <string>
#include <vector>
#include <iostream>

namespace Netlist {

    Instance::Instance( Cell* owner, Cell* masterCell, const std::string& name )
    :owner_(owner), masterCell_(masterCell), name_(name)
    {
        std::vector<Term*> masterCellTerms = masterCell -> getTerms();
        for( size_t i = 0; i!= masterCellTerms.size(); ++i )
        {
            new Term(this, masterCellTerms.at(i) );
        }
        owner_ -> add(this);
    }

    Instance::~Instance()
    {
        while( not terms_.empty() )
        {
            delete terms_[0];
        }
        owner_ -> remove(this);
    }

    Term* Instance::getTerm(const std::string& name) const
    {
        for( size_t i = 0; i != terms_.size(); ++i) 
        {
            if(name == terms_.at(i) -> getName())
            {
                return terms_.at(i);
            }
        }
        return nullptr;
    }

    bool Instance::connect(const std::string& name, Net* net)
    {
        if(getTerm(name) != nullptr)
        {
            getTerm(name) -> setNet(net);
            return true;
        }
        return false;
    }

    void Instance::add(Term* term)
    {
        if(getTerm(term -> getName()) == nullptr) terms_.push_back(term);
        else    std::cerr << "Error Term already exist !" << std::endl;
    }

    void Instance::remove(Term* term)
    {
        for( size_t i = 0; i != terms_.size(); ++i) 
        {
            if(term == terms_.at(i)) 
            {
                std::swap(terms_.at(i), terms_.back() );
                terms_.pop_back();
                break;
            }
        }
    }

    //<instance name="xor2_1" mastercell="xor2" x="0" y="0"/>
    void Instance::toXml(std::ostream& stream) const
    {
        stream << indent << "<instance name=\"" << name_ << "\" mastercell=\"" << masterCell_ ->getName() << "\" x=\"" << position_.getX() << "\" y=\"" << position_.getY() << "\"/>\n";
    }

}
