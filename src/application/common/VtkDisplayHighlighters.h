#ifndef PIPER_HIHGLIGHTERS_H
#define PIPER_HIHGLIGHTERS_H


#ifdef WIN32
#	ifdef pipercommon_EXPORTS
#		define PIPERCOMMON_EXPORT __declspec( dllexport )
#	else
#		define PIPERCOMMON_EXPORT __declspec( dllimport )
#	endif
#else
#	define PIPERCOMMON_EXPORT
#endif


#include <QObject>
#include <QString>
#include <QQmlApplicationEngine>
#include <vtkPointSet.h>
#include <vtkSmartPointer.h>
#include <vtkRenderWindow.h>
#include <vtkOpenGLActor.h>
#include <string>
#include <boost/container/map.hpp>
#include <boost/container/list.hpp>
#include "application/common/vtkSelectionTools.h"
#include "QVTKFramebufferObjectItem.h"
#include <vtkSmartPointer.h>
#include <vtkAssembly.h>
#include <vtkPropAssembly.h>
#include <vtkAxesActor.h>
#include <vtkLookupTable.h>
#include <vtkPolyDataMapper.h>
#include <vtkGlyph3DMapper.h>
#include <vtkColor.h>
#include <lib/hbm/Node.h>

namespace piper {

#define POINTHIGHLIGHT_DEF_RADIUS 0.5
    

    /// <summary>
    /// Transforms a color in the 4x8-bit format AARRGGBB to four float values in the range 0 (= 0) - 1 (=255).
    /// </summary>
    /// <param name="color">The color in UINT format.</param>
    /// <param name="a">The alpha channel of color as float.</param>
    /// <param name="r">The r channel of color as float.</param>
    /// <param name="g">The g channel of color as float.</param>
    /// <param name="b">The b channel of color as float.</param>
    PIPERCOMMON_EXPORT inline void colorFormatTransferUINTtoFLOAT(unsigned int color, float *a, float *r, float *g, float *b)
    {
        *a = ((color & 0xFF000000) >> 24) / 255.0;
        *r = ((color & 0x00FF0000) >> 16) / 255.0;
        *g = ((color & 0x0000FF00) >> 8) / 255.0;
        *b = (color & 0x000000FF) / 255.0;
    }

    /// <summary>
    /// Transforms a color from four float values in the range 0 (= 0) - 1 (=255) to the 4x8-bit format AARRGGBB.
    /// </summary>
    /// <param name="color">The resulting color in UINT format.</param>
    /// <param name="a">The alpha channel of color as float.</param>
    /// <param name="r">The r channel of color as float.</param>
    /// <param name="g">The g channel of color as float.</param>
    /// <param name="b">The b channel of color as float.</param>
    PIPERCOMMON_EXPORT inline void colorFormatTransferFLOATtoUINT(unsigned int *color, float a, float r, float g, float b)
    {
        *color = ((unsigned int)(a * 255) << 24) | ((unsigned int)(r * 255) << 16) | ((unsigned int)(g * 255) << 8) | (unsigned int)(b * 255);
    }

    /// <summary>
    /// A wrapper for vtkActor with several additional information about the object it represents.
    /// This structure is used by VtkDisplay to describe any object within it.
    /// </summary>
    class PIPERCOMMON_EXPORT VtkDisplayActor : public vtkOpenGLActor
    {
    public:
        static VtkDisplayActor *New();
        vtkTypeMacro(VtkDisplayActor, vtkOpenGLActor);

        void SetName(std::string name) { this->Name = name; }
        std::string GetName() { return this->Name; }

        void SetIsSelected(bool isSelected) { this->IsSelected = isSelected; }
        bool GetIsSelected() { return this->IsSelected; }

        int GetNoSelectedCells() { return noOfSelectedCells; }
        void CellsSelected(int noOfCells) { this->noOfSelectedCells += noOfCells; }
        void CellsDeselected(int noOfCells) { this->noOfSelectedCells -= noOfCells; }
        bool HasSelectedCells() { return this->noOfSelectedCells > 0; }
        void AllCellsDeselected() { this->noOfSelectedCells = 0; }
        void AllCellsSelected() { this->noOfSelectedCells = this->GetMapper()->GetInput()->GetNumberOfCells(); }

        int GetNoSelectedPoints() { return noOfSelectedPoints; }
        void PointsSelected(int noOfPoints) { this->noOfSelectedPoints += noOfPoints; }
        void PointsDeselected(int noOfPoints) { this->noOfSelectedPoints -= noOfPoints; }
        bool HasSelectedPoints() { return this->noOfSelectedPoints > 0; }
        void AllPointsDeselected() { this->noOfSelectedPoints = 0; }
        void AllPointsSelected() { this->noOfSelectedPoints = this->GetMapper()->GetInput()->GetNumberOfPoints(); }

        void SetDisplayMode(unsigned int displayMode) { this->DisplayMode = displayMode; }
        unsigned int GetDisplayMode() { return this->DisplayMode; }

