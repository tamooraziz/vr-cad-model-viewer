/**     @file ModelPart.cpp
  *
  *     EEEE2046 - Software Engineering & VR Project
  *
  *     Template for model parts that will be added as treeview items
  *
  *     P Evans 2022
  */

#include "ModelPart.h"

#include <qspinbox.h>
#include <vtkSTLReader.h>
#include <vtkNew.h>
#include <qstring.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkProperty.h>
#include <vtkColor.h>
#include <vtkNamedColors.h>
#include <vtkTransform.h>
#include <vtkPolyData.h>

#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkRenderer.h>
#include <vtkSTLReader.h>

/* Commented out for now, will be uncommented later when you have
 * installed the VTK library
 */
//#include <vtkSmartPointer.h>
//#include <vtkDataSetMapper.h>



ModelPart::ModelPart(const QList<QVariant>& data, ModelPart* parent )
    : m_itemData(data), m_parentItem(parent) {

    /* You probably want to give the item a default colour */

    int r, g, b;
}


ModelPart::~ModelPart() {
    qDeleteAll(m_childItems);
}


void ModelPart::appendChild( ModelPart* item ) {
    /* Add another model part as a child of this part
     * (it will appear as a sub-branch in the treeview)
     */
    item->m_parentItem = this;
    m_childItems.append(item);
}


ModelPart* ModelPart::child( int row ) {
    /* Return pointer to child item in row below this item.
     */
    if (row < 0 || row >= m_childItems.size())
        return nullptr;
    return m_childItems.at(row);
}

int ModelPart::childCount() const {
    /* Count number of child items
     */
    return m_childItems.count();
}


int ModelPart::columnCount() const {
    /* Count number of columns (properties) that this item has.
     */
    return m_itemData.count();
}

QVariant ModelPart::data(int column) const {
    /* Return the data associated with a column of this item 
     *  Note on the QVariant type - it is a generic placeholder type
     *  that can take on the type of most Qt classes. It allows each 
     *  column or property to store data of an arbitrary type.
     */
    if (column < 0 || column >= m_itemData.size())
        return QVariant();
    return m_itemData.at(column);
}


void ModelPart::set(int column, const QVariant &value) {
    /* Set the data associated with a column of this item 
     */
    if (column < 0 || column >= m_itemData.size())
        return;

    m_itemData.replace(column, value);
}


ModelPart* ModelPart::parentItem() {
    return m_parentItem;
}


int ModelPart::row() const {
    /* Return the row index of this item, relative to it's parent.
     */
    if (m_parentItem)
        return m_parentItem->m_childItems.indexOf(const_cast<ModelPart*>(this));
    return 0;
}
/**
 * Sets colour of model part.
 * 
 * @param R
 * @param G
 * @param B
 */
void ModelPart::setColour(const unsigned char R, const unsigned char G, const unsigned char B) {
    /* This is a placeholder function that will be used in the next worksheet */
    r = R;
    g = G;
    b = B;

    /* As the name suggests ... */
}

/**
 * Gets red value of model part.
 * 
 * @return 
 */
unsigned char ModelPart::getColourR() {
    /* This is a placeholder function that will be used in the next worksheet */
    return r;
    /* As the name suggests ... */
       // needs updating
}

/**
 * Gets green value of model part.
 *
 * @return
 */
unsigned char ModelPart::getColourG() {
    /* This is a placeholder function that will be used in the next worksheet */
    
    /* As the name suggests ... */
    return g;   // needs updating
}

/**
 * Gets blue value of model part.
 *
 * @return
 */
unsigned char ModelPart::getColourB() {
    /* This is a placeholder function that will be used in the next worksheet */
    
    /* As the name suggests ... */
    return b;   // needs updating
}

/**
 * Sets model visable.
 * 
 * @param isVisible
 */
void ModelPart::setVisible(bool isVisible) {
    /* This is a placeholder function that will be used in the next worksheet */
    set(1, isVisible ? "true":"false"); /* As the name suggests ... */
}

/**
 * The part is viable.
 * 
 * @return 
 */
bool ModelPart::visible() {
    /* This is a placeholder function that will be used in the next worksheet */
    
    /* As the name suggests ... */
    return (data(1).toBool());
}

/**
 * Loads the STL file.
 * 
 * @param fileName
 */
void ModelPart::loadSTL( QString fileName ) {
    /* This is a placeholder function that will be used in the next worksheet */
    
    /* 1. Use the vtkSTLReader class to load the STL file 
     *     https://vtk.org/doc/nightly/html/classvtkSTLReader.html
     */
     
    qDebug() << "Trying to load: " << fileName;

    file = vtkSmartPointer <vtkSTLReader>::New();
    file->SetFileName(fileName.toLatin1().data());
    file->Update();

    
    
    /* 2. Initialise the part's vtkMapper */

    //vtkNew<vtkPolyDataMapper> mapper;
    mapper = vtkSmartPointer <vtkPolyDataMapper>::New();
    mapper->SetInputConnection(file->GetOutputPort());
    




    vtkNew<vtkNamedColors> colors;
    //vtkNew<vtkActor> actor;
    actor = vtkSmartPointer < vtkActor>::New();
    actor->SetMapper(mapper);
    actor->GetProperty()->SetDiffuse(0.8);
    //actor->GetProperty()->SetDiffuseColor(
        //colors->GetColor3d("LightSteelBlue").GetData());
    //actor->GetProperty()->SetSpecular(0.3);
    //actor->GetProperty()->SetSpecularPower(60.0);
    /* 3. Initialise the part's vtkActor and link to the mapper */
    
}


vtkSmartPointer<vtkActor> ModelPart::getActor() {
    /* This is a placeholder function that will be used in the next worksheet */
    
    return actor;
    /* Needs to return a smart pointer to the vtkActor to allow
     * part to be rendered.
     */
}

vtkActor* ModelPart::getNewActor() {
    /* This is a placeholder function that will be used in the next worksheet.
     * 
     * The default mapper/actor combination can only be used to render the part in 
     * the GUI, it CANNOT also be used to render the part in VR. This means you need
     * to create a second mapper/actor combination for use in VR - that is the role
     * of this function. */   
     /* 1. Create new mapper */

    if (!file) return nullptr;

    vtkSmartPointer <vtkPolyDataMapper> newmapper = vtkSmartPointer <vtkPolyDataMapper>::New();
    newmapper->SetInputConnection(file->GetOutputPort());
     
     /* 2. Create new actor and link to mapper */

    //vtkNew<vtkActor> newactor;
    vtkActor* newactor = vtkActor::New();
    newactor->SetMapper(newmapper);

     
     /* 3. Link the vtkProperties of the original actor to the new actor. This means 
      *    if you change properties of the original part (colour, position, etc), the
      *    changes will be reflected in the GUI AND VR rendering.
      *    
      *    See the vtkActor documentation, particularly the GetProperty() and SetProperty()
      *    functions.
      */
    

    /* The new vtkActor pointer must be returned here */
//    return nullptr;
    newactor->SetProperty(actor->GetProperty());
    return newactor;
    
}


void ModelPart::rotate_modelX(double rotationX)
{
    vtkSmartPointer<vtkTransform> Transform = vtkSmartPointer<vtkTransform>::New();
    Transform->RotateX(rotationX);
    //vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
    actor->SetUserTransform(Transform);


}


void ModelPart::rotate_modelY(double rotationY)
{



}


void ModelPart::rotate_modelZ(double rotationZ)
{




}