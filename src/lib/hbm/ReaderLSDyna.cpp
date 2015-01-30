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

			Node n;
			Element3D esolid;
			Element2D e2d;
			Element2DThick eshellt;
			//Part p;
			ThickPropertie t;
			GroupNode gn;
			//GroupPart gp;
			//GroupSegment gs;
			pGroup pgelem;
			GroupElements3D ge3D;
			GroupElements2D ge2D;


			// register factorycard
			FactoryCard::Register(CARD_ENUM::CARD_INC, new CardNoOpt) ;
			FactoryCard::Register(CARD_ENUM::CARD_NODE, new CardNoOpt) ;
			FactoryCard::Register(CARD_ENUM::CARD_END, new CardNoOpt) ;
			FactoryCard::Register(CARD_ENUM::CARD_PART, new CardNoOpt) ;
			FactoryCard::Register(CARD_ENUM::CARD_ELEM_SOLID, new CardNoOpt) ;
			FactoryCard::Register(CARD_ENUM::CARD_ELEM_SHELL, new CardSingleOpt) ;
			FactoryCard::Register(CARD_ENUM::CARD_GROUPNODES, new CardGroupNode) ;
			FactoryCard::Register(CARD_ENUM::CARD_GROUPNODES_ADD, new CardNoImpl) ;
			FactoryCard::Register(CARD_ENUM::CARD_GROUPPARTS, new CardGroupPart) ;
			FactoryCard::Register(CARD_ENUM::CARD_GROUPPARTS_ADD, new CardNoImpl) ;
			FactoryCard::Register(CARD_ENUM::CARD_GROUPSEGMENTS, new CardGroupSegment) ;
			FactoryCard::Register(CARD_ENUM::CARD_CONTACT, new CardContact) ;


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
						n.read( this, mesh);
						nextlineSkip();
					}
				}
				// ----- ELEMENT SOLID ------
				else if (m_cardoption->getCard()==Card::m_mapcardstring[CARD_ENUM::CARD_ELEM_SOLID]) {
					nextlineSkip();
					while (!isCardLine()) {
						esolid.read(this, mesh);
						ge3D.read(this, mesh);
						pgelem.read(this, mesh);
						mesh->get<GroupElements3D>(ge3D.getId())->addInGroup( esolid.getId());
						Element3D* pp=mesh->get<Element3D>( esolid.getId());
						mesh->get<pGroup>(pgelem.getId())->addInGroup( mesh->get<Element3D>( esolid.getId()) );
						nextlineSkip();
					}
				}
				// ----- ELEMENT SHELL ------
				else if (m_cardoption->getCard()==Card::m_mapcardstring[CARD_ENUM::CARD_ELEM_SHELL]) {
					if (m_cardoption->nopt()==0) {
						nextlineSkip();
						while (!isCardLine()) {
							e2d.read(this, mesh);
							ge2D.read(this, mesh);
							pgelem.read(this, mesh);
							mesh->get<GroupElements2D>(ge2D.getId())->addInGroup( e2d.getId());
							mesh->get<pGroup>(pgelem.getId())->addInGroup( mesh->get<Element2D>( e2d.getId()) );
							nextlineSkip();
						}
					}
					else {
						if (m_cardoption->getOption(1)=="THICKNESS") {
							nextlineSkip();
							while (!isCardLine()) {
								e2d.read(this, mesh);
								ge2D.read(this, mesh);
								pgelem.read(this, mesh);
								mesh->get<GroupElements2D>(ge2D.getId())->addInGroup( e2d.getId());
								mesh->get<pGroup>(pgelem.getId())->addInGroup( mesh->get<Element2D>( e2d.getId()) );
								nextlineSkip();
								//t.setId( eshellt.getId());
								//t.read(this, mesh);
								nextlineSkip();
							}
						}
					}
				}
				// ----- PART ------
				//else if (m_cardoption->getCard()==Card::m_mapcardstring[CARD_ENUM::CARD_PART]) {
				//	nextlineSkip();
				//	p.read(this, mesh);
				//}
				// ----- GROUP NODES------
				//else if (m_whole && m_cardoption->getCard()==Card::m_mapcardstring[CARD_ENUM::CARD_GROUPNODES]) {
				//	gn.read( this, mesh);
				//}
				//// ----- GROUP PARTS------
				//else if (m_whole && m_cardoption->getCard()==Card::m_mapcardstring[CARD_ENUM::CARD_GROUPPARTS]) {
				//	gp.read( this, mesh); 
				//}
				//// ----- GROUP SEGMENTS------
				//else if (m_whole && m_cardoption->getCard()==Card::m_mapcardstring[CARD_ENUM::CARD_GROUPSEGMENTS]) {
				//	gs.read( this, mesh); 
				//}
				// ----- CONTACT------
				//else if (m_whole && m_cardoption->getCard()==Card::m_mapcardstring[CARD_ENUM::CARD_CONTACT]) {
				//	m_cardoption->print();
				//}
				if (!isValidCard()) 
					findNextCardEnum();
			} // end eof
		}

		void ReaderLSDyna::read( Node* node) {
			Id nid;
			double x, y, z;
			stringstream  ssline( m_line );
			ssline >> setw(8) >> nid >> setw(16) >> x >> setw(16) >> y >> setw(16) >> z;
			node->setId( nid);
			node->setCoord(x, y, z);
		}



		void ReaderLSDyna::read( Group* group) {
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
			ssline >> setw(10) >> sid;
			vector< Id> vid;
			nextlineSkip();
			if (m_cardoption->nopt()==0 || m_cardoption->getOption(1) == "LIST") {
				while (!isCardLine()) {
					stringstream  ssline( m_line );
					vector<Id> cur;
					Id cid;
					int nb_id = m_line.length()/10;
					for (int n=0; n<nb_id; ++n) {
						ssline >> setw(10) >> cid;
						if (cid>0) vid.push_back( cid);
					}
					nextlineSkip();
				}
			}
			else if (m_cardoption->nopt()==0 || m_cardoption->getOption(1) == "LIST_GENERATE") {
				// need to update after all file was read to check Id validity
				while (!isCardLine()) {
					stringstream  ssline( m_line );
					vector<Id> cur, curblock;
					Id start, end;
					int nb_id = m_line.length()/10;
					for (int n=0; n<nb_id/2; ++n) {
						curblock.clear();
						ssline >> setw(10) >> start >> setw(10) >> end;
						n++;
						if (start>0 && end >0) {
							for (unsigned int nn=start; nn<=end; nn++) { //TODO: check if lambda funxtion can be fatser(for_each)
								curblock.push_back( nn);
							}
						}
						cur.insert(cur.end(), curblock.begin(), curblock.end());
						curblock.clear();
					}
					nextlineSkip();
				}
			}
			group->setId( sid);
			group->setSet( vid);
		}






		void ReaderLSDyna::read( Element3D* element) {
			Id pid, eid, nid;
			vector< Id> vid;
			stringstream  ssline( m_line );
			int nb_node_def = m_line.length()/8-2;
			ssline >> setw(8) >> eid >> setw(8) >> pid;
			for (int n=0; n<nb_node_def; ++n) {
				ssline >> setw(8) >> nid;
				if (nid>0) vid.push_back( nid);
			}
			// number of unique value
			int n=uniqueValue<Id>(vid);
			// determine solid element type
			ElementType curtype=getSolidTypeFromN( n);
			if (curtype==ElementType::ELT_UNDEFINED)
				cout << "ELT_UNDEFINED" << endl;
			element->setType(curtype);
			element->setId( eid);
			element->setElement( vid);
			//element->setPid( pid);
		}


		void ReaderLSDyna::read( pGroup* pgelem) {
			Id pid, eid;
			vector< Id> vid;
			stringstream  ssline( m_line );
			int nb_node_def = m_line.length()/8-2;
			ssline >> setw(8) >> eid >> setw(8) >> pid;
			pgelem->setId( pid);
		}


		void ReaderLSDyna::read( GroupElements3D* gelem3D) {
			Id pid, eid;
			vector< Id> vid;
			stringstream  ssline( m_line );
			int nb_node_def = m_line.length()/8-2;
			ssline >> setw(8) >> eid >> setw(8) >> pid;
			gelem3D->setId( pid);
		}

		void ReaderLSDyna::read( GroupElements2D* gelem2D) {
			Id pid, eid;
			vector< Id> vid;
			stringstream  ssline( m_line );
			int nb_node_def = m_line.length()/8-2;
			ssline >> setw(8) >> eid >> setw(8) >> pid;
			gelem2D->setId( pid);
		}

		void ReaderLSDyna::read( Element2D* element) {
			Id pid, eid, nid;
			vector< Id> vid;
			stringstream  ssline( m_line );
			int nb_node_def = m_line.length()/8-2;
			ssline >> setw(8) >> eid >> setw(8) >> pid;
			for (int n=0; n<nb_node_def; ++n) {
				ssline >> setw(8) >> nid;
				if (nid>0) vid.push_back( nid);
			}
			// number of unique value
			int n=uniqueValue<Id>(vid);
			// determine solid element type
			ElementType curtype=getShellTypeFromN( n);
			element->setType(curtype);
			element->setId( eid);
			element->setElement( vid);
			//element->setPid( pid);
		}

		void ReaderLSDyna::read( Element2DThick* element) {
			Id pid, eid, nid;
			vector< Id> vid;
			stringstream  ssline( m_line );
			int nb_node_def = m_line.length()/8-2;
			ssline >> setw(8) >> eid >> setw(8) >> pid;
			for (int n=0; n<nb_node_def; ++n) {
				ssline >> setw(8) >> nid;
				if (nid>0) vid.push_back( nid); 
			}
			// number of unique value
			int n=uniqueValue<Id>(vid);
			// determine solid element type
			ElementType curtype=getShellThickTypeFromN( n);
			element->setType(curtype);
			element->setId( eid);
			element->setElement( vid);
			//element->setPid( pid);
		}

		//void ReaderLSDyna::read( Part* part) {	
		//	if (m_line.length() <80) {// supppose it is the title
		//		part->setName( m_line.c_str());
		//		nextlineSkip();
		//	}
		//	else
		//		part->setName( "Undefined");
		//	// next line: $      PID     SECID       MID     EOSID      HGID      GRAV    ADPOPT      TMID
		//	Id pid;
		//	stringstream  ssline( m_line );
		//	ssline >> setw(10) >> pid;
		//	// add part info
		//	part->setId( pid);
		//}

		void ReaderLSDyna::read(ThickPropertie* propthick) {
			// get thickness value
			stringstream sslinethick(m_line);
			double t;
			vector< double> vthick;
			for (int n=0; n<4; ++n) {
				sslinethick >> setw(16) >> t;
				if (t>0) vthick.push_back( t);
			}
			propthick->setThick( vthick);
		}

	}
}
