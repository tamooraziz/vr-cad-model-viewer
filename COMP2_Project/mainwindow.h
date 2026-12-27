#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <VRRenderThread.h>
#include <QMainWindow>
#include<qmessagebox.h>
#include "ModelPart.h"
#include "ModelPartList.h"
#include <QFileDialog>
#include <qspinbox.h>
#include <qcheckbox.h>
#include <qdialog.h>
#include <qdialogbuttonbox.h>
#include <vtkSmartPointer.h>
#include <vtkGenericOpenGLRenderWindow.h>


QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void updateVRRender();
    void updateVRRenderFromTree(const QModelIndex& index);

public slots:

    /**
     * Button to begin VR.
     */
    void handleButton_startVR();

    /**
     * Button to stop VR.
     */
    void handleButton_stopVR();

    /**
     * Button to select and alter the models properties.
     * 
     */
    void handleButton_modelProperties();

    /**
     * Button to change background to light.
     * 
     */
    void handleButton_lightEnv();

    /**
    * Button to change background to light.
    *
    */
    void handleButton_darkEnv();

    /**
     * This function is used to select an item.
     * 
     */
    void handleTreeButton();

    /**
     * This button is used to open file explorer to load STL file.
     * 
     */
    void on_actionOpen_File_triggered();

    /**
     * Used to bring up right click options menu.
     * 
     */
    void on_actionItem_Options_triggered();

    /**
     * This function is called to update render window.
     * 
     */
    void updateRender();

    /**
     * Used to update the render window from the item in the tree.
     * 
     * @param index
     */
    void updateRenderFromTree(const QModelIndex& index);

signals:

    /**
     * Signal is called to update the status bar message.
     * 
     * @param message
     * @param timeout
     */
    void statusUpdateMessage(const QString& message, int timeout);

private slots:


private:
    Ui::MainWindow *ui;
    ModelPartList* partList;
    vtkSmartPointer<vtkRenderer> renderer;
    vtkSmartPointer<vtkGenericOpenGLRenderWindow>renderWindow;
    VRRenderThread* VR_object;
};
#endif // MAINWINDOW_H
