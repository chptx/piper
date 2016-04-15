#include "MetaEditor.h"
#include "lib/hbm/vtkSelectionTools.h"

using namespace piper::metaeditor;

namespace piper {
	namespace metaeditor {

#pragma region Display
		MetaEditor::MetaEditor() : display("metaEditorDisplay")
		{
		}

		MetaEditor::~MetaEditor() { }

		VtkDisplay* MetaEditor::getDisplay()
		{
			return &display;
		}

		void MetaEditor::displayModel(){
			display.loadContextData();
			display.Refresh();
		}
#pragma endregion
	}
}

