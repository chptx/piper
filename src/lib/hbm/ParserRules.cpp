#include "ParserRules.h"

#include "xmlTools.h"
#include "FEModel.h"

#include <iostream>
#include <fstream>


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


		Parser::Parser(const std::string file) {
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
					string cur=element->Value();
					if (cur == "componentNode")
						m_kw_node.push_back( element->GetText());
					else if (cur == "componentElement1D")
						m_kw_elem1d.push_back( element->GetText());
					else if (cur == "componentElement2D")
						m_kw_elem2d.push_back( element->GetText());
					else if (cur == "componentElement3D")
						m_kw_elem3d.push_back( element->GetText());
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

		vector<string> Parser::parsefile(  FEModel* femodel, const std::string filename) {
			vector<string> incfiles;
			//
			boost::filesystem::path modelFilePath(filename);
			m_parserPath = modelFilePath.parent_path().string();
			m_parserfile= modelFilePath.filename().string();
			//

			ifstream file(modelFilePath.string(), ios::in);
			if(!file.is_open())
			{
				//TODO: normally can not append as existence is checked in context...but may be required for system problem...ask!!
				return incfiles;
			}
			m_stream=&file;
			bool spykw;
			while (!m_stream->eof()) {
				spykw = getnextkeyword(); //ok, we are at keyword with rule parsing and a request
				// 
				if (spykw) { // apply the rule for this keyword
					string curincfile = m_keywordrules[m_curkw].applyRules( this, femodel);
					if (curincfile.length()>0) {
						boost::filesystem::path modelIncPath(curincfile);
						if (!modelIncPath.has_parent_path())
							curincfile = modelFilePath.parent_path().string() + "/" + curincfile;
						incfiles.push_back( curincfile);
					}
				}
			}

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

		bool Parser::findInCurrentLine(std::string& str) const {
			std::size_t found = m_line.find(str); 
			if (found!=std::string::npos)
				return true;
			else
				return false;
		}


		string KeywordParser::applyRules(Parser* p, FEModel* femodel) {
			// map local variables
			map<string, VarBase*> map_localvar;
			string incfile="";
			// apply sequatially actions
			for (vector<ParseAction>::const_iterator ita=m_action.begin(); ita!=m_action.end(); ++ita) {
				ParseAction::BLOCK_TYPE type = ita->getBlockType();
				if (type == ParseAction::BLOCK_TYPE::REPETITION) {
					int repeat = ita->getRepeat();
					for(int r=0; r<repeat; r++) {
						ita->applyAction( p, map_localvar);
						incfile = ita->manipulateObject(p, femodel, map_localvar, m_keyword);
					}
				}
				else if (type == ParseAction::BLOCK_TYPE::END_BLOCK) {
					string end = ita->getEndBlock();
					bool spy=true;
					while(spy) {
						spy = ita->applyAction( p, map_localvar, end);
						if (spy)
							incfile = ita->manipulateObject(p, femodel, map_localvar, m_keyword);
					}
				}

			}
			return incfile;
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

		bool ParseAction::applyAction(Parser* p,  map<string, VarBase*>& localvar, string end) const {
			//apply rules
			bool spy=true;
			for (vector<ParsingRule*>::const_iterator itr=m_rule.begin(); itr!=m_rule.end(); ++itr) {
				spy = (*itr)->applyRule(  p,  localvar, end);
				if (!spy)
					break;
			}
			return spy;
		}

		string ParseAction::manipulateObject(Parser* p, FEModel* femodel,  map<string, VarBase*>& localvar, string& kw) const {
			string incfile="";
			for (vector<Object>::const_iterator ito=m_object.begin(); ito!=m_object.end(); ++ito) {
				if(ito->m_object == "ObjectModelFile") {
					for (vector<string>::const_iterator itm=ito->m_method_order.begin(); itm!=ito->m_method_order.end(); ++itm) {
						if (*itm =="setFile") {
							set<string> curinput = ito->m_method_input.at(*itm) ;
							incfile = localvar[*curinput.begin()]->get<string>(0);
						}
					}
				}

				else if (ito->m_object == "Node") {
					Node* curnode;
					for (vector<string>::const_iterator itm=ito->m_method_order.begin(); itm!=ito->m_method_order.end(); ++itm) {
						if (*itm =="setNodeId") {
							set<string> curinput = ito->m_method_input.at(*itm) ;
							Id nid = localvar[*curinput.begin()]->get<Id>(0);
							Id id = Node::getIdfromIdFormat( IdFormat(kw, nid)) ;
							curnode=femodel->get<Node>( id);
							if (curnode==nullptr) {								
								curnode=new Node();
								curnode->setId( id);
								femodel->set( curnode);
								delete curnode;
								curnode=femodel->get<Node>( id);
							}
						}
						else if (*itm =="setCoord") {
							set<string> curinput = ito->m_method_input.at(*itm) ;
							vector<double> coord = localvar[*curinput.begin()]->get<double>();
							curnode->setCoord( coord[0], coord[1], coord[2]);
						}
					}
				}

				else if (ito->m_object == "Element3D") {
					Element3D* curelem;
					for (vector<string>::const_iterator itm=ito->m_method_order.begin(); itm!=ito->m_method_order.end(); ++itm) {
						if (*itm =="setElemId") {							
							set<string> curinput = ito->m_method_input.at(*itm) ;
							Id eid = localvar[*curinput.begin()]->get<Id>(0);
							Id id = Element3D::getIdfromIdFormat( IdFormat(kw, eid)) ;
							curelem=femodel->get<Element3D>( id);
							if (curelem==nullptr) {								
								curelem=new Element3D();
								curelem->setId( id);
								femodel->set( curelem);
								delete curelem;
								curelem=femodel->get<Element3D>( id);
							}						}
						else if (*itm =="setElemDef") {
							set<string> curinput = ito->m_method_input.at(*itm) ;
							vector<Id> elem = localvar[*curinput.begin()]->get<Id>();
							int n=uniqueValue<Id>(elem);
							curelem->setType( getSolidTypeFromN( n));
							// get piper for nid
							vector<Id> elemid;
							for(vector<Id>::const_iterator it=elem.begin(); it!=elem.end(); ++it) 
								elemid.push_back( Node::getIdfromIdFormat( p->m_kw_node[0], *it));
							curelem->setElement( elemid);
							femodel->set( curelem);
						}
					}
				}

				else if (ito->m_object == "Element2D") {
					Element2D* curelem;
					for (vector<string>::const_iterator itm=ito->m_method_order.begin(); itm!=ito->m_method_order.end(); ++itm) {
						if (*itm =="setElemId") {
							set<string> curinput = ito->m_method_input.at(*itm) ;
							Id eid = localvar[*curinput.begin()]->get<Id>(0);
							Id id = Element2D::getIdfromIdFormat( IdFormat(kw, eid)) ;
							curelem=femodel->get<Element2D>( id);
							if (curelem==nullptr) {								
								curelem=new Element2D();
								curelem->setId( id);
								femodel->set( curelem);
								delete curelem;
								curelem=femodel->get<Element2D>( id);
							}					
						}
						else if (*itm =="setElemDef") {
							set<string> curinput = ito->m_method_input.at(*itm) ;
							vector<Id> elem = localvar[*curinput.begin()]->get<Id>();
							int n=uniqueValue<Id>(elem);
							curelem->setType( getShellTypeFromN( n));
							// get piper for nid
							vector<Id> elemid;
							for(vector<Id>::const_iterator it=elem.begin(); it!=elem.end(); ++it) 
								elemid.push_back( Node::getIdfromIdFormat( p->m_kw_node[0], *it));
							curelem->setElement( elemid);
							femodel->set( curelem);
						}
					}
				}

				else if (ito->m_object == "Element1D") {
					Element1D* curelem;
					for (vector<string>::const_iterator itm=ito->m_method_order.begin(); itm!=ito->m_method_order.end(); ++itm) {
						if (*itm =="setElemId") {
							set<string> curinput = ito->m_method_input.at(*itm) ;
							Id eid = localvar[*curinput.begin()]->get<Id>(0);
							Id id = Element1D::getIdfromIdFormat( IdFormat(kw, eid)) ;
							curelem=femodel->get<Element1D>( id);
							if (curelem==nullptr) {								
								curelem=new Element1D();
								curelem->setId( id);
								femodel->set( curelem);
								delete curelem;
								curelem=femodel->get<Element1D>( id);
							}			
						}
						else if (*itm =="setElemDef") {
							set<string> curinput = ito->m_method_input.at(*itm) ;
							vector<Id> elem = localvar[*curinput.begin()]->get<Id>();
							curelem->setType( ElementType::ELT_BAR);
							// get piper for nid
							vector<Id> elemid;
							for(vector<Id>::const_iterator it=elem.begin(); it!=elem.end(); ++it) 
								elemid.push_back( Node::getIdfromIdFormat( p->m_kw_node[0], *it));
							curelem->setElement( elemid);
							femodel->set( curelem);
						}
					}
				}

				else if (ito->m_object == "GroupElements1D") {
					GroupElements1D* curgroup;
					for (vector<string>::const_iterator itm=ito->m_method_order.begin(); itm!=ito->m_method_order.end(); ++itm) {
						if (*itm =="setGroupId") {
							set<string> curinput = ito->m_method_input.at(*itm) ;
							Id gid = localvar[*curinput.begin()]->get<Id>(0);
							Id id = GroupElements1D::getIdfromIdFormat( IdFormat(kw, gid)) ;
							curgroup=femodel->get<GroupElements1D>( id);
							if (curgroup==nullptr) {								
								curgroup=new GroupElements1D();
								curgroup->setId( id);
								femodel->set( curgroup);
								delete curgroup;
								curgroup=femodel->get<GroupElements1D>( id);
							}
						}
						else if (*itm =="AddInGroup") {
							set<string> curinput = ito->m_method_input.at(*itm) ;
							Id eid = localvar[*curinput.begin()]->get<Id>(0);
							// get corresponding piper Id
							//if source source, we have to earch with current kw
							Id id;
							if (find(ito->m_method_order.begin(), ito->m_method_order.end(), "source")==ito->m_method_order.end()) {
								id=Element3D::getIdfromIdFormat( IdFormat(kw, eid));
							}
							else {

							}
							curgroup->addInGroup( id);
							femodel->set( curgroup);
						}
					}
				}

				else if (ito->m_object == "GroupElements2D") {
					GroupElements2D* curgroup;
					for (vector<string>::const_iterator itm=ito->m_method_order.begin(); itm!=ito->m_method_order.end(); ++itm) {
						if (*itm =="setGroupId") {
							set<string> curinput = ito->m_method_input.at(*itm) ;
							Id gid = localvar[*curinput.begin()]->get<Id>(0);
							Id id = GroupElements2D::getIdfromIdFormat( IdFormat(kw, gid)) ;
							curgroup=femodel->get<GroupElements2D>( id);
							if (curgroup==nullptr) {								
								curgroup=new GroupElements2D();
								curgroup->setId( id);
								femodel->set( curgroup);
								delete curgroup;
								curgroup=femodel->get<GroupElements2D>( id);
							}
						}
						else if (*itm =="AddInGroup") {
							set<string> curinput = ito->m_method_input.at(*itm) ;
							Id eid = localvar[*curinput.begin()]->get<Id>(0);
							// get corresponding piper Id
							//if source source, we have to earch with curre kw associate with element type
							Id id;
							if (find(ito->m_method_order.begin(), ito->m_method_order.end(), "source")==ito->m_method_order.end()) {
								for(vector<string>::const_iterator it=p->m_kw_elem2d.begin(); it!=p->m_kw_elem2d.end(); ++it) {
									if (Element2D::isRegisteredIdFormat(IdFormat(*it, eid))) {
										id=Element2D::getIdfromIdFormat( IdFormat(*it, eid));
										break;
									}
								}
							}
							else {

							}
							curgroup->addInGroup( id);
							femodel->set( curgroup);
						}
					}
				}

				else if (ito->m_object == "GroupElements3D") {
					GroupElements3D* curgroup;
					for (vector<string>::const_iterator itm=ito->m_method_order.begin(); itm!=ito->m_method_order.end(); ++itm) {
						if (*itm =="setGroupId") {
							set<string> curinput = ito->m_method_input.at(*itm) ;
							Id gid = localvar[*curinput.begin()]->get<Id>(0);
							Id id = GroupElements3D::getIdfromIdFormat( IdFormat(kw, gid)) ;
							curgroup=femodel->get<GroupElements3D>( id);
							if (curgroup==nullptr) {								
								curgroup=new GroupElements3D();
								curgroup->setId( id);
								femodel->set( curgroup);
								delete curgroup;
								curgroup=femodel->get<GroupElements3D>( id);
							}
						}
						else if (*itm =="AddInGroup") {
							set<string> curinput = ito->m_method_input.at(*itm) ;
							Id eid = localvar[*curinput.begin()]->get<Id>(0);
							// get corresponding piper Id
							//if source source, we have to earch with current kw
							Id id;
							if (find(ito->m_method_order.begin(), ito->m_method_order.end(), "source")==ito->m_method_order.end()) {
								id=Element3D::getIdfromIdFormat( IdFormat(kw, eid));
							}
							else {

							}
							curgroup->addInGroup( id);
							femodel->set( curgroup);
						}
					}
				}


			}
			return incfile;
		}

		ParseAction::~ParseAction() {
			//for(vector<ParsingRule*>::iterator it=m_rule.begin(); it!=m_rule.end(); ++it) {
			//	delete *it;
			//}
			m_rule.clear();
		}

		ParseAction::ParseAction(const ParseAction &other) {
			this->m_block = other.m_block;
			this->m_repeat = other.m_repeat;
			this->m_idblock = other.m_idblock;
			this->m_endblock = other.m_endblock;
			//
			for (vector<ParsingRule*>::const_iterator it=other.m_rule.begin(); it!=other.m_rule.end(); ++it) {
				//this->m_rule.push_back( new ParsingRule( *(*it)));
				this->m_rule.push_back( *it);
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
					//this->m_rule.push_back( new ParsingRule( *(*it)));
					this->m_rule.push_back( *it);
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
					curobj.m_object=object;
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

		bool ParsingRuleLine::applyRule( Parser* p,  map<string, VarBase*>& localvar, string end) const {
			// apply the offsetline
			for (int n=0; n<m_offsetline; n++) 
				p->nextlineSkip();
			if (end.length()>0 && p->findInCurrentLine( end)) 
				return false;
			else {
				// apply catching rule
				stringstream ss(p->getCurLine());
				for (vector<string>::const_iterator itv=m_order.begin(); itv!=m_order.end(); ++itv)  {
					catchParameterValue( m_var.at(*itv), ss, localvar);
				}
				return true;
			}
		}

		bool ParsingRuleSKip::applyRule(  Parser* p,  std::map<std::string, VarBase*>& localvar, string end) const {
			p->nextlineSkip();
			return true;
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


		void catchParameterValue( const ParseLine& pl, std::stringstream& ss, std::map<std::string, VarBase*>& local) {

			if (pl.length()>0) // fiexed format
				if (pl.type()=="UIpos") {
					Var<unsigned int>* curvar = new Var<unsigned int>();
					catchParameterValueinLineFixeFormat(ss, curvar, pl.offset(), pl.length(), pl.repeat());
					local[pl.var()] = curvar;
				}
				else if (pl.type()=="UI") {
					Var<unsigned int>* curvar = new Var<unsigned int>();
					catchParameterValueinLineFixeFormat(ss, curvar, pl.offset(), pl.length(), pl.repeat());
					local[pl.var()] = curvar;
				}
				else if (pl.type()=="F") {
					Var<double>* curvar = new Var<double>();
					catchParameterValueinLineFixeFormat(ss, curvar, pl.offset(), pl.length(), pl.repeat());
					local[pl.var()] = curvar;
				}
				else if (pl.type()=="C") {
					Var<string>* curvar = new Var<string>();
					catchParameterValueinLineFixeFormat(ss, curvar, pl.offset(), pl.length(), pl.repeat());
					local[pl.var()] = curvar;
				}
				else {
					//TODO: separator format
				}
		}

	}
}
