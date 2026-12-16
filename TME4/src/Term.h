
#ifndef NETLIST_TERM_H
#define NETLIST_TERM_H

#include <string>
#include "Node.h"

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
      Node         node_;

    public : 

                                Term         ( Cell*    , const std::string& name, Direction );
                                Term         ( Instance*, const Term* modelTerm );
                               ~Term         ();
      static       std::string  toString     ( Type );
      static       std::string  toString     ( Direction );
      static       Direction    toDirection  ( std::string );

      inline       bool         isInternal   () const { return (type_ == Internal); };
      inline       bool         isExternal   () const { return (type_ == External); };  

      inline const std::string& getName      () const { return name_; };
      inline       Node*        getNode      () { return &node_; };
      inline       Net*         getNet       () const { return net_; };
      inline       Cell*        getCell      () const;
                   Cell*        getOwnerCell () const;
      inline       Instance*    getInstance  () const;
      inline       Direction    getDirection () const;
      inline       Point        getPosition  () const;
      inline       Type         getType      () const;

                   void         setNet       ( Net* );
                   void         setNet       ( const std::string& );
      inline       void         setDirection ( Direction );
                   void         setPosition  ( const Point& );
                   void         setPosition  ( int x, int y );
};
}
#endif