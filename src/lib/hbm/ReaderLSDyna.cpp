#include "ReaderLSDyna.h"

#include "CardLSDyna.h"


#include <sstream>

using namespace std;
namespace piper { 
	namespace hbm {

		/*static Registrar<IReader, ReaderLSDyna, FE_FORMAT> registrarReaderLSDyna(FE_FORMAT::LS_DYNA);*/

		const string ReaderLSDyna::card="*";
		const string ReaderLSDyna::comment="$";



		ReaderLSDyna::~ReaderLSDyna() {
			//delete m_stream;
			delete m_cardoption;
		}

		ReaderLSDyna::ReaderLSDyna(const ReaderLSDyna& other) {
			m_stream=new ifstream();
			m_stream=other.m_stream;
			m_file=other.m_file;
			m_line=other.m_line;
			m_cardoption=other.m_cardoption;
		}

		ReaderLSDyna & ReaderLSDyna::operator=(const ReaderLSDyna& other) {
			if (this != &other) {
				m_stream=other.m_stream;
				m_file=other.m_file;
				m_line=other.m_line;
				m_cardoption=other.m_cardoption;
			}
			return *this;
		}

        void ReaderLSDyna::readMesh(FEModel* mesh, FileParts file, bool whole) {
			m_whole=whole;
			m_file=file;
			this->read( mesh);
		}



		bool ReaderLSDyna::isCardLine() const {
			if (m_line[0]==ReaderLSDyna::card[0]) {
				return true;
			}
			else return false;
		}

		bool ReaderLSDyna::isCommentLine() const {
			if (m_line[0]==ReaderLSDyna::comment[0]) {
				//	if (m_line.find( ReaderLSDyna::comment, 0) == 0) {
				return true;
			}
			else return false;
		}

		void ReaderLSDyna::nextlineSkip() {
			getline_skipcomments(*m_stream, m_line, ReaderLSDyna::comment);
		}

		bool ReaderLSDyna::isValidCard() {
			bool spy=false;
			if (isCardLine()) {
				map<size_t, CARD_ENUM> score;
				for(Card::Map_Card_String::const_iterator i = Card::m_mapcardstring.begin(); i != Card::m_mapcardstring.end(); ++i ) {
					if ( m_line.find( i->second) == 1 ) {
						score[i->second.length()]=i->first;
					}
				}

				if (score.size()>0) {
					if (m_cardoption!=NULL)
						delete m_cardoption;
					m_cardoption = m_fac.Create( score.rbegin()->second);
					m_cardoption->setCard( m_line.substr(1, Card::m_mapcardstring[score.rbegin()->second].length()));
					m_line.erase(1, Card::m_mapcardstring[score.rbegin()->second].length());
					spy=m_cardoption->analyzeOption( m_line);
					score.clear();
				}
			}
			return spy;

		}

		void ReaderLSDyna::findNextCardEnum( ) {
			bool spy=false;
			while (!m_stream->eof() && !spy) {
				nextlineSkip();
				if (isValidCard()) {
					//cout << m_cardoption.name << endl;
					spy=true;//here a card to read
					break;
				}
			}
			if (m_stream->eof())
				m_stream->close();
		}