        void SetBaseColor(vtkColor3d baseColor) { this->BaseColor = baseColor; }
        vtkColor3d *GetBaseColor() { return &this->BaseColor; }
        
        /// <summary>
        /// Sets the original data set, which is not necessarily the input of this actor - it is what the input to this actor is based on.
        /// Most commonly, this will be a vtkUnstructuredGrid containing a FE model BEFORE it was processed by vtkDataSetSurfaceFilter and used for this actor
        /// </summary>
        /// <param name="originalDataSet">The original data set.</param>
        void SetOriginalDataSet(vtkSmartPointer<vtkPointSet> originalDataSet) { this->originalDataSet = originalDataSet; }        
        /// <summary>
        /// Gets the original data set, which is not necessarily the input of this actor - it is what the input to this actor is based on.
        /// Most commonly, this will be a vtkUnstructuredGrid containing a FE model BEFORE it was processed by vtkDataSetSurfaceFilter and used for this actor
        /// </summary>
        /// <returns>The original dataset.</returns>
        vtkSmartPointer<vtkPointSet> GetOriginalDataSet() { return this->originalDataSet; }

        /// <summary>
        /// Adds a given actor to the list of children of this actor.
        /// </summary>
        /// <param name="child">The child to add.</param>
        void AddChildren(vtkSmartPointer<VtkDisplayActor> child) { Children.push_back(child); }

        /// <summary>
        /// Removes all children from the children list, but otherwise does not do anything with them - e.g. does not remove them from the renderer's list etc.
        /// </summary>
        void RemoveAllChildren(){ Children.clear(); }

        /// <summary>
        /// Gets the list of all children of this actor.
        /// </summary>
        /// <returns>A pointer to the list of children.</returns>
        boost::container::list<vtkSmartPointer<VtkDisplayActor>> *GetAllChildren(){ return &Children; }

        vtkSmartPointer<VtkDisplayActor> GetPointHighlights() { return this->pointHighlights; }
        void SetPointHighlights(vtkSmartPointer<VtkDisplayActor> actor) { this->pointHighlights = actor; }

        vtkSmartPointer<VtkDisplayActor> GetSelectedPointHighlights() { return this->selectedPointHighlights; }
        void SetSelectedPointHighlights(vtkSmartPointer<VtkDisplayActor> actor) { this->selectedPointHighlights = actor; }

    protected:

        VtkDisplayActor() { pointHighlights = NULL; selectedPointHighlights = NULL; originalDataSet == NULL; }
        ~VtkDisplayActor(){}

        std::string Name;
        bool IsSelected;
        unsigned int noOfSelectedCells = 0;
        unsigned int noOfSelectedPoints = 0;
        unsigned int DisplayMode;
        // holds its original color - used with selection to roll back from the "selection highlight color" to the original color after the actor is de-selected
        vtkColor3d BaseColor;
        // a list of all actors that were created based on this model - e.g. spheres representing points of a mesh
        // This list can be used to quickly find all actors dependent on this actor so that they can e.g. be removed when the parent (this) actor is removed
        // - but note that it is not done automatically!!
        boost::container::list<vtkSmartPointer<VtkDisplayActor>> Children;

        // this is a link to the very original data set before any vtk processing is done to it. 
        // most commonly, this will be a vtkUnstructuredGrid containing a FE model BEFORE it was processed by vtkDataSetSurfaceFilter and used for this actor
        vtkSmartPointer<vtkPointSet> originalDataSet;

        vtkSmartPointer<VtkDisplayActor> pointHighlights;
        vtkSmartPointer<VtkDisplayActor> selectedPointHighlights;
    };

    /// <summary>
    /// A class providing supporting graphic primitives for the VtkDisplay to highlight selection results and render miscellaneous objects (frames, planes etc.).
    /// </summary>
    class PIPERCOMMON_EXPORT VtkDisplayHighlighters
	{
		public:

            VtkDisplayHighlighters();

            void plane(vtkSmartPointer<vtkInternalOpenGLRenderWindow> rw, piper::hbm::Node nodeorigin, piper::hbm::Node nodefirstdir, piper::hbm::Node nodeseconddir);
			vtkSmartPointer<vtkAxesActor> frame(piper::hbm::Node nodeorigin, piper::hbm::Node nodefirstdir, piper::hbm::Node nodeseconddir);
            vtkSmartPointer<vtkAxesActor> VtkDisplayHighlighters::frame(double const* tmp, double const& size);
            void cube(vtkSmartPointer<vtkInternalOpenGLRenderWindow> rw, double center[3]);
            
            
            /// <summary>
            /// Creates a new mapper for sphere glyphs to represent all points of the parent data set.
            /// Note - you can use this to visualize only a set of points not tied to any other dataset - simply create a "dummy" vtkPolyData with
            /// no cells, only points, give it the set of points you want to visualize, create a VtkDisplayActor for this dummy set and then call AllPoints on it!
            /// </summary>
            /// <param name="parentActor">The parent actor to which to associate the new points mapper. No scalars are assigned to the mapper,
            /// so ALL points of the dataset will be highlighted by default. Use the Mask array to get only a subset of points (by default, masking is off).</param>
            /// <param name="radius">The radius of the sphere representing a point.</param>
            /// <returns>The mapper that represents all points of the parent dataset.</returns>
            vtkSmartPointer<vtkGlyph3DMapper> AllPoints(vtkSmartPointer<VtkDisplayActor> parentActor, double radius = POINTHIGHLIGHT_DEF_RADIUS);
            
