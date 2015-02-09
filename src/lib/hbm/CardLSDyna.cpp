#include "CardLSDyna.h"

//#include "ReaderLSDyna.h"
#include <iostream>

using namespace std;
namespace piper { 
	namespace hbm {

		Card::Map_Card_String Card::createMap_Card_String() {
			Card::Map_Card_String m;
			m[CARD_ENUM::CARD_INC] = "INCLUDE";
			m[CARD_ENUM::CARD_NODE] = "NODE";
			m[CARD_ENUM::CARD_ELEM1D] = "ELEMENT_BEAM";
			m[CARD_ENUM::CARD_ELEM2D] = "ELEMENT_SHELL";
			m[CARD_ENUM::CARD_ELEM3D] = "ELEMENT_SOLID";
			m[CARD_ENUM::CARD_END] = "END";
			m[CARD_ENUM::CARD_GROUPNODES] = "SET_NODE";
			m[CARD_ENUM::CARD_GROUPEL3D] = "SET_SOLID_TITLE";
			m[CARD_ENUM::CARD_GROUPEL2D] = "SET_SHELL_LIST_TITLE";
			m[CARD_ENUM::CARD_GROUPEL1D] = "SET_BEAM_TITLE";
			return m;
		}

		Card::Map_Card_String Card::m_mapcardstring=Card::createMap_Card_String();
		const string Card::delim="_";


		void Card::clear() {
			m_name.clear();
			m_option.clear();
		}

		void Card::print() const {
			cout << m_name;
			for (size_t n=0; n<m_option.size(); ++n) {
				cout << "_" << m_option[n];
			}
			cout << endl;
		}

		//static Registrar<Card, CardNoOpt, string> registrarCardInclude("INCLUDE");
		//static Registrar<Card, CardNoOpt, string> registrarCardNode("NODE");
		//static Registrar<Card, CardNoOpt, string> registrarCardPart("PART");
		//static Registrar<Card, CardNoOpt, string> registrarCardElemSolid("ELEMENT");
		//static Registrar<Card, CardSingleOpt, string> registrarCardElemShell("ELEMENT_SHELL");
		//static Registrar<Card, CardNoOpt, string> registrarCardEnd("ELEMENT_SHELL");
		//static Registrar<Card, CardGroupNode, string> registrarCardGroupNode("SET_NODE");
		//static Registrar<Card, CardGroupPart, string> registrarCardGroupPart("SET_PART");
		//static Registrar<Card, CardContact, string> registrarCardContact("CONTACT");

		Card* CardNoOpt::Clone() const 
		{
			return new CardNoOpt(*this);
		}

		Card* CardSingleOpt::Clone() const 
		{
			return new CardSingleOpt(*this);
		}

		Card* CardGroupNode::Clone() const 
		{
			return new CardGroupNode(*this);
		}

		//Card* CardGroupPart::Clone() const 
		//{
		//	return new CardGroupPart(*this);
		//}

		//Card* CardGroupSegment::Clone() const 
		//{
		//	return new CardGroupSegment(*this);
		//}

		//Card* CardContact::Clone() const 
		//{
		//	return new CardContact(*this);
		//}

		bool CardNoImpl::analyzeOption(std::string& line) {
			clear();
			return false;
		}

		bool CardSingleOpt::analyzeOption(std::string& line) {
			size_t pos;
			string token;
            if ((pos = line.find(Card::delim)) == 1)
				line.erase(1,1);
			if (line.length()>1) {// we have option
				m_option.push_back( line.substr(1, string::npos));
			}
			return true;
		}


		bool CardGroupNode::analyzeOption(std::string& line) {
			// one option not mandatory + decorator for title
			size_t pos;
			string token;
			bool spy=false;
            if ((pos = line.find(Card::delim)) == 1)
				line.erase(1,1);
			// option TITLE
			pos=line.find("_TITLE");
			if (pos != string::npos) {//TODO should have this static definition of option when we declare card name
				spy=true;
				line.erase(pos, string::npos);
			}
			if (line.length() > 1) {//we have an option 
				m_option.push_back( line.substr(1, string::npos));
				line.erase(1, string::npos);
			}
			if (spy)
				m_option.push_back("TITLE");
			if (m_option.size() > 0 && (m_option[0] == "COLUMN"  || m_option[0] == "GENERAL" )) {
				clear();
				return false; //TODO modify reader for these option
			}
			else
				return true;
		}

		//bool CardGroupPart::analyzeOption(std::string& line) {
		//	// one option not mandatory + decorator for title
		//	size_t pos;
		//	string token;
		//	bool spy=false;
  //          if ((pos = line.find(Card::delim)) == 1)
		//		line.erase(1,1);
		//	// option TITLE
		//	pos=line.find("_TITLE");
		//	if (pos != string::npos) {//TODO should have this static definition of option when we declare card name
		//		spy=true;
		//		line.erase(pos, string::npos);
		//	}
		//	if (line.length() > 1) {//we have an option 
		//		m_option.push_back( line.substr(1, string::npos));
		//		line.erase(1, string::npos);
		//	}
		//	if (spy)
		//		m_option.push_back("TITLE");
		//	if (m_option.size() > 0  && (m_option[0] == "COLUMN")) {
		//		clear();
		//		return false; //TODO modify reader for these option
		//	}
		//	else
		//		return true;
		//}

		//bool CardGroupSegment::analyzeOption(std::string& line) {
		//	// one option not mandatory + decorator for title
		//	size_t pos;
		//	string token;
		//	bool spy=false;
  //          if ((pos = line.find(Card::delim)) == 1)
		//		line.erase(1,1);
		//	// option TITLE
		//	pos=line.find("_TITLE");
		//	if (pos != string::npos) {//TODO should have this static definition of option when we declare card name
		//		spy=true;
		//		line.erase(pos, string::npos);
		//	}
		//	if (line.length() > 1) {//we have an option 
		//		m_option.push_back( line.substr(1, string::npos));
		//		line.erase(1, string::npos);
		//	}
		//	if (spy)
		//		m_option.push_back("TITLE");
		//	if (m_option.size() > 0 && m_option[0] == "GENERAL" ) {
		//		clear();
		//		return false; //TODO modify reader for these option
		//	}
		//	else
		//		return true;
		//}

		//bool CardContact::analyzeOption(string& line) {
		//	clear();
		//	return false;
		//}


		map<CARD_ENUM,Card*> FactoryCard::m_map= map<CARD_ENUM,Card*>();

		void FactoryCard::Register(const CARD_ENUM key,Card* obj)
		{
			if(m_map.find(key)==m_map.end()) {
				m_map[key]=obj;
			}
		}

		Card* FactoryCard::Create(const CARD_ENUM key) const
		{
			Card* tmp=0;
			std::map<CARD_ENUM, Card*>::const_iterator it=m_map.find(key);
			if(it!=m_map.end())  {
				tmp=((*it).second)->Clone();
			}
			return tmp;
		}

		void FactoryCard::clear( ) {
			for(map<CARD_ENUM,Card*>::iterator itc=m_map.begin(); itc!=m_map.end(); ++itc) 
				delete itc->second;
			m_map.clear();
		}
	}
}
