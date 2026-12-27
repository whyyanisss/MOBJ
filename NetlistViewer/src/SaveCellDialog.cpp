#include "SaveCellDialog.h"

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>


namespace Netlist {

    SaveCellDialog::SaveCellDialog(QWidget* parent)
    :QDialog(parent), lineEdit_(nullptr)
    {
        setWindowTitle("Save Cell");

        QLabel*      label        = new QLabel("Entrez le nom de la Cell");
        QPushButton* okButton     = new QPushButton("OK");
        QPushButton* cancelButton = new QPushButton("Cancel");
        lineEdit_ = new QLineEdit;
        lineEdit_ -> setMinimumWidth(300);
        okButton -> setDefault(true);   // La touche Entree valide.

        QHBoxLayout* buttons = new QHBoxLayout;
        buttons -> addWidget(okButton);
        buttons -> addWidget(cancelButton);

        QVBoxLayout* column = new QVBoxLayout;
        column -> addWidget(label);
        column -> addWidget(lineEdit_);
        column -> addLayout(buttons);
        setLayout(column);

        connect(okButton,     SIGNAL(clicked()), this, SLOT(accept()));
        connect(cancelButton, SIGNAL(clicked()), this, SLOT(reject()));
    }

    bool SaveCellDialog::run(QString& name)
    {
        lineEdit_ -> setText(name);
        int result = exec();             // Attend la reponse.
        name = lineEdit_ -> text();
        return result == QDialog::Accepted;
    }

}
