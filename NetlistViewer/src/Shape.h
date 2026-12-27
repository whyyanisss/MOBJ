
#ifndef NETLIST_SHAPE_H
#define NETLIST_SHAPE_H

#include <iostream>
#include "Box.h"
#include "Symbol.h"

namespace Netlist {
    class Symbol;
    class Box;
    class Shape {


        protected : 
            Symbol* owner_;
        
        public :
                         Shape          (Symbol* symbol);
          virtual       ~Shape          ();
          virtual Box    getBoundingBox () const = 0;
          virtual void   toXml          (std::ostream&) const =0;
          static  Shape* fromXml        ( Symbol* owner, xmlTextReaderPtr reader );

    };

    class BoxShape : public Shape {
        private :
            Box box_;

        public :
                           BoxShape       (Symbol*, int x1, int y1, int x2, int y2);
                          ~BoxShape       ();
                 Box       getBoundingBox () const ;
                 void      toXml          (std::ostream&) const ;
          static BoxShape* fromXml        (Symbol* symbol, xmlTextReaderPtr reader ) ;
    } ;


    class EllipseShape : public Shape {
        private :
            Box box_;

        public :
                               EllipseShape   (Symbol*, int x1, int y1, int x2, int y2);
                              ~EllipseShape   ();
                 Box           getBoundingBox () const ;
                 void          toXml          (std::ostream&) const ;
          static EllipseShape* fromXml        (Symbol* symbol, xmlTextReaderPtr reader ) ;
    } ;

    class ArcShape : public Shape {
        private :
          Box  box_;
          int  start_;
          int  span_;

        public :
                           ArcShape       (Symbol*, int x1, int y1, int x2, int y2, int start, int span);
                          ~ArcShape       ();
          inline int       getStart       () const { return start_; }
          inline int       getSpan        () const { return span_; }
                 Box       getBoundingBox () const ;
                 void      toXml          (std::ostream&) const ;
          static ArcShape* fromXml        (Symbol* symbol, xmlTextReaderPtr reader ) ;
    } ;

    class LineShape : public Shape {
        private :
          int  x1_;
          int  y1_;
          int  x2_;
          int  y2_;

        public :
                            LineShape      (Symbol*, int x1, int y1, int x2, int y2);
                           ~LineShape      ();
          inline int        getX1          () const { return x1_; }
          inline int        getY1          () const { return y1_; }
          inline int        getX2          () const { return x2_; }
          inline int        getY2          () const { return y2_; }
                 Box        getBoundingBox () const ;
                 void       toXml          (std::ostream&) const ;
          static LineShape* fromXml        (Symbol* symbol, xmlTextReaderPtr reader ) ;
    } ;

    class TermShape : public Shape{
        public : 
            enum NameAlign { TopLeft=1, TopRight =2, BottomLeft = 3, BottomRight = 4};

                            TermShape      (Symbol* , std::string name, int x1_, int y1_, NameAlign align );
                           ~TermShape      ();
          inline Term*      getTerm        () const { return term_; };
          inline int        getX1          () const { return x1_;}
          inline int        getY1          () const { return y1_;}
          inline NameAlign  getAlign       () const { return align_; }
                 Box        getBoundingBox () const ;
                 void       toXml          (std::ostream&) const ;
          static TermShape* fromXml        (Symbol* symbol, xmlTextReaderPtr reader ) ;

        private : 
          Term*      term_;
          int        x1_;
          int        y1_;
          NameAlign  align_;

    };

  std::ostream& operator<<     ( std::ostream& stream, TermShape::NameAlign align );

}

#endif