#include "ParserContourFile.h"

#ifndef XMLCheckResult
#define XMLCheckResult(a_eResult) if (a_eResult != XML_SUCCESS) { printf("Error: %i\n", a_eResult); return a_eResult;  }
#endif

using namespace std;
using namespace piper::hbm;
using namespace tinyxml2;

namespace piper {
	namespace contours {

		ParserContourFile::ParserContourFile() {
		}

		ParserContourFile::~ParserContourFile()
		{
		}

		void ParserContourFile::ReadContourXml(std::string filename, hbm::Metadata& c_meta){

		}

		void ParserContourFile::WriteContourExampleXml(){
			/// Creating an XMLDocument
			tinyxml2::XMLDocument xmlDoc;
			tinyxml2::XMLNode * pRoot = xmlDoc.NewElement("Root");
			xmlDoc.InsertFirstChild(pRoot);

			///Putting data into an XMLDocument
			tinyxml2::XMLElement * pElement = xmlDoc.NewElement("IntValue");
			pElement->SetText(10);
			pRoot->InsertEndChild(pElement);
			pElement = xmlDoc.NewElement("FloatValue");
			pElement->SetText(0.5f);
			pRoot->InsertEndChild(pElement);
			pElement = xmlDoc.NewElement("Date");
			pElement->SetAttribute("day", 26);
			pElement->SetAttribute("month", "April");
			pElement->SetAttribute("year", 2014);
			pElement->SetAttribute("dateFormat", "26/04/2014");

			pRoot->InsertEndChild(pElement);
			///Saving the XMLDocument to an XML file
			tinyxml2::XMLError eResult = xmlDoc.SaveFile("SavedData.xml");
		}

		void ParserContourFile::WriteContourXml(hbm::Metadata& c_meta){
		}


		void ParserContourFile::ReadHbmSkeleton(){
			XMLDocument xmlDoc;
			XMLError eResult = xmlDoc.LoadFile("HBM_skeleton.xml");
//			XMLCheckResult(eResult);

			XMLNode * pRoot = xmlDoc.FirstChild();
//			if (pRoot == nullptr) return XML_ERROR_FILE_READ_ERROR;

			XMLElement * pElement = pRoot->FirstChildElement("bodyRegion");
			string name;
			int children;
			eResult = pElement->QueryIntText(&children);
		}


	}
}