#ifndef NETLIST_OPEN_CELL_DIALOG_H
#define NETLIST_OPEN_CELL_DIALOG_H

#include <QDialog>
#include <QString>

class QLineEdit;

namespace Netlist
{

    // Demande un nom. Le chargement est fait par CellViewer::openCell().
    class OpenCellDialog : public QDialog
    {
      Q_OBJECT

    private:
      QLineEdit* lineEdit_;

    public:
                   OpenCellDialog (QWidget* parent = nullptr);
      static bool  run            (QString& name);
    };
}
#endif
