
#ifndef NETLIST_CELLS_MODEL_H
#define NETLIST_CELLS_MODEL_H

#include <QAbstractTableModel>

namespace Netlist
{

    class Cell;

    // table toutes les Cells
    class CellsModel : public QAbstractTableModel
    {
      Q_OBJECT

    public:
                       CellsModel  (QObject* parent = nullptr);
              Cell*    getModel    (int row) const;
      virtual int      rowCount    (const QModelIndex& parent = QModelIndex()) const;
      virtual int      columnCount (const QModelIndex& parent = QModelIndex()) const;
      virtual QVariant data        (const QModelIndex& index, int role = Qt::DisplayRole) const;
      virtual QVariant headerData  (int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const;

    public slots:
              void     updateDatas ();
    };
}
#endif
