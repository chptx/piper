#include "CardLSDyna.h"

//#include "ReaderLSDyna.h"
#include <iostream>

using namespace std;
namespace piper { 
	namespace hbm {


		const string Card::delim="_";
		//static Registrar<Card, CardNoOpt, string> registrarCardInclude(ReaderLSDyna::CardEnum::card_inc.Get_Value());
		//static Registrar<Card, CardNoOpt, string> registrarCardNode(ReaderLSDyna::CardEnum::card_node.Get_Value());
		//static Registrar<Card, CardNoOpt, string> registrarCardPart(ReaderLSDyna::CardEnum::card_part.Get_Value());
		//static Registrar<Card, CardNoOpt, string> registrarCardElemSolid(ReaderLSDyna::CardEnum::card_elem_solid.Get_Value());
		//static Registrar<Card, CardSingleOpt, string> registrarCardElemShell(ReaderLSDyna::CardEnum::card_elem_shell.Get_Value());
		//static Registrar<Card, CardNoOpt, string> registrarCardEnd(ReaderLSDyna::CardEnum::card_end.Get_Value());
		//static Registrar<Card, CardGroupNode, string> registrarCardGroupNode(ReaderLSDyna::CardEnum::card_groupnodes.Get_Value());
		//static Registrar<Card, CardGroupPart, string> registrarCardGroupPart(ReaderLSDyna::CardEnum::card_contact.Get_Value());
		//static Registrar<Card, CardContact, string> registrarCardContact(ReaderLSDyna::CardEnum::card_contact.Get_Value());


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

		Card* CardGroupPart::Clone() const 
		{
			return new CardGroupPart(*this);
		}

		Card* CardGroupSegment::Clone() const 
		{
			return new CardGroupSegment(*this);
		}

		Card* CardContact::Clone() const 
		{
			return new CardContact(*this);
		}

		bool CardNoImpl::analyzeOption(std::string& line) {
			clear();
			return false;
		}

		bool CardSingleOpt::analyzeOption(std::string& line) {
			size_t pos;
			string token;
			if (pos = line.find(Card::delim) == 1)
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
			if (pos = line.find(Card::delim) == 1)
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

		bool CardGroupPart::analyzeOption(std::string& line) {
			// one option not mandatory + decorator for title
			size_t pos;
			string token;
			bool spy=false;
			if (pos = line.find(Card::delim) == 1)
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
			if (m_option.size() > 0  && (m_option[0] == "COLUMN")) {
				clear();
				return false; //TODO modify reader for these option
			}
			else
				return true;
		}

		bool CardGroupSegment::analyzeOption(std::string& line) {
			// one option not mandatory + decorator for title
			size_t pos;
			string token;
			bool spy=false;
			if (pos = line.find(Card::delim) == 1)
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
			if (m_option.size() > 0 && m_option[0] == "GENERAL" ) {
				clear();
				return false; //TODO modify reader for these option
			}
			else
				return true;
		}

		bool CardContact::analyzeOption(string& line) {
			clear();
			return false;
		}


		std::map<string,Card*> FactoryCard::m_map= map<string,Card*>();

		void FactoryCard::Register(const string& key,Card* obj)
		{
			if(m_map.find(key)==m_map.end()) {
				m_map[key]=obj;
			}
		}

		Card* FactoryCard::Create(const std::string& key) const
		{
			Card* tmp=0;
			std::map<string, Card*>::const_iterator it=m_map.find(key);
			if(it!=m_map.end())  {
				tmp=((*it).second)->Clone();
			}
			return tmp;
		}
	}
}