        void ReaderLSDyna::read(FEModel* mesh) {

			ifstream file(m_file.fullname(), ios::in);
			if(file.is_open())
			{
				m_stream=&file;
			}
            else {
                std::cerr << "ReaderLSDyna: cannot open file: " << m_file.fullname() << std::endl;
                exit(EXIT_FAILURE);
            }
			findNextCardEnum();
			while (!m_stream->eof()) {
				if (m_cardoption->getCard()==Card::m_mapcardstring[CARD_ENUM::CARD_END]) {
					m_stream->close();
					break;
				}
				// ----- INCLUDE ------
				else if (m_cardoption->getCard()==Card::m_mapcardstring[CARD_ENUM::CARD_INC]) {
					nextlineSkip();
					FileParts includefilepart=fileparts(m_line) ;
					if (includefilepart.path.empty()) {
						includefilepart.path = m_file.path;
					}
					mesh->readMesh( FE_FORMAT::LS_DYNA, includefilepart.fullname(), m_whole);
				}
				// ----- NODES ------
				else if (m_cardoption->getCard()==Card::m_mapcardstring[CARD_ENUM::CARD_NODE]) {
					nextlineSkip();
					while (!isCardLine()) {
						Node* n=new Node();
						n->read( this, mesh);
						nextlineSkip();
					}
				}
				// ----- ELEMENT 3D ------
				else if (m_cardoption->getCard()==Card::m_mapcardstring[CARD_ENUM::CARD_ELEM3D]) {
					nextlineSkip();
					while (!isCardLine()) {
						Element3D* esolid=new Element3D() ;
						esolid->read(this, mesh);
						nextlineSkip();
					}
				}
				// ----- ELEMENT 2D ------
				else if (m_cardoption->getCard()==Card::m_mapcardstring[CARD_ENUM::CARD_ELEM2D]) {
					if (m_cardoption->nopt()==0) {
						nextlineSkip();
						while (!isCardLine()) {
							Element2D* e2d=new Element2D() ;
							e2d->read(this, mesh);
							nextlineSkip();
						}
					}
					else {
						if (m_cardoption->getOption(1)=="THICKNESS") {
							nextlineSkip();
							while (!isCardLine()) {
								Element2D* e2d=new Element2D() ;
								e2d->read(this, mesh);
								nextlineSkip();
								nextlineSkip();
							}
						}
					}
				}
				// ----- ELEMENT 1D ------
				else if (m_cardoption->getCard()==Card::m_mapcardstring[CARD_ENUM::CARD_ELEM1D]) {
					nextlineSkip();
					while (!isCardLine()) {
						Element1D* e=new Element1D() ;
						e->read(this, mesh);
						nextlineSkip();
					}
				}
				// ----- GROUP NODES------
				else if (m_whole && m_cardoption->getCard()==Card::m_mapcardstring[CARD_ENUM::CARD_GROUPNODES]) {
					GroupNode* gn=new GroupNode();
					gn->read( this, mesh);
				}
				// ----- GROUP EL3D------
				else if (m_whole && m_cardoption->getCard()==Card::m_mapcardstring[CARD_ENUM::CARD_GROUPEL3D]) {
					GroupElements3D* g3d=new GroupElements3D();
					g3d->read( this, mesh); 
				}
				// ----- GROUP EL2D------
				else if (m_whole && m_cardoption->getCard()==Card::m_mapcardstring[CARD_ENUM::CARD_GROUPEL2D]) {
					GroupElements2D* g2d=new GroupElements2D();
					g2d->read( this, mesh); 
				}
				// ----- GROUP EL1D------
				else if (m_whole && m_cardoption->getCard()==Card::m_mapcardstring[CARD_ENUM::CARD_GROUPEL1D]) {
					GroupElements1D* g1d=new GroupElements1D();
					g1d->read( this, mesh); 
				}


				if (!isValidCard()) 
					findNextCardEnum();
			} // end eof
		}

		void ReaderLSDyna::read( Node* node) {
			Id nid;
			double x, y, z;
			stringstream  ssline( m_line );
			streamsize dig=9;
			char cnid[9];
			ssline.get( cnid, dig);
			nid=atoi(cnid);
			//
			streamsize digcoord=17;
			char coord[17];
			ssline.get( coord, digcoord);
			x=atof(coord);
			ssline.get( coord, digcoord);
			y=atof(coord);
			ssline.get( coord, digcoord);
			z=atof(coord);
			//ssline >> setw(8) >> nid >> setw(16) >> x >> setw(16) >> y >> setw(16) >> z;
			//node->setId( nid);
			node->setId( Node::getIdfromIdFormat( IdFormat(Card::m_mapcardstring[CARD_ENUM::CARD_NODE], nid)));
			node->setCoord(x, y, z);
		}



