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
#include <vtkActor.h>
#include <string>
#include <boost/container/map.hpp>
#include "lib/hbm/vtkSelectionTools.h"

#include <vtkSmartPointer.h>
#include <vtkAssembly.h>
#include <vtkPropAssembly.h>
#include <vtkAxesActor.h>
#include <vtkLookupTable.h>
#include <vtkPolyDataMapper.h>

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
    /// A class providing supporting graphic primitives for the VtkDisplay to highlight selection results and render miscellaneous objects (frames, planes etc.).
    /// </summary>
    class PIPERCOMMON_EXPORT VtkDisplayHighlighters
	{
		public:

            VtkDisplayHighlighters();

			void plane(vtkSmartPointer<vtkRenderWindow> rw, piper::hbm::Node nodeorigin, piper::hbm::Node nodefirstdir, piper::hbm::Node nodeseconddir);
			vtkSmartPointer<vtkAxesActor> frame(vtkSmartPointer<vtkRenderWindow> rw, piper::hbm::Node nodeorigin, piper::hbm::Node nodefirstdir, piper::hbm::Node nodeseconddir);
			void cube(vtkSmartPointer<vtkRenderWindow> rw, double center[3]);
            
            /// <summary>
            /// Sets the raidus of the sphere that is used for hightlighting points.
            /// </summary>
            /// <param name="radius">The radius.</param>
            void SetPointHightlightRadius(double radius);
            
            /// <summary>
            /// Creates and returns a new actor for the sphere for highlighting points.
            /// </summary>
            /// <param name="x">The x coordinate of the point.</param>
            /// <param name="y">The y coordinate of the point.</param>
            /// <param name="z">The z coordinate of the point.</param>
            /// <returns>A new actor positioned at the coordinates x,y,z.</returns>
            vtkSmartPointer<vtkActor> point(double x, double y, double z);

			vtkSmartPointer<vtkActor> polyLine(vtkSmartPointer<vtkRenderWindow> rw, vtkSmartPointer<vtkPoints> points);
			vtkSmartPointer<vtkActor> polygon(vtkSmartPointer<vtkRenderWindow> rw, vtkSmartPointer<vtkPoints> picker);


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

    protected:

        // a mapper for mapping the geometry of a sphere for highlighting points. this mapper can be used by multiple actors, only changing the position each time (actor->setPoisition)
        vtkSmartPointer<vtkPolyDataMapper> pointHighlight;
	};
}


#endif//PIPER_HIHGLIGHTERS_H
