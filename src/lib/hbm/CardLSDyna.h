#ifndef CARDLSDYNA_H
#define CARDLSDYNA_H

#include "Factory.h"
//#include "ReaderLSDyna.h"

#include <string>
#include <vector>
#include <map>



namespace piper { 
	namespace hbm {

		enum CARD_ENUM{CARD_INC, CARD_PART, CARD_NODE, CARD_ELEM_SHELL, CARD_ELEM_SOLID, CARD_END, CARD_GROUPNODES,
			CARD_GROUPNODES_ADD, CARD_GROUPPARTS, CARD_GROUPPARTS_ADD, CARD_GROUPSEGMENTS, CARD_CONTACT};


		template <class T> class Prototype
		{
		public:
			virtual ~Prototype(){}        
			virtual T* Clone() const =0 ;
		};


		class Card: public Prototype<Card> {
		public:
			Card() {}

			// Enum of card name to read in lsdyna file
			typedef std::map<CARD_ENUM, std::string> Map_Card_String;
			static Map_Card_String m_mapcardstring;
			static Map_Card_String createMap_Card_String(); 




			int nopt() const {return m_option.size();}
			void setCard( const std::string name) {m_name=name;}
			const std::string& getCard() const {return m_name;}
			const std::string& getOption( const int& n) {return m_option[n-1];}
			void delOption( const int& n) {m_option.erase(m_option.begin()+n-1);}
			void print() const;
			virtual bool analyzeOption(std::string& line)=0;
		protected:
			std::string m_name;
			std::vector<std::string> m_option;

			static const std::string delim;
			void clear();

		private:


		};

		//class CardInclude: public Card{};
		//class CardEnd: public Card{};
		//class CardNodes: public Card{};
		//class CardParts: public Card{};
		//class CardElement: public Card{};
		//class CardElementShell: public Card{};



		class CardNoImpl: public Card{ //used for card declared but not implemented
		public:
			Card* Clone() const {return new CardNoImpl(*this);};
			virtual bool analyzeOption(std::string& line);

		};

		class CardNoOpt: public Card{
		public:
			Card* Clone() const;
			virtual bool analyzeOption(std::string& line) {return true;}
		};
		class CardSingleOpt: public Card{
		public:
			Card* Clone() const;
			virtual bool analyzeOption(std::string& line);
		};
		class CardGroupNode: public Card{
		public:
			Card* Clone() const;
			virtual bool analyzeOption(std::string& line);
		};
		class CardGroupPart: public CardGroupNode{
		public:
			Card* Clone() const;
			virtual bool analyzeOption(std::string& line);

		};
		class CardGroupSegment: public CardGroupNode{
		public:
			Card* Clone() const;
			virtual bool analyzeOption(std::string& line);

		};
		class CardContact: public Card{
		public:
			Card* Clone() const;
			virtual bool analyzeOption(std::string& line);
		};

		//small factory card
		class FactoryCard 
		{
		public:
			static std::map<CARD_ENUM,Card*> m_map;

		public:
			//Fonction qui associe clé <=> prototype
			static void Register(const CARD_ENUM key,Card* obj);

			//Celle qui va créer les objets
			Card* Create(const CARD_ENUM key) const;
		};


		//typedef Factory<Card, std::string> FactoryCard;



	}
}

#endif
