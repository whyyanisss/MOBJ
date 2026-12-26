
#ifndef NETLIST_TERM_H
#define NETLIST_TERM_H

#include <string>
#include "Node.h"
#include <iosfwd>

namespace Netlist {


  class Net;
  class Cell;
  class Instance;

  class Term 
  {
      public : 
                  enum Type      { Internal=1, External=2 };
                  enum Direction { In=1, Out=2, Inout=3, Tristate=4, Transcv=5, Unknown=6 };

      private : 
        void*        owner_;
        std::string  name_;
        Direction    direction_;
        Type         type_;
        Net*         net_;
        Node         nodeTerm;

      public : 

                                   Term         ( Cell*    , const std::string& name, Direction );
                                   Term         ( Instance*, const Term* modelTerm );
                                  ~Term         ();
        inline static std::string  toString     ( Type type ) {return (type == External)? "External":"Internal";};
        static        std::string  toString     ( Direction );
        static        Direction    toDirection  ( std::string );

        inline        bool         isInternal   () const { return (type_ == Internal); };
        inline        bool         isExternal   () const { return (type_ == External); };  

        inline const  std::string& getName      () const { return name_; };
        inline        NodeTerm*        getNode      () { return &node_; };
        inline        Net*         getNet       () const { return net_; };
        inline        Cell*        getCell      () const { return (type_ == External) ?  static_cast<Cell*>(owner_) : nullptr; };
                      Cell*        getOwnerCell () const ; 
        inline        Instance*    getInstance  () const { return ( type_ == Internal) ?  static_cast<Instance*>(owner_) : nullptr; };
        inline        Direction    getDirection () const { return direction_; };
        inline        Point        getPosition  () const { return node_.getPosition(); };
        inline        Type         getType      () const { return type_; };

                      void         setNet       ( Net* );
                      void         setNet       ( const std::string& );
        inline        void         setDirection ( Direction direction ) { direction_ = direction; };
        inline        void         setPosition  ( const Point& point) { node_.setPosition(point);};
        inline        void         setPosition  ( int x, int y ) { node_.setPosition(x, y);};
                      void         toXml        (std::ostream&) const;
        static        Term*        fromXml      ( Cell* cell, xmlTextReaderPtr reader );
        inline        Type         tpType       (const std::string& text) { return (text == "External")? External : Internal ;}  ;     
  };
}
#endif