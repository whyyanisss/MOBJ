#ifndef NETLIST_CELLS_LIB_H
#define NETLIST_CELLS_LIB_H

#include <QWidget>
#include "CellsModel.h"

class QTableView;
class QPushButton;

namespace Netlist
{

    class Cell;
    class CellViewer;

    // Fenetre listant toutes les Cells.
    class CellsLib : public QWidget
    {
      Q_OBJECT

    private:
      CellViewer*  cellViewer_;
      CellsModel*  baseModel_;
      QTableView*  view_;
      QPushButton* load_;

    public:
                         CellsLib       (QWidget* parent = nullptr);
             void        setCellViewer  (CellViewer* viewer);
             int         getSelectedRow () const;
      inline CellsModel* getBaseModel   () { return baseModel_; }

    public slots:
             void        load           ();
    };
}
#endif
