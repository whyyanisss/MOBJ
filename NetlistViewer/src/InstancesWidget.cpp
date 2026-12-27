#include "InstancesWidget.h"
#include "CellViewer.h"

#include <QTableView>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QItemSelectionModel>


namespace Netlist {

    InstancesWidget::InstancesWidget(QWidget* parent)
    :QWidget(parent), cellViewer_(nullptr), baseModel_(new InstancesModel(this)), view_(new QTableView), load_(new QPushButton("Load"))
    {
        setWindowTitle("Instances");
        resize(320, 360);

        view_ -> setModel(baseModel_);
        view_ -> setSelectionBehavior(QAbstractItemView::SelectRows);
        view_ -> setSelectionMode(QAbstractItemView::SingleSelection);
        view_ -> horizontalHeader() -> setSectionResizeMode(QHeaderView::Stretch);

        QVBoxLayout* column = new QVBoxLayout;
        column -> addWidget(view_);
        column -> addWidget(load_);
        setLayout(column);

        connect(load_, SIGNAL(clicked()), this, SLOT(load()));
    }

    void InstancesWidget::setCellViewer(CellViewer* viewer)
    {
        cellViewer_ = viewer;
    }

    int InstancesWidget::getSelectedRow() const
    {
        QModelIndexList rows = view_ -> selectionModel() -> selectedRows();
        return rows.isEmpty() ? -1 : rows.first().row();
    }

    void InstancesWidget::load()
    {
        int row = getSelectedRow();
        if(row < 0) return;

        Cell* cell = baseModel_ -> getModel(row);
        if(cell == nullptr or cellViewer_ == nullptr) return;
        cellViewer_ -> setCell(cell);
    }

}