		void ReaderLSDyna::read( GroupNode* group) {
			// title?
			if (m_cardoption->nopt()> 0 && m_cardoption->getOption(m_cardoption->nopt()) == "TITLE") {//TOFIX see CardGroupNode::analyzeOption
				nextlineSkip();
				string title = m_line.c_str();
				m_cardoption->delOption(m_cardoption->nopt());
				group->setName( title);
			}	
			nextlineSkip();
			Id sid;
			stringstream  ssline( m_line );
			streamsize dig=11;
			char csid[11];
			ssline.get( csid, dig);
			sid=atoi(csid);
			//ssline >> setw(10) >> sid;
			set< Id> vid;
			nextlineSkip();
			
			if (m_cardoption->nopt()==0 || m_cardoption->getOption(1) == "LIST") {
				char cnid[11];
				while (!isCardLine()) {
					stringstream  ssline( m_line );
					Id cidf, cid;
					int nb_id = m_line.length()/10;
					for (int n=0; n<nb_id; ++n) {
						ssline.get( cnid, dig);
						cidf=atoi(cnid);
						//ssline >> setw(10) >> cidf;
						if (cidf>0) {
							cid=IdGenerator<Node>::getIdfromIdFormat( Card::m_mapcardstring[CARD_ENUM::CARD_NODE], cidf);
							vid.insert( cid);
						}
					}
					nextlineSkip();
				}
			}
			else if (m_cardoption->nopt()==0 || m_cardoption->getOption(1) == "LIST_GENERATE") {
				// need to update after all file was read to check Id validity
				while (!isCardLine()) {
					char cstart[11];
					char cend[11];
					stringstream  ssline( m_line );
					set<Id> cur, curblock;
					Id start, end;
					int nb_id = m_line.length()/10;
					for (int n=0; n<nb_id/2; ++n) {
						curblock.clear();
						ssline.get( cstart, dig);
						start=atoi(cstart);
						ssline.get( cend, dig);
						end=atoi(cend);
						ssline >> setw(10) >> start >> setw(10) >> end;
						n++;
						if (start>0 && end >0) {
							for (unsigned int nn=start; nn<=end; nn++) { //TODO: check if lambda funxtion can be fatser(for_each)
								curblock.insert( nn);
							}
						}
						cur.insert( curblock.begin(), curblock.end());
						curblock.clear();
					}
					nextlineSkip();
				}
			}
			group->setId( GroupNode::getIdfromIdFormat( IdFormat(Card::m_mapcardstring[CARD_ENUM::CARD_GROUPNODES], sid)));
			group->set( vid);
		}






		void ReaderLSDyna::read( Element3D* element) {
			Id pid, eid, nid, nidf;
			vector< Id> vid;
			stringstream  ssline( m_line );

			streamsize dig=9;
			char ceid[9];
			ssline.get( ceid, dig);
			eid=atoi(ceid);
			//ssline.get();
			char cpid[9];
			ssline.get( cpid, dig);
			pid=atoi(cpid);
			//ssline.get();
			int nb_node_def = m_line.length()/8-2;
			if (eid==11554884)
				int a = 1;
			streamsize dign=9;
			char cnidf[9];
			for (int n=0; n<nb_node_def; ++n) {
				ssline.get( cnidf, dign);
				nidf=atoi(cnidf);
				if (nidf>0) {
					nid=IdGenerator<Node>::getIdfromIdFormat( Card::m_mapcardstring[CARD_ENUM::CARD_NODE], nidf);
					vid.push_back( nid);
				}
			}
			// number of unique value
			int n=uniqueValue<Id>(vid);
			// determine solid element type
			ElementType curtype=Element3D::getTypeFromN( n);
			if (curtype==ElementType::ELT_UNDEFINED)
				cout << "ELT_UNDEFINED" << endl;
			element->setType(curtype);
			element->setId( Element3D::getIdfromIdFormat( IdFormat(Card::m_mapcardstring[CARD_ENUM::CARD_ELEM3D], eid)));
			element->set( vid);
			//element->setPid( pid);
		}





		void ReaderLSDyna::read( GroupElements3D* gelem3D) {
			nextlineSkip();
			string title = m_line.c_str();
			gelem3D->setName( title);
			nextlineSkip();
			Id sid;
			set< Id> vid;
			stringstream  ssline( m_line );
			streamsize dig=11;
			char csid[11];
			ssline.get( csid, dig);
			sid=atoi(csid);
			//ssline >> setw(10) >> sid;
			nextlineSkip();
			char ceid[11];
			while (!isCardLine()) {
				stringstream  ssline( m_line );
				Id cidf, cid;
				int nb_id = m_line.length()/10;
				for (int n=0; n<nb_id; ++n) {
					ssline.get( ceid, dig);
					cidf=atoi(ceid);
					//ssline >> setw(10) >> cidf;
					if (cidf>0) {
						cid=IdGenerator<Element3D>::getIdfromIdFormat( Card::m_mapcardstring[CARD_ENUM::CARD_ELEM3D], cidf);
						vid.insert( cid);
					}
				}
				nextlineSkip();
			}
			gelem3D->setId( GroupElements3D::getIdfromIdFormat( IdFormat(Card::m_mapcardstring[CARD_ENUM::CARD_GROUPEL3D], sid)));
			gelem3D->set( vid);
		}

