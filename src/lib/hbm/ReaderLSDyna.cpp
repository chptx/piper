#include "ReaderLSDyna.h"

#include "CardLSDyna.h"


#include <sstream>

using namespace std;
namespace piper { 
	namespace hbm {

		/*static Registrar<IReader, ReaderLSDyna, FE_FORMAT> registrarReaderLSDyna(FE_FORMAT::LS_DYNA);*/


		// ReaderLSDyna::CardEnum name
    template<>
		Tmpl_Enum<string, ReaderLSDyna::CardEnum>::instances_list 
			Tmpl_Enum<string, ReaderLSDyna::CardEnum>::s_instances;


		//const ReaderLSDyna::ReaderLSDyna::CardEnum ReaderLSDyna::ReaderLSDyna::CardEnum::card_title("TITLE");
		const ReaderLSDyna::CardEnum ReaderLSDyna::CardEnum::card_inc("INCLUDE");
		const ReaderLSDyna::CardEnum ReaderLSDyna::CardEnum::card_part("PART");
		const ReaderLSDyna::CardEnum ReaderLSDyna::CardEnum::card_node("NODE");
		const ReaderLSDyna::CardEnum ReaderLSDyna::CardEnum::card_elem_shell("ELEMENT_SHELL");
		const ReaderLSDyna::CardEnum ReaderLSDyna::CardEnum::card_elem_solid("ELEMENT_SOLID");
		const ReaderLSDyna::CardEnum ReaderLSDyna::CardEnum::card_end("END");
		const ReaderLSDyna::CardEnum ReaderLSDyna::CardEnum::card_groupnodes_add("SET_NODE_ADD");
		const ReaderLSDyna::CardEnum ReaderLSDyna::CardEnum::card_groupnodes("SET_NODE");
		const ReaderLSDyna::CardEnum ReaderLSDyna::CardEnum::card_groupparts("SET_PART");
		const ReaderLSDyna::CardEnum ReaderLSDyna::CardEnum::card_groupparts_add("SET_PART_ADD");
		const ReaderLSDyna::CardEnum ReaderLSDyna::CardEnum::card_contact("CONTACT");
		const ReaderLSDyna::CardEnum ReaderLSDyna::CardEnum::card_groupsegments("SET_SEGMENT");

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

