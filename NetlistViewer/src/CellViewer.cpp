#include "CellViewer.h"
#include "CellWidget.h"

#include "SaveCellDialog.h"
#include "OpenCellDialog.h"
#include "InstancesWidget.h"
#include "CellsLib.h"
#include "Cell.h"

#include <string>

#include <QApplication>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QKeySequence>

using namespace std;

namespace Netlist {

    CellViewer::CellViewer(QWidget* parent)
    :QMainWindow(parent), cellWidget_(new CellWidget), cellsLib_(new CellsLib), instancesWidget_(new InstancesWidget), saveCellDialog_(new SaveCellDialog(this))
    {
        setWindowTitle("Netlist Viewer");
        setCentralWidget(cellWidget_);

        cellsLib_ -> setCellViewer(this);
        instancesWidget_ -> setCellViewer(this);

        QMenu*   fileMenu = menuBar() -> addMenu("&File");
        QAction* action   = new QAction("&Open Cell", this);
        fileMenu -> addAction(action);
        connect(action, SIGNAL(triggered()), this, SLOT(openCell()));

        action = new QAction("&Save As", this);
        fileMenu -> addAction(action);
        connect(action, SIGNAL(triggered()), this, SLOT(saveCell()));

        fileMenu -> addSeparator();

        action = new QAction("&Instances", this);
        fileMenu -> addAction(action);
        connect(action, SIGNAL(triggered()), this, SLOT(showInstancesWidget()));

        action = new QAction("Cells &Lib", this);
        fileMenu -> addAction(action);
        connect(action, SIGNAL(triggered()), this, SLOT(showCellsLib()));

        fileMenu -> addSeparator();

        action = new QAction("&Quit", this);
        fileMenu -> addAction(action);
        connect(action, SIGNAL(triggered()), qApp, SLOT(closeAllWindows()));

        connect(this, SIGNAL(cellLoaded()), cellsLib_ -> getBaseModel(), SLOT(updateDatas()));
    }

    CellViewer::~CellViewer()
    {
        delete cellsLib_;
        delete instancesWidget_;
    }

    Cell* CellViewer::getCell() const
    {
        return cellWidget_ -> getCell();
    }

    void CellViewer::setCell(Cell* cell)
    {
        cellWidget_ -> setCell(cell);
        instancesWidget_ -> setCell(cell);
    }

    void CellViewer::saveCell()
    {
        Cell* cell = getCell();
        if(cell == nullptr) return;

        QString name = QString::fromStdString(cell -> getName());
        if(not saveCellDialog_ -> run(name) or name.isEmpty()) return;

        cell -> setName(name.toStdString());
        cell -> save(name.toStdString());
        emit cellLoaded();
    }

    void CellViewer::openCell()
    {
        QString name;
        if(not OpenCellDialog::run(name)) return;

        string cellName = name.toStdString();
        Cell* cell = Cell::find(cellName);
        if(cell == nullptr)
        {
            cell = Cell::load(cellName);
            if(cell == nullptr) return;
            emit cellLoaded();
        }
        setCell(cell);
    }

    void CellViewer::showCellsLib()
    {
        cellsLib_ -> show();
    }

    void CellViewer::showInstancesWidget()
    {
        instancesWidget_ -> show();
    }

}
