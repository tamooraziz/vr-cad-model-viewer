#include "optiondialog.h"
#include "ui_optiondialog.h"
#include <qtextedit.h>

/**
 * Creates option dialog.
 * 
 * @param parent
 */
OptionDialog::OptionDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::OptionDialog)
{
    ui->setupUi(this);
}

/**
 * Deletes UI.
 * 
 */
OptionDialog::~OptionDialog()
{
    delete ui;
}

/**
 * Gets file name.
 * 
 * @return 
 */
QString OptionDialog::getFileName()
{
    return ui->textEdit->toPlainText();

}

/**
 * Sets file name.
 * 
 * @param filename
 */
void OptionDialog::setFileName(QString filename)
{
    ui->textEdit->setPlainText("filename");
}

/**
 * Sets checkbox.
 * 
 * @param V
 */
void OptionDialog::setCheck(bool V) {
    ui->checkBox->setChecked(V);
}

/**
 * Checks state of checkbox.
 * 
 * @return 
 */
bool OptionDialog::getCheckBox()
{
    return ui->checkBox->checkState();

}

/**
 * Sets red in spinbox.
 * 
 * @param red_value
 */
void OptionDialog::setRedValue(int red_value) //1
{
    ui->spinBox->setValue(red_value);

}

/**
 * Sets green in spinbox.
 * 
 * @param green_value
 */
void OptionDialog::setGreenValue(int green_value) //3
{
    ui->spinBox_3->setValue(green_value);

}

/**
 * Sets blue in spinbox.
 * 
 * @param blue_value
 */
void OptionDialog::setBlueValue(int blue_value) //2
{
    ui->spinBox_2->setValue(blue_value);

}

/**
 * Gets value of red in spinbox.
 * 
 * @return 
 */
int OptionDialog::getRedValue()
{
    return ui->spinBox->value();
}

/**
 * Gets value of green in spinbox.
 * 
 * @return 
 */
int OptionDialog::getGreenValue()
{
    return ui->spinBox_3->value();
}

/**
 * Gets value of blue in spinbox.
 * 
 * @return 
 */
int OptionDialog::getBlueValue()
{
    return ui->spinBox_2->value();
}

