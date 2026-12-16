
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
                        Term        (Cell*, std::string name, Direction);
                        Term        (Instance*, const Term* modelTerm);
            bool        isExternal  () const;
            bool        isInternal  () const;
            std::string getName     () const;
      const Node*       getNode     () const;    // { return &node_ ;}

            Net*        getNet      () const;
            Cell*       getCell     () const; 
            Instance*   getInstance ();   
            void        setNet      (Net*);
};
}
#endif