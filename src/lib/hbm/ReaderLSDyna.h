#ifndef READERLSDYNA_H
#define READERLSDYNA_H

#include "IReader.h"
#include "Tmpl_Enum.h"
#include "Helper.h"
#include "FEModel.h"
#include "CardLSDyna.h"

#include <vector>
#include <string>
#include <fstream>



namespace piper {
	namespace hbm {


		class ReaderLSDyna: public IReader {

		public:
			// Enum of card name to read in lsdyna file
			class CardEnum:	public Tmpl_Enum<std::string, CardEnum> {
			private:
				explicit CardEnum(const std::string& Value): Tmpl_Enum<std::string, CardEnum>(Value) { }
			public:
				static const CardEnum card_inc;
				static const CardEnum card_part;
				static const CardEnum card_node;
				static const CardEnum card_elem_shell;
				static const CardEnum card_elem_solid;
				static const CardEnum card_end;
				static const CardEnum card_groupnodes;
				static const CardEnum card_groupnodes_add; //declared but not implemented
				static const CardEnum card_groupparts;
				static const CardEnum card_groupparts_add; //declared but not implemented
				static const CardEnum card_groupsegments;
				static const CardEnum card_contact; //declared but not implemented
			};




		public:
			ReaderLSDyna(): m_stream(NULL), m_cardoption(NULL), IReader() {};
			~ReaderLSDyna();
			ReaderLSDyna(const ReaderLSDyna& other);
			ReaderLSDyna & operator=(const ReaderLSDyna& other);


			virtual void readMesh(FEmodel* mesh, FileParts file, bool whole=true);


			// --------------------- utilities ------------------
			void findNextCardEnum();
			bool isCardLine() const;
			bool isCommentLine() const;
			void nextlineSkip();
			bool isValidCard();

			// --------------------- interface ------------------
			virtual void read( FEmodel* mesh);
			virtual void read( Group* group);
			virtual void read( Node* node);
			virtual void read( ElementSolid* element);
			virtual void read( ElementShell* element);
			virtual void read( ElementShellThick* element);
			virtual void read( Part* part);
			virtual void read(ThickPropertie* propthick);

			static const std::string card;
			static const std::string comment;


		protected:
			std::ifstream* m_stream;
			FileParts m_file;
			std::string m_line;
			Card* m_cardoption;
			FactoryCard m_fac;
			bool m_whole; //true read all entities, false read only nodes, part and elements





		};
	}
}



#endif
