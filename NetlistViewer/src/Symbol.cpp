#include "Symbol.h"
#include "Shape.h"
#include "Cell.h"
#include "Term.h"
#include "XmlUtil.h"
#include <iostream>

namespace Netlist {

    Symbol::Symbol(Cell* cell)
    :owner_(cell)
    {}

    Symbol::~Symbol()
    {
        while (not shapes_.empty())
        {
            delete shapes_.at(0);
        }
    }

    Cell* Symbol::getCell() const
    {
        return owner_;
    }

    void Symbol::add(Shape* shape)
    {
        if(shape != nullptr) shapes_.push_back(shape);
    }

    void Symbol::remove(Shape* shape)
    {
        for(size_t i =0; i != shapes_.size(); ++i)
        {
            if( shapes_.at(i) == shape)
            {
                shapes_.erase(shapes_.begin()+i);
                break;
            }
        }
    }

    Box Symbol::getBoundingBox() const
    {
        Box Container = Box();
        for( size_t i=0; i != shapes_.size(); ++i)
        {
            Box ShapeBox = shapes_.at(i) -> getBoundingBox();
            Container.merge(ShapeBox);
        }
        return Container;
    }

    TermShape* Symbol::getTermShape(Term* term) const
    {
        for( size_t i=0; i != shapes_.size(); ++i)
        {
            TermShape* termshape = dynamic_cast<TermShape*>(shapes_.at(i)) ;
            if ( termshape != nullptr)
            {
                if (termshape -> getTerm() == term ) return termshape;
            }
        }  
        return nullptr;
    }

    Point Symbol::getTermPosition(Term* term) const
    {
        if( getTermShape(term) != nullptr) 
            return Point(getTermShape(term) ->getX1(), getTermShape(term) ->getY1());
        return Point();
    }

    void Symbol::toXml(std::ostream& stream) const 
        {
        stream << indent++ << "<symbol>\n" ;
        for(size_t i = 0; i != shapes_.size(); ++i)
        {
            if(shapes_.at(i) != nullptr)
            {
                shapes_.at(i) -> toXml(stream);
            }
        }
        stream << --indent << "</symbol>\n";
    }

    Symbol* Symbol::fromXml ( Cell* cell, xmlTextReaderPtr reader )
    {
        const xmlChar* symbolTag = xmlTextReaderConstString( reader, (const xmlChar*)"symbol" );
        Symbol*        symbol    = cell->getSymbol();

        while ( true ) {
            int status = xmlTextReaderRead( reader );
            if (status != 1) {
                std::cerr << "[ERROR] Symbol::fromXml(): Unexpected termination of the XML parser." << std::endl;
                return NULL;
            }

            switch ( xmlTextReaderNodeType(reader) ) {
                case XML_READER_TYPE_COMMENT:
                case XML_READER_TYPE_WHITESPACE:
                case XML_READER_TYPE_SIGNIFICANT_WHITESPACE:
                    continue;
            }

            const xmlChar* nodeName = xmlTextReaderConstLocalName( reader );

            if (    (nodeName == symbolTag)
                and (xmlTextReaderNodeType(reader) == XML_READER_TYPE_END_ELEMENT) )
                return symbol;

            if (Shape::fromXml( symbol, reader )) continue;

            std::cerr << "[ERROR] Symbol::fromXml(): Unknown or misplaced tag <" << nodeName << "> (line:"
                      << xmlTextReaderGetParserLineNumber(reader) << ")." << std::endl;
            return NULL;
        }
    }
}