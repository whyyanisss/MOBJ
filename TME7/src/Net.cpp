
#include "Net.h"
#include "Cell.h"
#include "Term.h"
#include "Node.h"
#include "Line.h"

#include <vector>
#include <string>

#include  "XmlUtil.h"
#include <iostream>

using namespace std;

namespace Netlist {
    
    Net::Net(Cell* cell, const std::string& name, Term::Type type)
    :owner_(cell), name_(name), id_(cell-> newNetId()), type_(type)
    {
        cell -> add(this);
    }
    Net::~Net()
    {
        while(not lines_.empty())
        {
            delete lines_.at(0);
        }
        for( size_t i = 0 ; i != nodes_.size() ; ++i )
        {   
            Node* currentNode = nodes_.at(i);
            NodeTerm* nodeTerm = dynamic_cast<NodeTerm*>(currentNode);
            if( nodeTerm != nullptr) 
            {
                nodeTerm -> getTerm() -> setNet(nullptr); 
            } else {
                delete currentNode;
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
        stream << indent++ << "<net name=\"" << name_ << "\" type=\"" << Term::toString(type_) << "\">\n" ;
        for(size_t i = 0; i != nodes_.size(); ++i)
        {
            if(nodes_.at(i) != nullptr)
            {
                nodes_.at(i) -> toXml(stream);
            }
        }
        for(size_t i = 0; i != lines_.size(); ++i)
        {
            if(lines_.at(i) != nullptr)
            {
                lines_.at(i) -> toXml(stream);
            }
        }
        stream << --indent << "</net>\n";
    }

    Net* Net::fromXml ( Cell* cell, xmlTextReaderPtr reader )
    {
        const xmlChar* netTag   = xmlTextReaderConstString   ( reader, (const xmlChar*)"net" );
        const xmlChar* nodeName = xmlTextReaderConstLocalName( reader );
        Net*           net      = NULL;

        if (netTag == nodeName) {
        string netName = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"name" ) );
        string netType = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"type" ) );

        if (netName.empty() or netType.empty()) {
            cerr << "[ERROR] \"name\" or \"type\" attribute missing in <net> tag (line:"
                << xmlTextReaderGetParserLineNumber(reader) << ")." << endl;
            return NULL;
        }

        net = new Net ( cell, netName, Term::toType(netType) );

        while ( true ) {
            int status = xmlTextReaderRead(reader);
            if (status != 1) {
            if (status != 0) {
                cerr << "[ERROR] Net::fromXml(): Unexpected termination of the XML parser." << endl;
            }
            break;
            }
            
            switch ( xmlTextReaderNodeType(reader) ) {
            case XML_READER_TYPE_COMMENT:
            case XML_READER_TYPE_WHITESPACE:
            case XML_READER_TYPE_SIGNIFICANT_WHITESPACE:
                continue;
            }
            
            const xmlChar* nodeName = xmlTextReaderConstLocalName     ( reader );

            if (nodeName == netTag) {
            if (xmlTextReaderNodeType(reader) != XML_READER_TYPE_END_ELEMENT) {
                cerr << "[ERROR] No closing </net> tag (line:"
                    << xmlTextReaderGetParserLineNumber(reader) << ")." << endl;
            }
            break;
            }

            if (Node::fromXml(net,reader)) continue;
            if (Line::fromXml(net,reader)) continue;  // TME7

            cerr << "[ERROR] Net::fromXml(): Unknown or misplaced tag <" << nodeName << "> (line:"
                << xmlTextReaderGetParserLineNumber(reader) << ")." << endl;
            return net;
        }
        } else
        cerr << "[ERROR] Net::fromXml(): Unknown or misplaced tag <" << nodeName << "> (line:"
            << xmlTextReaderGetParserLineNumber(reader) << ")." << endl;

        return net;
    }

    void  Net::add ( Line* line )
    { if (line) lines_.push_back( line ); }

    bool  Net::remove ( Line* line )
    {
        if (line) {
            for ( vector<Line*>::iterator il = lines_.begin()
                ; il != lines_.end() ; ++il ) {
            if (*il == line) {
                lines_.erase( il );
                return true;
            }
            }
        }
        return false;
    }

    Node* Net::getNode (unsigned int id)
    {
        if(id >= nodes_.size()) 
            return nullptr;
        else
            return nodes_.at(id);
    };
}