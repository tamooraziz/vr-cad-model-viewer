//headers
#include "VRRenderThread.h"
#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <qmessagebox.h>
#include <qstring.h>
#include "ModelPart.h"
#include "ModelPartList.h"
#include <QFileDialog>
#include <qspinbox.h>
#include <qcheckbox.h>
#include <qdialog.h>
#include <qdialogbuttonbox.h>
#include "optiondialog.h"
#include <qcheckbox.h>
#include <qpushbutton.h>
#include <QFileInfo.h>



//vtk headers
#include <vtkCylinderSource.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkRenderer.h>
#include <vtkProperty.h>
#include <vtkNew.h>
#include <vtkSmartPointer.h>
#include "vtkGenericOpenGLRenderWindow.h"
#include <vtkNamedColors.h>
#include <vtkSkybox.h>
#include <vtkTexture.h>
#include <vtkCamera.h>
#include <vtkOpenVRRenderWindow.h>				
#include <vtkOpenVRRenderWindowInteractor.h>	
#include <vtkOpenVRRenderer.h>					
#include <vtkOpenVRCamera.h>	


 
void MainWindow::updateRender()
{
    renderer->RemoveAllViewProps();
    updateRenderFromTree(partList->index(0, 0, QModelIndex()));
    renderer->Render();
}

//Function to update the render
void MainWindow::updateRenderFromTree(const QModelIndex& index)
{
    if (index.isValid()) {
        ModelPart* selectedPart = static_cast<ModelPart*>(index.internalPointer());
        vtkActor* actor = selectedPart->getActor();
        if( actor ) renderer->AddActor( actor );
    }


    //Checks to see if this part has any children
    if (!partList->hasChildren(index) || (index.flags() & Qt::ItemNeverHasChildren))
    {
        return;
    }

    //loops through the children and adds their actors
    int rows = partList->rowCount(index);
    for (int i = 0; i < rows; i++)
    {
        updateRenderFromTree(partList->index(i, 0, index));

    }
}


void MainWindow::updateVRRender()
{
    VR_object = new VRRenderThread();
    //renderer->RemoveAllViewProps();
    updateVRRenderFromTree(partList->index(0, 0, QModelIndex()));
    //renderer->Render();
    VR_object->start();

}

//Function to update the render
void MainWindow::updateVRRenderFromTree(const QModelIndex& index)
{
    if (index.isValid()) {
        ModelPart* selectedPart = static_cast<ModelPart*>(index.internalPointer());
        //renderer->AddActor(selectedPart->getActor());
        vtkActor* actor = selectedPart->getNewActor();
        if( actor ) VR_object->addActorOffline( actor );
    }


    //Checks to see if this part has any children
    if (!partList->hasChildren(index) || (index.flags() & Qt::ItemNeverHasChildren))
    {
        return;
    }

    //loops through the children and adds their actors
    int rows = partList->rowCount(index);
    for (int i = 0; i < rows; i++)
    {
        updateVRRenderFromTree(partList->index(i, 0, index));

    }
}


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    //Setup the UI
    ui->setupUi(this);

    //Connects the elements of the UI
    connect(ui->pushButton, &QPushButton::released, this, &MainWindow::handleButton_startVR);
    connect(ui->pushButton_28, &QPushButton::released, this, &MainWindow::handleButton_stopVR);
    connect(ui->pushButton_2, &QPushButton::released, this, &MainWindow::handleButton_modelProperties);
    connect(ui->pushButton_6, &QPushButton::released, this, &MainWindow::handleButton_lightEnv);
    connect(ui->pushButton_7, &QPushButton::released, this, &MainWindow::handleButton_darkEnv);
    connect(ui->treeView, &QTreeView::clicked, this, &MainWindow::handleTreeButton);

  


    this->partList = new ModelPartList("PartLists"); //Create the ModelList
    ui->treeView->setModel(this->partList); // Link it ot he treeview in the GUI
    

    ModelPart* rootItem = this->partList->getRootItem(); // Manually create a model tree

    QString name = QString("Model Part");
    QString visible("true");

    // Create child item
    ModelPart* childItem = new ModelPart({ name, visible });

    //Append to top tree level
    rootItem->appendChild(childItem);


    ui->treeView->addAction(ui->actionItem_Options);

    //Link a render window with the Qt widget
    renderWindow = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    ui->widget->setRenderWindow(renderWindow);

    renderer = vtkSmartPointer<vtkRenderer>::New();
    renderWindow -> AddRenderer(renderer);

    //create an object and add it to the renderer. This will be changed later to display a CAD model.
//simply copy and paste the cylinder example from before. This creates a polygonal cylinder model.
    vtkNew<vtkCylinderSource> cylinder;
    cylinder->SetResolution(8);

    //The mapper is responsible for pushing the geometry into the graphics library. 
//It may also do color mapping, if scalars or other attributes are defined.
    vtkNew<vtkPolyDataMapper> cylinderMapper;
    cylinderMapper->SetInputConnection(cylinder->GetOutputPort());


    //The actor is a grouping mechanism: besides the geometry (mapper), 
