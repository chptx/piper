#include "hbm/ParserRules.h"
#include "hbm/FEModel.h"

#include <string>
void main() {


	std::string modelfile="C:/LAB/DATA/user/j001149/CppProject/PIPER/GIT_PIPER_PROJECT/piper2/piper/src/lib/hbm/test/data/model_01.dyn";
	std::string rulefile="C:/LAB/DATA/user/j001149/CppProject/PIPER/GIT_PIPER_PROJECT/model2/model/Parsingrules/cache.xml";

	piper::hbm::FEModel m;
    m.parseMesh( rulefile, modelfile, true);



	system("PAUSE");
}