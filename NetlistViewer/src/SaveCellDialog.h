#ifndef NETLIST_SAVE_CELL_DIALOG_H
#define NETLIST_SAVE_CELL_DIALOG_H

#include <QDialog>
#include <QString>

class QLineEdit;

namespace Netlist
{

    // Demande un nom. La sauvegarde est faite par CellViewer::saveCell().
    class SaveCellDialog : public QDialog
    {
      Q_OBJECT

    private:
      QLineEdit* lineEdit_;

    public:
            SaveCellDialog (QWidget* parent = nullptr);
      bool  run            (QString& name);
    };
}
#endif
