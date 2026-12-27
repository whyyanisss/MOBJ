#include <QApplication>
#include "Cell.h"
#include "CellViewer.h"

using namespace Netlist;


int main ( int argc, char* argv[] )
{
  // Doit exister avant le premier widget.
  QApplication app ( argc, argv );

  // Une Cell se charge apres les Cell qu'elle contient.
  Cell::load( "vdd" );
  Cell::load( "gnd" );
  Cell::load( "TransistorN" );
  Cell::load( "TransistorP" );
  Cell::load( "and2" );
  Cell::load( "or2" );
  Cell::load( "xor2" );
  Cell* halfadder = Cell::load( "halfadder" );

  CellViewer viewer;
  viewer.setCell( halfadder );
  viewer.show();

  return app.exec();
}
