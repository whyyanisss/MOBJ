#ifndef NETLIST_INSTANCES_WIDGET_H
#define NETLIST_INSTANCES_WIDGET_H

#include <QWidget>
#include "InstancesModel.h"

class QTableView;
class QPushButton;

namespace Netlist
{

    class Cell;
    class CellViewer;

    // Fenetre listant les instances de la Cell affichee.
    class InstancesWidget : public QWidget
    {
      Q_OBJECT

    private:
      CellViewer*     cellViewer_;
      InstancesModel* baseModel_;
      QTableView*     view_;
      QPushButton*    load_;

    public:
                  InstancesWidget (QWidget* parent = nullptr);
             void setCellViewer   (CellViewer* viewer);
             int  getSelectedRow  () const;
      inline void setCell         (Cell* cell) { baseModel_ -> setCell(cell); }

    public slots:
             void load            ();
    };
}
#endif
