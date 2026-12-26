
#include "Term.h"
#include "Net.h"
#include "Cell.h"
#include "Instance.h"
#include "Node.h"

#include <string>

#include  "XmlUtil.h"
#include <iostream>

using namespace std;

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

    //<term name="i0" direction="In"/>
    //<term name="cout" direction="Out" x="300" y="230"/>
    void  Term::toXml ( std::ostream& stream ) const
    {
        stream << indent   << "<term name=\"" << name_ << "\" direction=\"" << toString(direction_) <<"\" x= \"" << getPosition().getX() << "\" y=\"" << getPosition().getY() << "\"/>\n";
    }

    
    Term* Term::fromXml ( Cell* cell, xmlTextReaderPtr reader )
    {
        const xmlChar* termTag  = xmlTextReaderConstString        ( reader, (const xmlChar*)"term" );
        const xmlChar* nodeName = xmlTextReaderConstLocalName     ( reader );

        if (termTag == nodeName) {
        string termName = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"name"      ) );
        string  dirName = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"direction" ) );

        if (termName.empty()) {
            cerr << "[ERROR] \"name\" attribute missing in <Term> tag (line:"
                << xmlTextReaderGetParserLineNumber(reader) << ")." << endl;
            return NULL;
        }
        if (dirName.empty()) {
            cerr << "[WARNING] Missing \"direction\" attribute on <" << termName << "> of Cell <"
                << cell->getName() << ">." << endl;
            dirName = "In";
        }

        Term* term = new Term ( cell, termName, toDirection(dirName) );

        int x = 0;
        int y = 0;
        if (   xmlGetIntAttribute( reader, "x", x )
            and xmlGetIntAttribute( reader, "y", y )) {
            term->setPosition( x, y );
        }

        return term;
        }

        cerr << "[ERROR] Unknown or misplaced tag <" << nodeName << "> (line:"
            << xmlTextReaderGetParserLineNumber(reader) << ")." << endl;
        return NULL;
    }


}


