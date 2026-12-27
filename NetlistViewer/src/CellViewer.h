#ifndef NETLIST_CELL_VIEWER_H
#define NETLIST_CELL_VIEWER_H

#include <QMainWindow>

namespace Netlist
{

    class Cell;
    class CellWidget;
    class CellsLib;
    class InstancesWidget;
    class SaveCellDialog;

    class CellViewer : public QMainWindow
    {
      Q_OBJECT

    private:
      CellWidget*      cellWidget_;
      CellsLib*        cellsLib_;
      InstancesWidget* instancesWidget_;
      SaveCellDialog*  saveCellDialog_;

    public:
                        CellViewer          (QWidget* parent = nullptr);
      virtual          ~CellViewer          ();
              Cell*     getCell             () const;
      inline  CellsLib* getCellsLib         () { return cellsLib_; }

    signals:
              void      cellLoaded          ();

    public slots:
              void      setCell             (Cell* cell);
              void      saveCell            ();
              void      openCell            ();
              void      showCellsLib        ();
              void      showInstancesWidget ();
    };
}
#endif
