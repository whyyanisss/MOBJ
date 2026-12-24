
#ifndef NETLIST_NET_H
#define NETLIST_NET_H

#include "Term.h"
#include <string>
#include <vector>
#include <iosfwd>

namespace Netlist {

      class Cell;
      class Node;

      class Net {

      private : 
        Cell*               owner_;
        std::string         name_;
        unsigned int        id_;
        Term::Type          type_;
        std::vector<Node*>  nodes_;

      public : 
                                         Net           (Cell*, const std::string&, Term::Type);
                                        ~Net           ();
        inline       Cell*               getCell       () const { return owner_; };
        inline const std::string&        getName       () const { return name_; };
        inline       unsigned int        getId         () const { return id_; };
        inline       Term::Type          getType       () const { return type_; };
        const        std::vector<Node*>& getNodes      () const { return nodes_; };
                     size_t              getFreeNodeId () const;
                     void                add           ( Node* );
                     bool                remove        ( Node* );
                     void                toXml         (std::ostream&) const;
                     Net*                Net::fromXml  ( Cell* cell, xmlTextReaderPtr reader );
      };
}
#endif