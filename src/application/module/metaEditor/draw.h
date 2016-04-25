#ifndef PIPER_METAEDITOR_DRAW_H
#define PIPER_METAEDITOR_DRAW_H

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
#include "contours/main_repositioning.h"

#include <vtkSmartPointer.h>
#include <vtkAssembly.h>
#include <vtkPropAssembly.h>
#include <vtkAxesActor.h>

namespace piper {
	class Draw
	{
		public:
			void plane(vtkSmartPointer<vtkRenderWindow> rw, piper::hbm::Node nodeorigin, piper::hbm::Node nodefirstdir, piper::hbm::Node nodeseconddir);
			vtkSmartPointer<vtkAxesActor> frame(vtkSmartPointer<vtkRenderWindow> rw, piper::hbm::Node nodeorigin, piper::hbm::Node nodefirstdir, piper::hbm::Node nodeseconddir);
			void cube(vtkSmartPointer<vtkRenderWindow> rw, double center[3]);
			vtkSmartPointer<vtkActor> point(vtkSmartPointer<vtkRenderWindow> rw, double x, double y, double z, double radius = 3.0);
			vtkSmartPointer<vtkActor> polyLine(vtkSmartPointer<vtkRenderWindow> rw, vtkSmartPointer<vtkPoints> points);
			vtkSmartPointer<vtkActor> polygon(vtkSmartPointer<vtkRenderWindow> rw, vtkSmartPointer<vtkPoints> picker);
	};
}


#endif//PIPER_METAEDITOR_DRAW_H