		void ReaderLSDyna::read( GroupElements2D* gelem2D) {
			nextlineSkip();
			string title = m_line.c_str();
			gelem2D->setName( title);
			nextlineSkip();
			Id sid;
			set< Id> vid;
			stringstream  ssline( m_line );
			streamsize dig=11;
			char csid[11];
			ssline.get( csid, dig);
			sid=atoi(csid);
			//ssline >> setw(10) >> sid;
			nextlineSkip();
			char ceid[11];
			while (!isCardLine()) {
				stringstream  ssline( m_line );
				Id cidf, cid;
				int nb_id = m_line.length()/10;
				for (int n=0; n<nb_id; ++n) {
					ssline.get( ceid, dig);
					cidf=atoi(ceid);
					//ssline >> setw(10) >> cidf;
					if (cidf>0) {
						cid=IdGenerator<Element2D>::getIdfromIdFormat( Card::m_mapcardstring[CARD_ENUM::CARD_ELEM2D], cidf);
						vid.insert( cid);
					}
				}
				nextlineSkip();
			}
			gelem2D->setId( GroupElements2D::getIdfromIdFormat( IdFormat(Card::m_mapcardstring[CARD_ENUM::CARD_GROUPEL2D], sid)));
			gelem2D->set( vid);
		}

		void ReaderLSDyna::read( Element2D* element) {
			Id pid, eid, nidf, nid;
			vector< Id> vid;
			stringstream  ssline( m_line );
			streamsize dig=9;
			char ceid[9];
			ssline.get( ceid, dig);
			eid=atoi(ceid);
			//ssline.get();
			char cpid[9];
			ssline.get( cpid, dig);
			pid=atoi(cpid);
			//ssline.get();
			int nb_node_def = m_line.length()/8-2;
			streamsize dign=9;
			char cnidf[9];
			for (int n=0; n<nb_node_def; ++n) {
				ssline.get( cnidf, dign);
				nidf=atoi(cnidf);
				if (nidf>0) {
					nid=IdGenerator<Node>::getIdfromIdFormat( Card::m_mapcardstring[CARD_ENUM::CARD_NODE], nidf);
					vid.push_back( nid);
				}
			}
			// number of unique value
			int n=uniqueValue<Id>(vid);
			// determine solid element type
			ElementType curtype=Element2D::getTypeFromN( n);
			element->setType(curtype);
			element->setId( Element2D::getIdfromIdFormat( IdFormat(Card::m_mapcardstring[CARD_ENUM::CARD_ELEM2D], eid)));
			element->set( vid);
			//element->setPid( pid);
		}

		void ReaderLSDyna::read( Element1D* element) {
			Id pid, eid, nidf, nid;
			vector< Id> vid;
			stringstream  ssline( m_line );
			streamsize dig=9;
			char ceid[9];
			ssline.get( ceid, dig);
			eid=atoi(ceid);
			// 
			char cpid[9];
			ssline.get( cpid, dig);
			pid=atoi(cpid);
			streamsize dign=9;
			char cnidf[9];
			for (int n=0; n<2; ++n) {
				ssline.get( cnidf, dign);
				nidf=atoi(cnidf);
				if (nidf>0) {
					nid=IdGenerator<Node>::getIdfromIdFormat( Card::m_mapcardstring[CARD_ENUM::CARD_NODE], nidf);
					vid.push_back( nid);
				}
			}
			element->setType(ElementType::ELT_BAR);
			element->setId( Element1D::getIdfromIdFormat( IdFormat(Card::m_mapcardstring[CARD_ENUM::CARD_ELEM1D], eid)));
			element->set( vid);
		}


		void ReaderLSDyna::read( GroupElements1D* gelem1D) {
			nextlineSkip();
			string title = m_line.c_str();
			gelem1D->setName( title);
			nextlineSkip();
			Id sid;
			set< Id> vid;
			stringstream  ssline( m_line );
			streamsize dig=11;
			char csid[11];
			ssline.get( csid, dig);
			sid=atoi(csid);
			//ssline >> setw(10) >> sid;
			nextlineSkip();
			char ceid[11];
			while (!isCardLine()) {
				stringstream  ssline( m_line );
				Id cidf, cid;
				int nb_id = m_line.length()/10;
				for (int n=0; n<nb_id; ++n) {
					ssline.get( ceid, dig);
					cidf=atoi(ceid);
					//ssline >> setw(10) >> cidf;
					if (cidf>0) {
						cid=IdGenerator<Element1D>::getIdfromIdFormat( Card::m_mapcardstring[CARD_ENUM::CARD_ELEM1D], cidf);
						vid.insert( cid);
					}
				}
				nextlineSkip();
			}
			gelem1D->setId( GroupElements1D::getIdfromIdFormat( IdFormat(Card::m_mapcardstring[CARD_ENUM::CARD_GROUPEL1D], sid)));
			gelem1D->set( vid);
		}



	}
}
