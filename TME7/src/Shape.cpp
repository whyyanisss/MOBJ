#include "Shape.h"
#include "Cell.h"
#include "Term.h"
#include "XmlUtil.h"
#include <iostream>


namespace Netlist {

    Shape::Shape(Symbol* symbol) 
    :owner_(symbol) {
        owner_ -> add(this);
    };
    Shape::~Shape() 
    {
        owner_ -> remove(this);
    };

    Shape* Shape::fromXml ( Symbol* owner, xmlTextReaderPtr reader )
    {
    // Factory-like method.
        const xmlChar* boxTag     = xmlTextReaderConstString   ( reader, (const xmlChar*)"box"     );
        const xmlChar* ellipseTag = xmlTextReaderConstString   ( reader, (const xmlChar*)"ellipse" );
        const xmlChar* arcTag     = xmlTextReaderConstString   ( reader, (const xmlChar*)"arc"     );
        const xmlChar* lineTag    = xmlTextReaderConstString   ( reader, (const xmlChar*)"line"    );
        const xmlChar* termTag    = xmlTextReaderConstString   ( reader, (const xmlChar*)"term"    );
        const xmlChar* nodeName   = xmlTextReaderConstLocalName( reader );
        Shape*         shape      = NULL;

        if (boxTag     == nodeName) shape =     BoxShape::fromXml( owner, reader );
        if (ellipseTag == nodeName) shape = EllipseShape::fromXml( owner, reader );
        if (arcTag     == nodeName) shape =     ArcShape::fromXml( owner, reader );
        if (lineTag    == nodeName) shape =    LineShape::fromXml( owner, reader );
        if (termTag    == nodeName) shape =    TermShape::fromXml( owner, reader );

        if (shape == NULL)
        std::cerr << "[ERROR] Unknown or misplaced tag <" << nodeName << "> (line:"
            << xmlTextReaderGetParserLineNumber(reader) << ")." << std::endl;

        return shape;
    }

    BoxShape::BoxShape(Symbol* symbol, int x1, int y1, int x2, int y2)
    :Shape(symbol), box_(x1,y1,x2,y2)
    {}

    BoxShape::~BoxShape() 
    {};

    Box BoxShape::getBoundingBox() const
    {
        return box_;
    }

    //<box x1="20" y1="0" x2="100" y2="80"/>
    void BoxShape::toXml(std::ostream& stream) const 
    {
        stream << indent << "<box x1=\""<< box_.getX1() << "\" y1=\"" << box_.getY1() << "\" x2=\"" << box_.getX2() << "\" y2=\"" << box_.getY2() << "\"/>\n";
    }
        BoxShape* BoxShape::fromXml ( Symbol* symbol, xmlTextReaderPtr reader ) 
    {
        int x1 = 0;
        int y1 = 0;
        int x2 = 0;
        int y2 = 0;

        xmlGetIntAttribute( reader, "x1", x1 );
        xmlGetIntAttribute( reader, "y1", y1 );
        xmlGetIntAttribute( reader, "x2", x2 );
        xmlGetIntAttribute( reader, "y2", y2 );

        return new BoxShape ( symbol, x1, y1, x2, y2 );
    }



    EllipseShape::EllipseShape(Symbol* symbol, int x1, int y1, int x2, int y2)
    :Shape(symbol), box_(x1,y1,x2,y2)
    {}

    EllipseShape::~EllipseShape() 
    {};

    Box EllipseShape::getBoundingBox() const
    {
        return box_;
    }

    void EllipseShape::toXml(std::ostream& stream) const 
    {
        stream << indent << "<ellipse x1=\""<< box_.getX1() << "\" y1=\"" << box_.getY1() << "\" x2=\"" << box_.getX2() << "\" y2=\"" << box_.getY2() << "\"/>\n";
    }

    EllipseShape* EllipseShape::fromXml ( Symbol* symbol, xmlTextReaderPtr reader )
    {
        int x1 = 0;
        int y1 = 0;
        int x2 = 0;
        int y2 = 0;

        xmlGetIntAttribute( reader, "x1", x1 );
        xmlGetIntAttribute( reader, "y1", y1 );
        xmlGetIntAttribute( reader, "x2", x2 );
        xmlGetIntAttribute( reader, "y2", y2 );

        return new EllipseShape ( symbol, x1, y1, x2, y2 );
    }


    ArcShape::ArcShape(Symbol* symbol, int x1, int y1, int x2, int y2, int start, int span)
    :Shape(symbol), box_(x1,y1,x2,y2), start_(start), span_(span)
    {}

