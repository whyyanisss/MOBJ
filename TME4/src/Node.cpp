// -*- explicit-buffer-name: "Node.cpp<M1-MOBJ/4-5>" -*-

#include  <limits>
#include  "Node.h"
#include  "Term.h"
#include  "Net.h"
#include  "Instance.h"
#include  "Cell.h"

namespace Netlist {

  using namespace std;


  const size_t  Node::noid = numeric_limits<size_t>::max();


  Node::Node ( Term* term, size_t id  )
    : id_      (id)
    , term_    (term)
    , position_()
  { }


  Node::~Node ()
  {
    if (getNet()) getNet()->remove( this );
  }


  Net* Node::getNet () const { return term_->getNet(); }


// Node::toXml() à écrire ici.
//Term de la Cell : <node term="a" id="0" x="0" y="0"/>
//Term d'une Instance : <node term="i0" instance="xor2_1" id="1" x="0" y="0"/>
  void Node::toXml(std::ostream& stream) const 
  {
    stream << indent << "<node term=\"" << term_ ->getName() << "\" ";
    if(term_ -> getInstance() != nullptr) stream << "instance=\"" << term_ -> getInstance() -> getName() << "\" ";
    stream << "id=\"" << id_ << "\" x=\"" << position_.getX() << "\" y=\"" << position_.getY() << "\"/>\n";
  }

}  // Netlist namespace.
