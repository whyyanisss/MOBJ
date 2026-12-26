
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
                        ~Shape          ();
          virtual Box    getBoundingBox () const = 0;
          virtual void   toXml          (std::ostream&) const =0;
                  Shape* fromXml        ( Symbol* owner, xmlTextReaderPtr reader );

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
}

#endif