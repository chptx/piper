#include "ParserRules.h"

#include "xmlTools.h"

#include <iostream>

#include <boost/filesystem.hpp>

using namespace std;
namespace piper {
	namespace hbm {


		bool Parser::addKeywordParser( const KeywordParser kp) {
			if ( m_keywordrules.find(kp.getKeyword()) == m_keywordrules.end() ) {
				m_keywordrules[kp.getKeyword()] = kp;
				return true;
			}
			else
				return false;
		}


		Parser::Parser(std::string file) {
			tinyxml2::XMLDocument model;
			model.LoadFile(file.c_str());
			if (model.Error()) {
				std::cerr << "[FAILED] Load model file: " << file << std::endl;
				if(model.ErrorName())    std::cerr << model.ErrorName() << std::endl;
				if(model.GetErrorStr1()) std::cerr << model.GetErrorStr1() << std::endl;
				if(model.GetErrorStr2()) std::cerr << model.GetErrorStr2() << std::endl;
				return;
			}

			tinyxml2::XMLElement* element;

			// source
			boost::filesystem::path modelFilePath(file);
			m_parserPath = modelFilePath.parent_path().string();
			m_parserfile= modelFilePath.filename().string();

			//get formatinformation
			m_commcar = model.FirstChildElement("parsing")->FirstChildElement("formatInformation")->FirstChildElement("comment")->GetText();
			if (model.FirstChildElement("parsing")->FirstChildElement("formatInformation")->FirstChildElement("include")!=nullptr)
				keywordlist.insert( model.FirstChildElement("parsing")->FirstChildElement("formatInformation")->FirstChildElement("include")->GetText());

			//Get Mesh
			if (model.FirstChildElement("parsing")->FirstChildElement("mesh")!=nullptr) {
				element = model.FirstChildElement("parsing")->FirstChildElement("mesh")->FirstChildElement("component")->FirstChildElement();
				while(element!=nullptr) {
					keywordlist.insert( element->GetText());
					element = element->NextSiblingElement();
				}
				if ( model.FirstChildElement("parsing")->FirstChildElement("mesh")->FirstChildElement( "elementOrdering") != nullptr) {
					//TODO:
				}
			}


				

			// get rules for each keyword
			element = model.FirstChildElement("parsing")->FirstChildElement("parse");
			while(element!=nullptr) {

				KeywordParser kp;
				kp.parseXml( element);

				if (!addKeywordParser( kp))
					std::cerr << "[WARNING] Rules already defined for the Keyword: " << kp.getKeyword() << std::endl;
				element = element->NextSiblingElement("parse");

			}

		}


		vector<string> Parser::parse( const string& file) {
			vector<string> incfiles;
			//
			boost::filesystem::path modelFilePath(file);
			m_parserPath = modelFilePath.parent_path().string();
			m_parserfile= modelFilePath.filename().string();
			//
			

			return incfiles;

		}

		bool Parser::getnextkeyword() {
			bool spy=false;
			while (!m_stream->eof() && !spy) {
				if (!isRequestedkeyword())
					nextlineSkip();
				else {
					//cout << m_line << endl;
					spy=true;//here a card to read
					break;
				}
			}
			return spy;
		}


		void Parser::nextlineSkip() {
			getline_skipcomments(*m_stream, m_line, m_commcar);
		}

		bool Parser::isRequestedkeyword() {
			if ( keywordlist.find( m_line) != keywordlist.end()) { //TODO: to improve for pamcrash
				m_curkw=m_line;
				return true;
			}
			else
				return false;
		}

		void KeywordParser::parseXml(tinyxml2::XMLElement* element) {

			if (element->FirstChildElement("keyword")) {
				m_keyword = element->FirstChildElement("keyword")->GetText();
			}
			if (element->FirstChildElement("LinkId")) {
				this->m_haslnk = true;
				this->m_linkvar = element->FirstChildElement("LinkId")->GetText();
			}
			if (element->FirstChildElement("AutoLink")) {
				this->m_haslnkauto = true;
				this->m_linkvarauto = element->FirstChildElement("AutoLink")->GetText();
			}
			element = element->FirstChildElement("rule");
			while(element!=nullptr) {
				ParseAction pa;
				pa.parseXml( element->FirstChildElement());
				m_action.push_back( pa);
				element = element->NextSiblingElement("rule");	
			}

		}

