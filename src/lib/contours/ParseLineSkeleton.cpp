#include "ParseLineSkeleton.h"

using namespace std;
using namespace piper::hbm;
namespace piper {
	namespace contours {

        ParseLineSkeleton::ParseLineSkeleton() {
		}

        ParseLineSkeleton::~ParseLineSkeleton()
		{
		}

		void ParseLineSkeleton::readSkeletonXml(FEModel& c_fem, hbm::Metadata& c_meta){

			skele.root = NULL;

			tinyxml2::XMLDocument model;
			model.LoadFile("controlLine.xml");
			if (model.Error()) {
				std::stringstream str;
				str << "Failed to load model file: " << "controlLine.xml" << std::endl;
				if (model.ErrorName())	    str << model.ErrorName() << std::endl;
				if (model.GetErrorStr1())	str << model.GetErrorStr1() << std::endl;
				if (model.GetErrorStr2())	str << model.GetErrorStr2() << std::endl;
				throw std::runtime_error(str.str().c_str());

			}

			tinyxml2::XMLElement* element;
			element = model.FirstChildElement("hbmSkeleton");
//			std::string no = model.FirstChildElement("hbmSkeleton")->Attribute("name");

			BodyRegion* tempbr = new BodyRegion;
			Joint* tempj = new  Joint;
			std::string bname;
			std::string jname;

			while (element != NULL){
				element = element->FirstChildElement("bodyregion");
				bname = element->Attribute("name");
				tempbr->setName(bname);
			}

		}


	}
}
