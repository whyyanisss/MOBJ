#include "CellsModel.h"
#include "Cell.h"


namespace Netlist {

    CellsModel::CellsModel(QObject* parent)
    :QAbstractTableModel(parent)
    {}

    void CellsModel::updateDatas()
    {
        emit layoutChanged();
    }

    Cell* CellsModel::getModel(int row) const
    {
        if(row < 0 or row >= rowCount()) return nullptr;
        return Cell::getAllCells().at(row);
    }

    int CellsModel::rowCount(const QModelIndex&) const
    {
        return (int)Cell::getAllCells().size();
    }

    int CellsModel::columnCount(const QModelIndex&) const
    {
        return 1;
    }

    QVariant CellsModel::data(const QModelIndex& index, int role) const
    {
        if(not index.isValid() or role != Qt::DisplayRole) return QVariant();
        return QString::fromStdString(Cell::getAllCells().at(index.row()) -> getName());
    }

    QVariant CellsModel::headerData(int section, Qt::Orientation orientation, int role) const
    {
        if(role != Qt::DisplayRole or orientation != Qt::Horizontal) return QVariant();
        return (section == 0) ? QVariant("Cell") : QVariant();
    }

}