    ArcShape::~ArcShape() 
    {};

    Box ArcShape::getBoundingBox() const
    {
        return box_;
    }

    void ArcShape::toXml(std::ostream& stream) const 
    {
        stream << indent << "<arc x1=\""<< box_.getX1() << "\" y1=\"" << box_.getY1() << "\" x2=\"" << box_.getX2() << "\" y2=\"" << box_.getY2() 
        << "\" start=\"" << start_ << "\" span=\"" << span_ << "\"/>\n";
    }

    ArcShape* ArcShape::fromXml ( Symbol* symbol, xmlTextReaderPtr reader )
    {
        int x1    = 0;
        int y1    = 0;
        int x2    = 0;
        int y2    = 0;
        int start = 0;
        int span  = 0;

        xmlGetIntAttribute( reader, "x1"   , x1 );
        xmlGetIntAttribute( reader, "y1"   , y1 );
        xmlGetIntAttribute( reader, "x2"   , x2 );
        xmlGetIntAttribute( reader, "y2"   , y2 );
        xmlGetIntAttribute( reader, "start", start );
        xmlGetIntAttribute( reader, "span" , span );

        return new ArcShape ( symbol, x1, y1, x2, y2, start, span );
    }


    LineShape::LineShape(Symbol* symbol, int x1, int y1, int x2, int y2)
    :Shape(symbol), x1_(x1), y1_(y1), x2_(x2), y2_(y2)
    {}

    LineShape::~LineShape() 
    {};

    Box LineShape::getBoundingBox() const
    {
        return Box(x1_,y1_,x2_,y2_);
    }

    void LineShape::toXml(std::ostream& stream) const 
    {
        stream << indent << "<line x1=\""<< x1_ << "\" y1=\"" << y1_ << "\" x2=\"" << x2_ << "\" y2=\"" << y2_ << "\"/>\n";
    }

    LineShape* LineShape::fromXml ( Symbol* symbol, xmlTextReaderPtr reader ) 
    {
        int x1 = 0;
        int y1 = 0;
        int x2 = 0;
        int y2 = 0;

        xmlGetIntAttribute( reader, "x1", x1 );
        xmlGetIntAttribute( reader, "y1", y1 );
        xmlGetIntAttribute( reader, "x2", x2 );
        xmlGetIntAttribute( reader, "y2", y2 );

        return new LineShape ( symbol, x1, y1, x2, y2 );
    }

    TermShape::TermShape(Symbol* symbol , std::string name, int x1, int y1, NameAlign align )
    :Shape(symbol), term_(symbol-> getCell()->getTerm(name)), x1_(x1), y1_(y1), align_(align)
    {}

    TermShape::~TermShape()
    {}

    Box TermShape::getBoundingBox() const
    {
        return Box(x1_,y1_,x1_,y1_);
    }

    // <term name="i0" x1="-20" y1="10" align="top_left"/>
    void TermShape::toXml(std::ostream& stream) const
    {
        stream << indent << "<term name=\"" << term_ -> getName() << "\" x1=\""<< x1_ << "\" y1=\"" << y1_ << "\" align=\"" << align_ << "\"/>\n" ;
    }

    TermShape* TermShape::fromXml ( Symbol* owner, xmlTextReaderPtr reader ) 
    {
        int x1 = 0;
        int y1 = 0;

        std::string termName  = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"name"  ) );
        std::string termAlign = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"align" ) );

        if (termName.empty()) {
        std::cerr << "[ERROR] \"name\" attribute missing in <Term> tag (line:"
            << xmlTextReaderGetParserLineNumber(reader) << ")." << std::endl;
        return NULL;
        }

        NameAlign align = TopLeft;
        if      (termAlign == "top_left"    ) align = TopLeft;
        else if (termAlign == "top_right"   ) align = TopRight;
        else if (termAlign == "bottom_right") align = BottomRight;
        else if (termAlign == "bottom_left" ) align = BottomLeft;

        xmlGetIntAttribute( reader, "x1", x1 );
        xmlGetIntAttribute( reader, "y1", y1 );

        return new TermShape ( owner, termName, x1, y1, align );
    }


    std::ostream& operator<< ( std::ostream& stream, TermShape::NameAlign align )
    {
        switch ( align ) {
        case TermShape::TopLeft:     stream << "top_left"; break;
        case TermShape::TopRight:    stream << "top_right"; break;
        case TermShape::BottomLeft:  stream << "bottom_left"; break;
        case TermShape::BottomRight: stream << "bottom_right"; break;
        }
        return stream;
    }

}