		void ReaderLSDyna::readMesh(FEmodel* mesh, FileParts file, bool whole) {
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
				map<size_t, string> score;
				for ( ReaderLSDyna::CardEnum::const_iterator i = ReaderLSDyna::CardEnum::begin(); i != ReaderLSDyna::CardEnum::end(); ++i ) {
					//if (m_line.substr(1,(*i)->Get_Value().length())==(*i)->Get_Value()) {
					if ( m_line.find( (*i)->Get_Value()) == 1 ) {
						score[(*i)->Get_Value().length()]=(*i)->Get_Value();
					}
				}
				if (score.size()>0) {
					if (m_cardoption!=NULL)
						delete m_cardoption;
					m_cardoption = m_fac.Create( score.rbegin()->second);
					m_cardoption->setCard( m_line.substr(1, score.rbegin()->second.length()));
					m_line.erase(1, score.rbegin()->second.length());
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


		void ReaderLSDyna::read(FEmodel* mesh) {

			Node n;
			ElementSolid esolid;
			ElementShell eshell;
			ElementShellThick eshellt;
			Part p;
			ThickPropertie t;
			GroupNode gn;
			GroupPart gp;
			GroupSegment gs;

			// register factorycard
			FactoryCard::Register(ReaderLSDyna::CardEnum::card_inc.Get_Value(), new CardNoOpt) ;
			FactoryCard::Register(ReaderLSDyna::CardEnum::card_node.Get_Value(), new CardNoOpt) ;
			FactoryCard::Register(ReaderLSDyna::CardEnum::card_end.Get_Value(), new CardNoOpt) ;
			FactoryCard::Register(ReaderLSDyna::CardEnum::card_part.Get_Value(), new CardNoOpt) ;
			FactoryCard::Register(ReaderLSDyna::CardEnum::card_elem_solid.Get_Value(), new CardNoOpt) ;
			FactoryCard::Register(ReaderLSDyna::CardEnum::card_elem_shell.Get_Value(), new CardSingleOpt) ;
			FactoryCard::Register(ReaderLSDyna::CardEnum::card_groupnodes.Get_Value(), new CardGroupNode) ;
			FactoryCard::Register(ReaderLSDyna::CardEnum::card_groupnodes_add.Get_Value(), new CardNoImpl) ;
			FactoryCard::Register(ReaderLSDyna::CardEnum::card_groupparts.Get_Value(), new CardGroupPart) ;
			FactoryCard::Register(ReaderLSDyna::CardEnum::card_groupparts_add.Get_Value(), new CardNoImpl) ;
			FactoryCard::Register(ReaderLSDyna::CardEnum::card_groupsegments.Get_Value(), new CardGroupSegment) ;
			FactoryCard::Register(ReaderLSDyna::CardEnum::card_contact.Get_Value(), new CardContact) ;


			ifstream file(m_file.fullname(), ios::in);
			if(file.is_open())
			{
				m_stream=&file;

			}
			findNextCardEnum();
			while (!m_stream->eof()) {
				if (m_cardoption->getCard()==ReaderLSDyna::CardEnum::card_end.Get_Value()) {
					m_stream->close();
					break;
				}
				// ----- INCLUDE ------
				else if (m_cardoption->getCard()==ReaderLSDyna::CardEnum::card_inc.Get_Value()) {
					nextlineSkip();
					FileParts includefilepart=fileparts(m_line) ;
					if (includefilepart.path.empty()) {
						includefilepart.path = m_file.path;
					}
					mesh->readMesh( FE_FORMAT::LS_DYNA, includefilepart.fullname(), m_whole);
				}
				// ----- NODES ------
				else if (m_cardoption->getCard()==ReaderLSDyna::CardEnum::card_node.Get_Value()) {
					nextlineSkip();
					while (!isCardLine()) {
						n.read( this, mesh);
						nextlineSkip();
					}
				}
				// ----- ELEMENT SOLID ------
				else if (m_cardoption->getCard()==ReaderLSDyna::CardEnum::card_elem_solid.Get_Value()) {
					nextlineSkip();
					while (!isCardLine()) {
						esolid.read(this, mesh);
						nextlineSkip();
					}
				}
				// ----- ELEMENT SHELL ------
				else if (m_cardoption->getCard()==ReaderLSDyna::CardEnum::card_elem_shell.Get_Value()) {
					if (m_cardoption->nopt()==0) {
						nextlineSkip();
						while (!isCardLine()) {
							eshell.read(this, mesh);
							nextlineSkip();
						}
					}
					else {
						if (m_cardoption->getOption(1)=="THICKNESS") {
							nextlineSkip();
							while (!isCardLine()) {
								eshellt.read(this, mesh);
								nextlineSkip();
								t.setId( eshellt.getId());
								t.read(this, mesh);
								nextlineSkip();
							}
						}
					}
				}
				// ----- PART ------
				else if (m_cardoption->getCard()==ReaderLSDyna::CardEnum::card_part.Get_Value()) {
					nextlineSkip();
					p.read(this, mesh);
				}
				// ----- GROUP NODES------
				else if (m_whole && m_cardoption->getCard()==ReaderLSDyna::CardEnum::card_groupnodes.Get_Value()) {
					gn.read( this, mesh);
				}
				// ----- GROUP PARTS------
				else if (m_whole && m_cardoption->getCard()==ReaderLSDyna::CardEnum::card_groupparts.Get_Value()) {
					gp.read( this, mesh); 
				}
				// ----- GROUP SEGMENTS------
				else if (m_whole && m_cardoption->getCard()==ReaderLSDyna::CardEnum::card_groupsegments.Get_Value()) {
					gs.read( this, mesh); 
				}
				// ----- CONTACT------
				else if (m_whole && m_cardoption->getCard()==ReaderLSDyna::CardEnum::card_contact.Get_Value()) {
					m_cardoption->print();
				}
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






		void ReaderLSDyna::read( ElementSolid* element) {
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
			if (curtype.Get_Value()==ElementType::ELT_UNDEFINED.Get_Value())
				cout << "ELT_UNDEFINED" << endl;
			element->setType(curtype);
			element->setId( eid);
			element->setElement( vid);
			element->setPid( pid);
		}

		void ReaderLSDyna::read( ElementShell* element) {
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
			element->setPid( pid);
		}

		void ReaderLSDyna::read( ElementShellThick* element) {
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
			element->setPid( pid);
		}

		void ReaderLSDyna::read( Part* part) {	
			if (m_line.length() <80) {// supppose it is the title
				part->setName( m_line.c_str());
				nextlineSkip();
			}
			else
				part->setName( "Undefined");
			// next line: $      PID     SECID       MID     EOSID      HGID      GRAV    ADPOPT      TMID
			Id pid;
			stringstream  ssline( m_line );
			ssline >> setw(10) >> pid;
			// add part info
			part->setId( pid);
		}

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
