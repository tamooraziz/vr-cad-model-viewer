#ifndef OPTIONDIALOG_H
#define OPTIONDIALOG_H

#include <QDialog>
#include <qlineedit.h>

namespace Ui {
class OptionDialog;
}

class OptionDialog : public QDialog
{
    Q_OBJECT

public:
    /*
    * Sets up a Dialogue menu window where colours can be selected.
    * This creates the correct variables for the dialog window.
    */
    explicit OptionDialog(QWidget *parent = nullptr);
    ~OptionDialog();
    QString getFileName();
    void setFileName(QString filename);

    void setCheck(bool V);
    bool getCheckBox();

    void setRedValue(int red_value);
    void setGreenValue(int green_value);
    void setBlueValue(int blue_value);

    int getBlueValue();
    int getRedValue();
    int getGreenValue();


private:
    Ui::OptionDialog *ui;
};

#endif // OPTIONDIALOG_H
