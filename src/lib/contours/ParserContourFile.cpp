#include "ParserContourFile.h"

#ifndef XMLCheckResult
#define XMLCheckResult(a_eResult) if (a_eResult != XML_SUCCESS) { printf("Error: %i\n", a_eResult); }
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
			XMLError eResult = xmlDoc.LoadFile("SavedData.xml");
			XMLCheckResult(eResult);

			//extracting data
			XMLNode * pRoot = xmlDoc.FirstChild();
			if (pRoot == nullptr) cout << XML_ERROR_FILE_READ_ERROR;

			XMLElement * pElement = pRoot->FirstChildElement("bodyRegion");
			if (pElement == nullptr) cout <<  XML_ERROR_PARSING_ELEMENT;

			XMLElement * pElement1 = pElement->FirstChildElement("name");
			if (pElement1 == nullptr) cout << XML_ERROR_PARSING_ELEMENT;
			string text;
			text = pElement1->GetText();
			cout << text;

			pElement1 = pElement->FirstChildElement("children");
			if (pElement1 == nullptr) cout << XML_ERROR_PARSING_ELEMENT;
			int children;
			pElement1->QueryIntText(&children);
			cout << children;

			pElement1 = pElement->FirstChildElement("joint");
			if (pElement1 == nullptr) cout << XML_ERROR_PARSING_ELEMENT;


			XMLElement * pElement2 = pElement1->FirstChildElement("name");
			if (pElement2 == nullptr) cout << XML_ERROR_PARSING_ELEMENT;
			text = pElement2->GetText();
			cout << text;
			
			pElement2 = pElement1->FirstChildElement("children");
			if (pElement2 == nullptr) cout << XML_ERROR_PARSING_ELEMENT;
			pElement2->QueryIntText(&children);
			cout << children;

			XMLElement * pElement3 = pElement2->FirstChildElement("bodyRegion");
			if (pElement3 == nullptr) cout << XML_ERROR_PARSING_ELEMENT;

/*			XMLElement * pElement4 = pElement3->FirstChildElement("name");
			if (pElement4 == nullptr) cout << XML_ERROR_PARSING_ELEMENT;
			text = pElement4->GetText();
			cout << text;
*/
			pElement->FirstChildElement("joint")->FirstChildElement("bodyRegion")->FirstChildElement("name");
//			if (pElement4 == nullptr) cout << XML_ERROR_PARSING_ELEMENT;
//			pElement4->QueryIntText(&children);
//			cout << children;
			cout << "finish";

			/*
			pElement4 = pElement3->FirstChildElement("joint");
			if (pElement4 == nullptr) cout << XML_ERROR_PARSING_ELEMENT;


			XMLElement * pElement5 = pElement4->FirstChildElement("name");
			if (pElement5 == nullptr) cout << XML_ERROR_PARSING_ELEMENT;
			text = pElement5->GetText();
			cout << text;

			pElement5 = pElement4->FirstChildElement("children");
			if (pElement5 == nullptr) cout << XML_ERROR_PARSING_ELEMENT;
			pElement5->QueryIntText(&children);
			cout << children;

			*/


/*			pElement = pRoot->FirstChildElement("name");
			if (pElement == nullptr) cout << XML_ERROR_PARSING_ELEMENT;
//			text = pElement->GetText();
			
			pElement = pRoot->FirstChildElement("depth");
			if (pElement == nullptr) cout << XML_ERROR_PARSING_ELEMENT;

			pElement = pRoot->FirstChildElement("children");
			if (pElement == nullptr) cout << XML_ERROR_PARSING_ELEMENT;
			*/
//			eResult = pElement->QueryIntText(&child);
//			std::cout << child;
//			XMLCheckResult(eResult);

			std::cout << "1";
			/*
				pElement = pRoot->FirstChildElement("Joint");
				if (pElement == nullptr) cout << XML_ERROR_PARSING_ELEMENT;

				XMLElement * pListElement = pElement->FirstChildElement("name");
				if (pElement == nullptr) cout << XML_ERROR_PARSING_ELEMENT;

				pListElement = pElement->FirstChildElement("depth");
				if (pElement == nullptr) cout << XML_ERROR_PARSING_ELEMENT;

				pListElement = pElement->FirstChildElement("children");
				if (pElement == nullptr) cout << XML_ERROR_PARSING_ELEMENT;
				*/


		}


	}
}