//it also has a property, transformation matrix, and/or texture map. 
//Here we set its color and rotate it around the X and Y axes.
    vtkNew<vtkActor> cylinderActor;
    vtkNew<vtkNamedColors> colors;
    cylinderActor->SetMapper(cylinderMapper);
    cylinderActor->GetProperty()->SetColor(1., 0., 0.35);
    cylinderActor->RotateX(30.0);
    cylinderActor->RotateY(-45.0);


    //Reset the camera(probably needs to go in its own function that is called whenever the model is changed).
    renderer->AddActor(cylinderActor);

    renderer->ResetCamera();

    renderer->GetActiveCamera()->Azimuth(30);
    renderer->GetActiveCamera()->Elevation(30);
    renderer->ResetCameraClippingRange();
    renderer->ResetCamera();
   // renderer->SetBackground(colors->GetColor3d("Plum").GetData());

}

//Deletes UI
MainWindow::~MainWindow()
{
    delete ui;

}

//Function that 
void MainWindow::handleButton_startVR()
{

    updateVRRender();
}


void MainWindow::handleButton_stopVR()
{
    QModelIndex index = ui->treeView->currentIndex();
    ModelPart* selectedPart = static_cast<ModelPart*>(index.internalPointer());
    QString SelectedFileName = selectedPart->data(0).toString();
    VR_object->issueCommand(VRRenderThread::END_RENDER, 0);
}

void MainWindow::handleButton_modelProperties()
{
    OptionDialog dialog(this);
    
    QModelIndex index = ui->treeView->currentIndex();
    ModelPart* selectedPart = static_cast<ModelPart*>(index.internalPointer());
    QString SelectedFileName = selectedPart->data(0).toString();

    bool isVis = selectedPart->visible();

    
    dialog.setCheck(isVis);


    dialog.setFileName(SelectedFileName);

    

    dialog.setRedValue(selectedPart->getColourR());
    dialog.setBlueValue(selectedPart->getColourB());
    dialog.setGreenValue(selectedPart->getColourG());


        if (dialog.exec() == QDialog::Accepted)
        {
            QString UserInput = dialog.getFileName();

            selectedPart->set(0, UserInput);
            QString FileName = selectedPart->data(0).toString();

            bool CheckBoxStatus = dialog.getCheckBox();
            selectedPart->setVisible(CheckBoxStatus);

            selectedPart->setColour(dialog.getRedValue(), dialog.getGreenValue(), dialog.getBlueValue());

            emit statusUpdateMessage(QString("File Selected: ") + FileName, 0);

        }
        else
        {
            emit statusUpdateMessage(QString("Dialog accepted "), 0);
        }

}

void MainWindow::handleTreeButton()
{
    QModelIndex index = ui->treeView->currentIndex();
    ModelPart* selectedPart = static_cast<ModelPart*>(index.internalPointer());

    //connect(this, &MainWindow::statusUpdateMessage, ui->statusbar, &QStatusBar::showMessage);
    QString text = selectedPart->data(0).toString();

    emit statusUpdateMessage(QString("The selected item is: ") + text, 0);

}

void MainWindow::on_actionOpen_File_triggered()
{
    QModelIndex index = ui->treeView->currentIndex();

    ModelPart* selectedPart = static_cast<ModelPart*>(index.internalPointer());

    emit statusUpdateMessage(QString("Open File action triggered"), 0);

    //Retrieves the path of the file
    QStringList fileNames = QFileDialog::getOpenFileNames(
        this,
        tr("Open File"),
        "C:\\",
        tr("STL Files(*.stl);;Text Files(*.txt)"));

    for (const QString& fileName : fileNames) {

        QFileInfo fileInfo(fileName); // extract info

        QString visible = "true";


        if (fileInfo.exists() && fileInfo.isFile() && fileInfo.suffix().toLower() == "stl")
        {
            QModelIndex childPartIndex = partList->appendChild(index, { fileInfo.baseName(),visible });
            ModelPart* childItem = static_cast<ModelPart*>(childPartIndex.internalPointer());
            childItem->loadSTL(fileName);
        }

    }
    updateRender();
    renderer->ResetCamera();
    
    
}


//Function that dispays option menu
void MainWindow::on_actionItem_Options_triggered()
{
    handleButton_modelProperties();
}

void MainWindow::handleButton_lightEnv()
{
    QModelIndex index = ui->treeView->currentIndex();
    vtkNew<vtkNamedColors> colors;
    renderer->SetBackground(colors->GetColor3d("white").GetData());
    
    renderer->ResetCamera();

}

void MainWindow::handleButton_darkEnv()
{
    QModelIndex index = ui->treeView->currentIndex();
    vtkNew<vtkNamedColors> colors;
    renderer->SetBackground(colors->GetColor3d("Black").GetData());

    renderer->ResetCamera();

}