            /// <summary>
            /// Creates a sphere at a specified location as a highlighter for a point. A unique name in the form of "point_x_y_z" is generated
            /// and stored in the returned actor (accesible by GetName()), where x,y,z are the provided coordinates.
            /// WARNING - adding a large number of actors to a vtk scene causes SIGNIFICANT slowdown. If you need to visualize a large number of points,
            /// consider using the AllPoints highlighter, which creates only one actor for a whole set of points.
            /// </summary>
            /// <param name="x">The x coordinate of the center of the sphere.</param>
            /// <param name="y">The y coordinate of the center of the sphere.</param>
            /// <param name="z">The z coordinate of the center of the sphere.</param>
            /// <param name="radius">The radius of the sphere.</param>
            /// <param name="r">The red component of color.</param>
            /// <param name="g">The green component of color.</param>
            /// <param name="b">The blue component of color.</param>
            /// <returns>A VtkDisplay actor of the sphere with the selected color, radius and named based on the coordinates.</returns>
            vtkSmartPointer<VtkDisplayActor> point(double x, double y, double z, double radius = POINTHIGHLIGHT_DEF_RADIUS, float r = 1, float g = 1, float b = 1);

            vtkSmartPointer<VtkDisplayActor> polyLine(vtkSmartPointer<vtkPoints> points);
            vtkSmartPointer<VtkDisplayActor> polygon(vtkSmartPointer<vtkPoints> picker);


            /// <summary>
            /// Creates a color look-up table for only two colors - useful for color-coding boolean scalar data.
            /// Colors are floats in the 0 (dark) - 1 (light) range.
            /// </summary>
            /// <param name="r1">Red channel for the first value.</param>
            /// <param name="g1">Green channel for the first value.</param>
            /// <param name="b1">Blue channel for the first value.</param>
            /// <param name="a1">Alpha channel for the first value (1=opaque, 0=transparent).</param>
            /// <param name="r2">Red channel for the second value.</param>
            /// <param name="g2">Green channel for the second value.</param>
            /// <param name="b2">Blue channel for the second value.</param>
            /// <param name="a2">Alpha channel for the second value (1=opaque, 0=transparent).</param>
            /// <param name="value1">The "key" value associated with the first color. Default 0 ("false").</param>
            /// <param name="value1">The "key" value associated with the second color. Default 1 ("true").</param>
            /// <returns>The created look-up table.</returns>
            vtkSmartPointer<vtkLookupTable> CreateBinaryColorLUT(float r1, float g1, float b1, float a1,
                float r2, float g2, float b2, float a2, int value1 = 0, int value2 = 1);

            /// <summary>
            /// Creates a color look-up table for only two colors - useful for color-coding boolean scalar data.
            /// Colors are floats in the 0 (dark) - 1 (light) range.
            /// </summary>
            /// <param name="r1">Red channel for the first value.</param>
            /// <param name="g1">Green channel for the first value.</param>
            /// <param name="b1">Blue channel for the first value.</param>
            /// <param name="a1">Alpha channel for the first value (1=opaque, 0=transparent).</param>
            /// <param name="color2">Color in the unsigned 4x8-bit format - AARRGGBB.</param>
            /// <param name="value1">The "key" value associated with the first color. Default 0 ("false").</param>
            /// <param name="value1">The "key" value associated with the second color. Default 1 ("true").</param>
            /// <returns>The created look-up table.</returns>
            vtkSmartPointer<vtkLookupTable> CreateBinaryColorLUT(float r1, float g1, float b1, float a1,
                unsigned int color2, int value1 = 0, int value2 = 1)
            {
                float r2, g2, b2, a2;
                colorFormatTransferUINTtoFLOAT(color2, &a2, &r2, &g2, &b2);
                return CreateBinaryColorLUT(r1, g1, b1, a1, r2, g2, b2, a2, value1, value2);
            }

            /// <summary>
            /// Creates a color look-up table for color coding scalar data.
            /// Colors are floats in the 0 (dark) - 1 (light) range.
            /// The size of the lut is deduced from the size of the color parameter (colors->GetNumberOfTuples()).
            /// </summary>
            /// <param name="colors">The colors, each item must be a quadruple of r,g,b,a for the particular color
            /// (use setNumberOfComponents(4) and then fill the array with 4-tuples.).</param>
            /// <param name="values">The "key" values to map the colors.</param>
            /// <returns>The created look-up table.</returns>
            vtkSmartPointer<vtkLookupTable> CreateColorLUT(vtkFloatArray *colors, vtkIntArray *values);

	};
}


#endif//PIPER_HIHGLIGHTERS_H