		ParseAction::~ParseAction() {
			for(vector<ParsingRule*>::iterator it=m_rule.begin(); it!=m_rule.end(); ++it) {
				delete *it;
			}
			m_rule.clear();
		}

		ParseAction::ParseAction(const ParseAction &other) {
			this->m_block = other.m_block;
			this->m_repeat = other.m_repeat;
			this->m_idblock = other.m_idblock;
			this->m_endblock = other.m_endblock;
			//
			for (vector<ParsingRule*>::const_iterator it=other.m_rule.begin(); it!=other.m_rule.end(); ++it) {
				this->m_rule.push_back( new ParsingRule( *(*it)));
				//this->m_rule.push_back( *it);
			}
			this->m_object = other.m_object;
		}

		ParseAction& ParseAction::operator=(const ParseAction& other) {
			if (this != &other)	{
				this->m_block = other.m_block;
				this->m_repeat = other.m_repeat;
				this->m_idblock = other.m_idblock;
				this->m_endblock = other.m_endblock;
				//
				for (vector<ParsingRule*>::const_iterator it=other.m_rule.begin(); it!=other.m_rule.end(); ++it) {
					this->m_rule.push_back( new ParsingRule( *(*it)));
					//this->m_rule.push_back( *it);
				}
				this->m_object = other.m_object;
			}
			return *this;
		}

		void ParseAction::parseXml(tinyxml2::XMLElement* element) {
			while (element!=nullptr) {
				std::string cur=element->Value();
				if (cur== "ParsingRule") {
					ParsingRuleLine* pr=new ParsingRuleLine();
					pr->parseXml( element);
					this->m_rule.push_back( pr);
				}
				else if (cur== "SkipLine") {
					ParsingRuleSKip* pr=new ParsingRuleSKip();
					this->m_rule.push_back( pr);
				}
				else if (cur== "ParsingBlockEndBlock") {
					if (element->Attribute("endblock")) {
						this->m_block = BLOCK_TYPE::END_BLOCK;
						this->m_repeat = 1;
						this->m_endblock = element->Attribute("endblock");
					}
					else if (element->Attribute("repeat")) {
						this->m_block = BLOCK_TYPE::REPETITION;
						this->m_repeat = element->IntAttribute("repeat") ;
						this->m_endblock = "";
					}
				}
				else {
					string object;
					if (cur == "Group") {//need to get group type
						if (element->Attribute("type","Element1D"))
							object =  "GroupElements1D";
						else if (element->Attribute("type","Element2D"))
							object =  "GroupElements2D";
						else if (element->Attribute("type","Element3D"))
							object =  "GroupElements3D";
						else if (element->Attribute("type","Group"))
							object =  "GroupGroup";
					}
					else
						object = cur;
					//
					Object curobj;
					curobj.m_object=cur;
					tinyxml2::XMLElement* method = element->FirstChildElement();
					while (method!=nullptr) {
						set<string> inputs;
						parseNames(inputs, method);
						curobj.m_method_input[ method->Value()]=inputs;
						curobj.m_method_order.push_back( method->Value());
						method = method->NextSiblingElement();
					}
					//
					this->m_object.push_back( curobj);
				}
				element = element->NextSiblingElement();
			}
		}




		bool ParsingRuleLine::addParseLine(const ParseLine& pl) {
			if ( m_var.find(pl.var()) == m_var.end() ) {
				m_var.insert(std::make_pair(pl.var(), pl));
				m_order.push_back( pl.var());
				return true;
			}
			else
				return false;
		}


		void ParsingRuleLine::parseXml(tinyxml2::XMLElement* element) {
			m_offsetline = element->IntAttribute("offsetline");
			m_number = element->IntAttribute("number");
			element= element->FirstChildElement("ParseLine");
			int count=0;
			while(element!=nullptr) {
				count++;
				ParseLine pl;
				pl.parseXml( element);
				this->addParseLine( pl);
				element = element->NextSiblingElement("ParseLine");	
			}
			if (m_number!=count)
				std::cerr << "[WARNING] Number of ParsingLine not coherent for "<< std::endl;

		}

		void ParseLine::parseXml(tinyxml2::XMLElement* element) {
			m_type = element->Attribute("format");
			m_length = element->IntAttribute("length");
			m_offset = element->IntAttribute("offset");
			m_repeat = element->IntAttribute("repeat");
			m_var = element->GetText();
		}

		
	}
}