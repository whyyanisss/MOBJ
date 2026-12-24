#ifndef NETLIST_INSTANCE_H
#define NETLIST_INSTANCE_H

#include "Point.h"
#include <string>
#include <vector>
#include <iosfwd>

namespace Netlist
{

    class Cell;
    class Term;
    class Net;

    class Instance
    {

    private:
      Cell*               owner_;
      Cell*               masterCell_;
      std::string         name_;
      std::vector<Term*>  terms_;
      Point               position_;

    public: 
                                        Instance          (Cell *owner, Cell *masterCell, const std::string& name);
                                       ~Instance          ();
      inline const std::string&         getName           () const { return name_; };
      inline       Cell*                getCell           () const { return owner_; };
      inline       Cell*                getMasterCell     () const { return masterCell_;};
      inline const std::vector<Term *>& getTerms          () const { return terms_;};
                   Term*                getTerm           (const std::string&) const;
                   bool                 connect           (const std::string&, Net *);
                   void                 add               (Term *);
                   void                 remove            (Term *);
      inline       void                 setPosition       (const Point& point) { position_ = point; };
      inline       void                 setPosition       (int x, int y) { position_ = Point(x,y); };
      inline       Point                getPosition       () const {return position_;};
                   void                 toXml             (std::ostream&) const;
                   Instance*            Instance::fromXml ( Cell* cell, xmlTextReaderPtr reader );
    };
}
#endif