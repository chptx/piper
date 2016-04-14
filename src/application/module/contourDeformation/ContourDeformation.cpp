#include "ContourDeformation.h"
#include "lib/hbm/vtkSelectionTools.h"

using namespace piper::contourdeformation;
namespace piper {
	namespace contourdeformation {
		ContourDeformation::ContourDeformation() : display("contourDeformationDisplay")
		{			
		}

		ContourDeformation::~ContourDeformation() { }

		VtkDisplay* ContourDeformation::getDisplay()
		{
			return &display;
		}

		void ContourDeformation::displayModel(){
			display.loadContextData();
			display.Refresh();
		}
	}
}

