#include "ParserRules.h"

#include <iostream>

#include <boost/filesystem.hpp>

using namespace std;
namespace piper {
	namespace hbm {
		bool Parser::addKeywordParser( const KeywordParser& kp) {
			std::pair<KeywordParserCont::iterator,bool> ret = m_keywordrules.insert(std::make_pair(kp.getKeyword(), kp));
			return ret.second;
		}


		void Parser::read(std::string file) {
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
				m_action.push_back(pa);
				element = element->NextSiblingElement("rule");	
			}

		}

		void ParseAction::parseXml(tinyxml2::XMLElement* element) {
			while (element!=nullptr) {
				std::string cur=element->Value();
				if (cur== "ParsingRule") {
					this->m_block = BLOCK_TYPE::REPETITION;
					this->m_repeat = 1;
					this->m_endblock = "";
					ParsingRuleLine pr;
					pr.parseXml( element);
					m_rule.push_back( &pr);
				}
				else if (cur== "SkipLine") {
					ParsingRuleSKip pr;
					m_rule.push_back( &pr);
				}
				else if (cur== "ParsingBlockEndBlock") {
					if (element->Attribute("endblock")) {
						this->m_block = BLOCK_TYPE::END_BLOCK;
						this->m_repeat = 1;
						this->m_endblock = element->Attribute("endblock");
						ParsingRuleLine pr;
						pr.parseXml( element->FirstChildElement());
						m_rule.push_back( &pr);
					}
					else if (element->Attribute("repeat")) {
						this->m_block = BLOCK_TYPE::REPETITION;
						this->m_repeat = element->IntAttribute("repeat") ;
						this->m_endblock = "";
						ParsingRuleLine pr;
						pr.parseXml( element->FirstChildElement());
						m_rule.push_back( &pr);
					}
				}
				else {
					int a= 1; //TOTDO: object manipulation
				}
				element = element->NextSiblingElement();
			}
		}




		bool ParsingRuleLine::addParseLine(const ParseLine& pl) {
			std::pair<ParseLineCont::iterator,bool> ret = m_var.insert(std::make_pair(pl.var(), pl));
			if (ret.second)
				m_order.push_back( pl.var());
			return ret.second;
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