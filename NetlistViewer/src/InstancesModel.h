#ifndef NETLIST_INSTANCES_MODEL_H
#define NETLIST_INSTANCES_MODEL_H

#include <QAbstractTableModel>

namespace Netlist
{

    class Cell;

    // Donne a la table le nom de chaque instance et celui de son modele.
    class InstancesModel : public QAbstractTableModel
    {
      Q_OBJECT

    private:
      Cell* cell_;

    public:
                       InstancesModel (QObject* parent = nullptr);
              void     setCell        (Cell* cell);
              Cell*    getModel       (int row) const;
      virtual int      rowCount       (const QModelIndex& parent = QModelIndex()) const;
      virtual int      columnCount    (const QModelIndex& parent = QModelIndex()) const;
      virtual QVariant data           (const QModelIndex& index, int role = Qt::DisplayRole) const;
      virtual QVariant headerData     (int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const;
    };
}
#endif
