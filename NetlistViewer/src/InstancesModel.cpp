#include "InstancesModel.h"
#include "Cell.h"
#include "Instance.h"


namespace Netlist {

    InstancesModel::InstancesModel(QObject* parent)
    :QAbstractTableModel(parent), cell_(nullptr)
    {}

    void InstancesModel::setCell(Cell* cell)
    {
        emit layoutAboutToBeChanged();
        cell_ = cell;
        emit layoutChanged();            // La vue relit tout.
    }

    Cell* InstancesModel::getModel(int row) const
    {
        if(row < 0 or row >= rowCount()) return nullptr;
        return cell_ -> getInstances().at(row) -> getMasterCell();
    }

    int InstancesModel::rowCount(const QModelIndex&) const
    {
        return (cell_ == nullptr) ? 0 : (int)cell_ -> getInstances().size();
    }

    int InstancesModel::columnCount(const QModelIndex&) const
    {
        return 2;
    }

    QVariant InstancesModel::data(const QModelIndex& index, int role) const
    {
        if(cell_ == nullptr or not index.isValid()) return QVariant();
        if(role != Qt::DisplayRole) return QVariant();

        const Instance* instance = cell_ -> getInstances().at(index.row());
        switch(index.column()) {
            case 0: return QString::fromStdString(instance -> getName());
            case 1: return QString::fromStdString(instance -> getMasterCell() -> getName());
        }
        return QVariant();
    }

    QVariant InstancesModel::headerData(int section, Qt::Orientation orientation, int role) const
    {
        if(role != Qt::DisplayRole or orientation != Qt::Horizontal) return QVariant();
        switch(section) {
            case 0: return "Instance";
            case 1: return "Master Cell";
        }
        return QVariant();
    }

}
