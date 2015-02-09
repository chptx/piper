#ifndef READERLSDYNA_H
#define READERLSDYNA_H

#include "IReader.h"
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
			ReaderLSDyna(): m_stream(NULL), m_cardoption(NULL), IReader() {
			};
			~ReaderLSDyna();
			ReaderLSDyna(const ReaderLSDyna& other);
			ReaderLSDyna & operator=(const ReaderLSDyna& other);


	

			virtual void readMesh(FEModel* mesh, FileParts file, bool whole=true);


			// --------------------- utilities ------------------
			void findNextCardEnum();
			bool isCardLine() const;
			bool isCommentLine() const;
			void nextlineSkip();
			bool isValidCard();

			// --------------------- interface ------------------
			virtual void read( FEModel* mesh);
			virtual void read( GroupNode* group);
			virtual void read( Node* node);
			virtual void read( Element3D* element);
			virtual void read( Element2D* element);
			virtual void read( Element1D* element);
			virtual void read( GroupElements3D* gelem3D);
			virtual void read( GroupElements2D* gelem2D);
 			virtual void read( GroupElements1D* gelem1D);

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
