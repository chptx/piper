#include "ParserRules.h"

#include "xmlTools.h"
#include "FEModel.h"
#include "Metadata.h"

#include <iostream>
#include <fstream>
#include <algorithm>

#include <boost/filesystem.hpp>

//#ifdef __linux__  
//#define _stricmp strcasecmp
//#endif

using namespace std;
namespace piper {
	namespace hbm {
		namespace parser {
			void Association::setId(const set<Id>& id) {
				m_id=id;
			}



			void AssociationEntity::parseXml( tinyxml2::XMLElement* element) {
				type = TYPE::ENTITY;
				name = element->Attribute("name");
				kw=element->FirstChildElement("keyword")->GetText();
				if (element->FirstChildElement("id"))
					parseIds( m_id, element->FirstChildElement("id"));
				if (name=="Auto")
					setAuto();
			}

			void AssociationEntity::fillMetadata( Metadata& metadata, FEModel* femodel) {
				Entity newentity( name);
				// based on keyword, get type of mesh component
				if (meshcomp==Parser::MESHCOMP::GELEMENT1D) {
					for (set<Id>::const_iterator it=m_id.begin(); it!=m_id.end(); ++it) {
						if (GroupElements1D::isRegisteredIdFormat( IdFormat(kw, *it)))
							newentity.groupElement1D.insert( GroupElements1D::getIdfromIdFormat( IdFormat(kw, *it)));
					}
				}
				else if (meshcomp==Parser::MESHCOMP::GELEMENT2D) {
					for (set<Id>::const_iterator it=m_id.begin(); it!=m_id.end(); ++it) {
						if (GroupElements2D::isRegisteredIdFormat( IdFormat(kw, *it)))
							newentity.groupElement2D.insert( GroupElements2D::getIdfromIdFormat( IdFormat(kw, *it)));
					}
				}
				else if (meshcomp==Parser::MESHCOMP::GELEMENT3D) {
					for (set<Id>::const_iterator it=m_id.begin(); it!=m_id.end(); ++it) {
						if (GroupElements3D::isRegisteredIdFormat( IdFormat(kw, *it)))
							newentity.groupElement3D.insert( GroupElements3D::getIdfromIdFormat( IdFormat(kw, *it)));
					}
				}
				else if (meshcomp==Parser::MESHCOMP::GNODE) {
					for (set<Id>::const_iterator it=m_id.begin(); it!=m_id.end(); ++it) {
						if (GroupNode::isRegisteredIdFormat( IdFormat(kw, *it)))
							newentity.groupNode.insert( GroupNode::getIdfromIdFormat( IdFormat(kw, *it)));
					}
				}
				else if (meshcomp==Parser::MESHCOMP::GGROUP) {
					for (set<Id>::const_iterator it=m_id.begin(); it!=m_id.end(); ++it) {
						if (GroupGroups::isRegisteredIdFormat( IdFormat(kw, *it))) {
							Id curid = GroupGroups::getIdfromIdFormat( IdFormat(kw, *it));
							set<Id> vgid=femodel->get<GroupGroups>( curid)->get();
							for(set<Id>::const_iterator itg=vgid.begin(); itg!=vgid.end(); ++itg) {
								if (femodel->idExist<GroupNode>( *itg))
									newentity.groupNode.insert( *itg);
								else if (femodel->idExist<GroupElements1D>(*itg))
									newentity.groupElement1D.insert( *itg);
								else if (femodel->idExist<GroupElements2D>( *itg))
									newentity.groupElement2D.insert( *itg);
								else if (femodel->idExist<GroupElements3D>( *itg))
									newentity.groupElement3D.insert( *itg);
							}
						}
					}
				}
				metadata.addEntity( newentity);
			}

			//bool Parser::hasAssociation(const string& kw) const {
			//	for (AssociationCont::const_iterator it=m_ass.begin(); it!=m_ass.end(); ++it) {
			//		if (*it->
			//	}
			//	return !(m_ass.find( kw) == m_ass.end());
			//}



			void AssociationLandmarks::parseXml( tinyxml2::XMLElement* element) {
				type = TYPE::LANDMARK;
				name = element->Attribute("name");
				string typelandmark =element->Attribute("type");
				if (typelandmark=="point") 
					m_typelandmark = Landmark::LandmarkType::LANDMARK_POINT;
				else if (typelandmark=="barycenter") 
					m_typelandmark = Landmark::LandmarkType::LANDMARK_BARYCENTER;
				else if (typelandmark=="sphere") 
					m_typelandmark = Landmark::LandmarkType::LANDMARK_SPHERE;
				else {
					cerr<< "Invalid type for lanfmark :" << name << "." << endl;
					return;
				}
				kw=element->FirstChildElement("keyword")->GetText();
				if (element->FirstChildElement("id"))
					parseIds( m_id, element->FirstChildElement("id"));
				if (name=="Auto")
					setAuto();
			}

			void AssociationLandmarks::fillMetadata( Metadata& metadata, FEModel* femodel) {

				// landmarks are group of nodes
				if (meshcomp!=Parser::MESHCOMP::GNODE) {
					cerr<< "Invalid mesh componenent for lanfmark :" << name << ". Landmark is a group of node" << endl;
					return;
				}
				SId idgn;
				for (set<Id>::const_iterator it=m_id.begin(); it!=m_id.end(); ++it) {
					if (GroupNode::isRegisteredIdFormat( IdFormat(kw, *it)))
						idgn.insert( GroupNode::getIdfromIdFormat( IdFormat(kw, *it)));
				}
				Landmark newlandmark( name, m_typelandmark, idgn);
				metadata.addLandmark( newlandmark);
			}

			void Parser::addAssociation( Association* ass) {
				m_ass.push_back( ass);
			}



			bool Parser::addKeywordParser( const KeywordParser kp) {
				if ( m_keywordrules.find(kp.getKeyword()) == m_keywordrules.end() ) {
					m_keywordrules[kp.getKeyword()] = kp;
					return true;
				}
				else
					return false;
			}

			const KeywordParser* Parser::getKeywordParser( const string& str) const {
				const KeywordParser* kp=nullptr;
				if ( m_keywordrules.find( str) == m_keywordrules.end() ) 
					kp=&(m_keywordrules.find( str)->second);
				return kp;

			}

			Parser::Parser(const string file) {
				tinyxml2::XMLDocument model;
				model.LoadFile(file.c_str());
				if (model.Error()) {
					cerr << "[FAILED] Load model file: " << file << endl;
					if(model.ErrorName())    cerr << model.ErrorName() << endl;
					if(model.GetErrorStr1()) cerr << model.GetErrorStr1() << endl;
					if(model.GetErrorStr2()) cerr << model.GetErrorStr2() << endl;
					return;
				}

				tinyxml2::XMLElement* element;

				// source
				boost::filesystem::path modelFilePath(file);
				m_parserPath = modelFilePath.parent_path().string();
				m_parserfile= modelFilePath.filename().string();

				//get formatinformation
				formatinfo.format= model.FirstChildElement("parsing")->FirstChildElement("formatInformation")->Attribute("format");
				formatinfo.commcar = model.FirstChildElement("parsing")->FirstChildElement("formatInformation")->FirstChildElement("comment")->GetText();
				if (model.FirstChildElement("parsing")->FirstChildElement("formatInformation")->FirstChildElement("include")!=nullptr)
					formatinfo.inckw = model.FirstChildElement("parsing")->FirstChildElement("formatInformation")->FirstChildElement("include")->GetText();

				if (model.FirstChildElement("parsing")->FirstChildElement("formatInformation")->FirstChildElement("separator")!=nullptr) {
					element = model.FirstChildElement("parsing")->FirstChildElement("formatInformation")->FirstChildElement("separator");
					while(element!=nullptr) {
						string cursep =element->GetText();
						if ( cursep=="ws")
							formatinfo.separator+= ' ';
						else
							formatinfo.separator+= cursep;
						element = element->NextSiblingElement("separator");
					}
				}
				//Get Mesh Association
				hasmesh=false;
				if (model.FirstChildElement("parsing")->FirstChildElement("mesh")!=nullptr) {
					hasmesh=true;
					element = model.FirstChildElement("parsing")->FirstChildElement("mesh")->FirstChildElement("component")->FirstChildElement();
					while(element!=nullptr) {
						//keywordlist.insert( element->GetText());
						string cur=element->Value();
						set<string>  setkw;
						if (cur == "componentNode") {
							parseNames(setkw, element);
							meshcomp[MESHCOMP::NODE] = setkw;
						}
						else if (cur == "componentElement1D") {
							parseNames(setkw, element);
							meshcomp[MESHCOMP::ELEMENT1D] = setkw;
						}
						else if (cur == "componentElement2D") {
							parseNames(setkw, element);
							meshcomp[MESHCOMP::ELEMENT2D] = setkw;
						}
						else if (cur == "componentElement3D") {
							parseNames(setkw, element);
							meshcomp[MESHCOMP::ELEMENT3D] = setkw;
						}
						else if (cur == "componentGNode") {
							parseNames(setkw, element);
							meshcomp[MESHCOMP::GNODE] = setkw;
						}
						else if (cur == "componentFrame") {
							parseNames(setkw, element);
							meshcomp[MESHCOMP::FRAME] = setkw;
						}
						else if (cur == "componentGElement1D") {
							parseNames(setkw, element);
							meshcomp[MESHCOMP::GELEMENT1D] = setkw;
						}
						else if (cur == "componentGElement2D") {
							parseNames(setkw, element);
							meshcomp[MESHCOMP::GELEMENT2D] = setkw;
						}
						else if (cur == "componentGElement3D") {
							parseNames(setkw, element);
							meshcomp[MESHCOMP::GELEMENT3D] = setkw;
						}
						else if (cur == "componentGGroup") {
							parseNames(setkw, element);
							meshcomp[MESHCOMP::GGROUP] = setkw;
						}
						else if (cur == "componentJoint") {
							parseNames(setkw, element);
							meshcomp[MESHCOMP::JOINT] = setkw;
						}
						element = element->NextSiblingElement();
					}
					if ( model.FirstChildElement("parsing")->FirstChildElement("mesh")->FirstChildElement( "elementOrdering") != nullptr) {
						element = model.FirstChildElement("parsing")->FirstChildElement("mesh")->FirstChildElement( "elementOrdering")->FirstChildElement();
						while(element!=nullptr) {
							string curtype=element->Value();
							if (curtype == "hexa")
								parseIds(elementordering[ELT_TYPE::ELT_HEXA], element);
							else if (curtype == "penta")
								parseIds(elementordering[ELT_TYPE::ELT_PENTA], element);
							else if (curtype == "pyra")
								parseIds(elementordering[ELT_TYPE::ELT_PYRA], element);
							else if (curtype == "tetra")
								parseIds(elementordering[ELT_TYPE::ELT_TETRA], element);
							else if (curtype == "quad")
								parseIds(elementordering[ELT_TYPE::ELT_QUAD], element);
							else if (curtype == "tri")
								parseIds(elementordering[ELT_TYPE::ELT_TRI], element);
							element = element->NextSiblingElement();
						}
					}
				}

				// get association
				element = model.FirstChildElement("parsing")->FirstChildElement("association")->FirstChildElement(); //association is mandatory
				while (element!=nullptr) {// asso for piper entity
					string cur=element->Value();
					if (cur == "entity") {// asso for piper entity
						AssociationEntity* newass=new AssociationEntity();
						newass->parseXml( element);
						newass->setMeshComp( getMeshComp( newass->kw));
						addAssociation( newass);
					}
					if (cur == "landmarks" ){ //asso for landmark entity
						AssociationLandmarks* newass=new AssociationLandmarks();
						newass->parseXml( element);
						newass->setMeshComp( getMeshComp( newass->kw));
						addAssociation( newass);
					}
					element = element->NextSiblingElement();
				}





				// get rules for each keyword
				element = model.FirstChildElement("parsing")->FirstChildElement("parse");
				while(element!=nullptr) {

					KeywordParser kp;
					kp.parseXml( element);

					if (!addKeywordParser( kp))
						cerr << "[WARNING] Rules already defined for the Keyword: " << kp.getKeyword() << endl;
					element = element->NextSiblingElement("parse");

				}

			}

			Parser::MESHCOMP Parser::getMeshComp(const string& kw) const {
				for(MeshCompCont::const_iterator it=meshcomp.begin(); it!=meshcomp.end(); ++it) {
					if (it->second.find( kw) != it->second.end())
						return it->first;
				}
			}


			Parser::~Parser() {
				for (AssociationCont::iterator it=m_ass.begin(); it!=m_ass.end(); ++it) {
					delete *it;
				}
				m_ass.clear();
				m_autoass.clear();
			}

			void Parser::autoAss::clear() {
				for(map<string, vector<VarBase*>>::iterator it=m_linkvar.begin(); it!=m_linkvar.end(); ++it)
					parser::clear( it->second); 
				m_linkvar.clear();
				for(map<string, vector<VarBase*>>::iterator it=m_linkvarauto.begin(); it!=m_linkvarauto.end(); ++it)
					parser::clear( it->second); 
				m_linkvarauto.clear();
			}

			void Parser::addAutoAss( const string& kw, const vector<VarBase*>& var, const vector<VarBase*>& varauto) {
				if (m_autoass.m_linkvar.find(kw) == m_autoass.m_linkvar.end()) {
					vector<VarBase*> v;
					m_autoass.m_linkvar[kw]=v;
					m_autoass.m_linkvarauto[kw]=v;
				}
				vector<VarBase*> tmp = deepCopyVptr( var);
				m_autoass.m_linkvar[kw].insert( m_autoass.m_linkvar[kw].end(), tmp.begin(), tmp.end()) ;
				vector<VarBase*> tmp2 = deepCopyVptr( varauto);
				//tmp2 = deepCopyVptr( varauto);
				m_autoass.m_linkvarauto[kw].insert( m_autoass.m_linkvarauto[kw].end(), tmp2.begin(), tmp2.end()) ;
			}


			//Parser::Parser(const Parser &other) {

			//}
			//Parser& Parser::operator= (const Parser &other) {

			//}


			vector<string> Parser::parsefile(  FEModel* femodel, const string filename, OPTION option) {
				vector<string> incfiles;
				// get keyword to parser regarding option
				keywordlist.clear();
				keywordlist.insert( formatinfo.inckw);
				if (option==OPTION::MESH_ONLY) {
					keywordlist.insert(meshcomp[MESHCOMP::NODE].begin(), meshcomp[MESHCOMP::NODE].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::ELEMENT1D].begin(), meshcomp[MESHCOMP::ELEMENT1D].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::ELEMENT2D].begin(), meshcomp[MESHCOMP::ELEMENT2D].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::ELEMENT3D].begin(), meshcomp[MESHCOMP::ELEMENT3D].end()); 
				}
				else if (option==OPTION::DECLA_ONLY) { // TODO: here emulate file with metadata in Vendorformat
					keywordlist.insert(meshcomp[MESHCOMP::GNODE].begin(), meshcomp[MESHCOMP::GNODE].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::GELEMENT1D].begin(), meshcomp[MESHCOMP::GELEMENT1D].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::GELEMENT2D].begin(), meshcomp[MESHCOMP::GELEMENT2D].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::GELEMENT3D].begin(), meshcomp[MESHCOMP::GELEMENT3D].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::GGROUP].begin(), meshcomp[MESHCOMP::GGROUP].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::FRAME].begin(), meshcomp[MESHCOMP::FRAME].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::JOINT].begin(), meshcomp[MESHCOMP::JOINT].end()); 
				}

				//check if rules exist for all keywords to parse
				for (set<string>::const_iterator it=keywordlist.begin(); it!=keywordlist.end(); ++it) {
					if (m_keywordrules.find(*it) == m_keywordrules.end()) {
						cerr << "[FAILED] Parse model file: " << endl;
						cerr << "Missing rules for Keyword: " << *it << endl;
						return incfiles;
					}
				}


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
				while  (getnextkeyword()) {
					//spykw = getnextkeyword(); //ok, we are at keyword with rule parsing and a request
					// 
					//if (spykw) { // apply the rule for this keyword
					if (m_curkw=="*DEFINE_COORDINATE_NODES")
						int a = 1;
					vector<string> curincfile = m_keywordrules[m_curkw].applyRules( this, femodel);
					if (curincfile.size()>0) {
						for(vector<string>::const_iterator it=curincfile.begin(); it!=curincfile.end(); ++it) {
							boost::filesystem::path modelIncPath(*it);
							string tmp;
							if (!modelIncPath.has_parent_path())
								tmp = modelFilePath.parent_path().string() + "/" + *it;
							else tmp=*it;
							incfiles.push_back( tmp);
						}						
					}
					//}
				}

				return incfiles;
			}

			void Parser::fillMetadata( FEModel* femodel, Metadata& metadata) {
				//Distributed association in auto mode
				vector< Association*> vass;
				for (AssociationCont::const_iterator it=m_ass.begin(); it!=m_ass.end(); ++it) {
					if((*it)->isAuto()) {
						string asskw=(*it)->kw;
						vector<VarBase*> vid=m_autoass.m_linkvar[asskw];
						vector<VarBase*> vname=m_autoass.m_linkvarauto[asskw];
						vector<VarBase*>::const_iterator itid=vid.begin();
						for (vector<VarBase*>::const_iterator itname=vname.begin(); itname!=vname.end(); ++itname) {
							if ((*it)->type==Association::TYPE::ENTITY) {
								AssociationEntity* newass=new AssociationEntity();
								newass->setMeshComp( getMeshComp( asskw));
								newass->name=(*itname)->get<string>(0);
								newass->kw=asskw;
								set<Id> tmpid( (*itid)->get<Id>().begin(), (*itid)->get<Id>().end());
								newass->setId( tmpid);
								vass.push_back( newass);
								++itid;
							}
							else if ((*it)->type==Association::TYPE::LANDMARK) {
								AssociationLandmarks* newass=new AssociationLandmarks();
								newass->setMeshComp( getMeshComp( asskw));
								newass->name=(*itname)->get<string>(0);
								newass->kw=asskw;
								set<Id> tmpid( (*itid)->get<Id>().begin(), (*itid)->get<Id>().end());
								newass->setId( tmpid);
								vass.push_back( newass);
								++itid;
							}
						}
					}
				}
				//
				if(vass.size()>1) {
					for (vector< Association*>::const_iterator it=vass.begin(); it!=vass.end(); ++it)
						addAssociation( *it);
				}

				//
				for (AssociationCont::const_iterator it=m_ass.begin(); it!=m_ass.end(); ++it) {
					if(!(*it)->isAuto())
						(*it)->fillMetadata( metadata, femodel);
				}
			}


			bool Parser::getnextkeyword() {
				while (!m_stream->eof()) {
					//while ( !spy) {
					if (!isRequestedkeyword()) {
						nextlineSkip();
						if (m_stream->eof() && isRequestedkeyword()) {
							return true;
						}
					}
					else {
						//cout << m_line << endl;
						return true;//here a card to read
					}
				}
				return false;
			}


			void Parser::nextlineSkip() {
				getline_skipcomments(*m_stream, m_line, formatinfo.commcar);
			}

			bool Parser::isRequestedkeyword() {
				m_curkw.clear();
				bool spy=false;
				keywordcont::const_iterator itk;
				map<size_t, string> score;
				for (itk=keywordlist.begin(); itk!=keywordlist.end(); ++itk) {
					string curkw = *itk;
					if ( m_line.find( curkw) == 0 ) {
						score[curkw.length()]=*itk;
					}
				}
				if (score.size()>0) {
					m_curkw = score.rbegin()->second;
					spy=true;
				}

				

				//if ( keywordlist.find( m_line) != keywordlist.end()) { //TODO: to improve for pamcrash
				//	m_curkw=m_line;
				//	return true;
				//}
				//else
				//	return false;


				return spy;
			}

			bool Parser::findInCurrentLine(string& str) const {
				size_t found = m_line.find(str); 
				if (found!=string::npos)
					return true;
				else
					return false;
			}

			//Parser::MESHCOMP getMeshComp( const Parser& p,const std::string& kw) {
			//	for(Parser::MeshCompCont::const_iterator it=p.meshcomp.begin(); it!=p.meshcomp.end(); ++it) {
			//		if 
			//	}
			//}


			vector<string> KeywordParser::applyRules(Parser* p, FEModel* femodel) {
				// map local variables
				vectorVar localvar;
				vector<vectorVar> vlocalvar;
				vector<string> incfile;
				// apply sequatially actions
				for (vector<ParseAction>::const_iterator ita=m_action.begin(); ita!=m_action.end(); ++ita) {
					ParseAction::BLOCK_TYPE type = ita->getBlockType();
					if (type == ParseAction::BLOCK_TYPE::REPETITION) {
						int repeat = ita->getRepeat();
						for(int r=0; r<repeat; r++)
							ita->applyAction( p, localvar);
						//p->clearCurLine();
					}
					else if (type == ParseAction::BLOCK_TYPE::END_BLOCK) {
						string end = ita->getEndBlock();
						bool spy=true;
						while(spy)
							spy = ita->applyAction( p, localvar, end);
					}
					incfile = ita->manipulateObject(p, femodel, localvar, m_keyword);

				}
				// get information for association
				if (this->m_haslnk) {
					p->addAutoAss( m_keyword, localvar.getVar( this->m_linkvarname), localvar.getVar( this->m_linkvarautoname));
				}
				localvar.clear();
				return incfile;
			}


			void KeywordParser::parseXml(tinyxml2::XMLElement* element) {

				if (element->FirstChildElement("keyword")) {
					m_keyword = element->FirstChildElement("keyword")->GetText();
					if (m_keyword=="*SET_PART_LIST_TITLE")
						int aa=1;
				}
				if (element->FirstChildElement("LinkId")) {
					this->m_haslnk = true;
					this->m_linkvarname = element->FirstChildElement("LinkId")->GetText();
				}
				if (element->FirstChildElement("AutoLink")) {
					this->m_haslnkauto = true;
					this->m_linkvarautoname = element->FirstChildElement("AutoLink")->GetText();
				}
				element = element->FirstChildElement("rule");
				while(element!=nullptr) {
					ParseAction pa;
					pa.parseXml( element->FirstChildElement());
					m_action.push_back( pa);
					element = element->NextSiblingElement("rule");	
				}

			}

			bool ParseAction::applyAction(Parser* p,  vectorVar& localvar, string end) const {
				//apply rules
				bool spy=true;
				for (vector<ParsingRule*>::const_iterator itr=m_rule.begin(); itr!=m_rule.end(); ++itr) {
					spy = (*itr)->applyRule(  p,  localvar, end);
					// all parse action have made for currzent line, go to the next line
					
					if (!spy)
						break;
					else
						p->nextlineSkip();
				}
				return spy;
			}

			vector<string> ParseAction::manipulateObject(Parser* p, FEModel* femodel, vectorVar& localvar, string& kw) const {
				vector<string> incfile;
				for (vector<Object>::const_iterator ito=m_object.begin(); ito!=m_object.end(); ++ito) {
					if(ito->m_object == "ObjectModelFile") {
						for (vector<string>::const_iterator itm=ito->m_method_order.begin(); itm!=ito->m_method_order.end(); ++itm) {
							if (*itm =="setFile") {
								set<string> curinput = ito->m_method_input.at(*itm) ;
								vector<VarBase*> loc = localvar.getVar( *curinput.begin());
								for (vector<VarBase*>::const_iterator itv=loc.begin(); itv!=loc.end(); ++itv)
									incfile.push_back( (*itv)->get<string>(0));
							}
						}
					}
					else if ((ito->m_object == "Joint_spherical") || (ito->m_object == "Joint_revolute")) {					
						for (vector<string>::const_iterator itm=ito->m_method_order.begin(); itm!=ito->m_method_order.end(); ++itm) {
							if (*itm =="setId") {
								set<string> curinput = ito->m_method_input.at(*itm) ;
								setId<Joint>( curinput, localvar, femodel, kw);
								string type;
								if (ito->m_object == "Joint_spherical")
									type = "spherical";
								else
									type = "revolute";
								applyMethod< setType<Joint>>(*itm,ito->m_method_input, localvar, femodel, kw, type);
							}

							else if (*itm =="addNode") {
								set<string> kwsource;
								if (find(ito->m_method_order.begin(), ito->m_method_order.end(), "source")==ito->m_method_order.end())
									kwsource = p->meshcomp[Parser::MESHCOMP::NODE];
								else
									kwsource = ito->m_method_input.at( "source");
								applyMethod< addNode<Joint, Node>>(*itm, ito->m_method_input, localvar, kwsource, femodel, kw);
							}
						}
					}
					else if (ito->m_object == "Node") {					
						for (vector<string>::const_iterator itm=ito->m_method_order.begin(); itm!=ito->m_method_order.end(); ++itm) {
							if (*itm =="setId") {
								set<string> curinput = ito->m_method_input.at(*itm) ;
								setId<Node>( curinput, localvar, femodel, kw);
							}
							else if (*itm =="setCoord")
								applyMethod< setCoord< Node>>(*itm,ito->m_method_input, localvar, femodel, kw);
						}
					}

					else if (ito->m_object == "GroupNode") {					
						for (vector<string>::const_iterator itm=ito->m_method_order.begin(); itm!=ito->m_method_order.end(); ++itm) {						
							if (*itm =="setId") {
								set<string> curinput = ito->m_method_input.at(*itm) ;
								setId<GroupNode>( curinput, localvar, femodel, kw);

							}
							else if (*itm == "setName") {
								applyMethod< setName< GroupNode>>(*itm,ito->m_method_input, localvar, femodel, kw);
							}
							else if (*itm =="addInGroup") {
								set<string> kwsource;
								if (find(ito->m_method_order.begin(), ito->m_method_order.end(), "source")==ito->m_method_order.end())
									kwsource = p->meshcomp[Parser::MESHCOMP::NODE];
								else
									kwsource = ito->m_method_input.at( "source");
								applyMethod< addInGroup<GroupNode, Node>>(*itm, ito->m_method_input, localvar, kwsource, femodel, kw);
							}
						}
					}


					else if (ito->m_object == "Element3D") {
						for (vector<string>::const_iterator itm=ito->m_method_order.begin(); itm!=ito->m_method_order.end(); ++itm) {
							if (*itm =="setId") {							
								set<string> curinput = ito->m_method_input.at(*itm) ;
								setId<Element3D>( curinput, localvar, femodel, kw);
							}
							else if (*itm =="setElemDef") {
								set<string> kwsource;
								if (find(ito->m_method_order.begin(), ito->m_method_order.end(), "source")==ito->m_method_order.end())
									kwsource = p->meshcomp[Parser::MESHCOMP::NODE];
								else
									kwsource = ito->m_method_input.at( "source");
								applyMethod< setElemDef<Element3D, Node>>(*itm, ito->m_method_input, localvar, kwsource, femodel, kw);
							}
						}
					}

					else if (ito->m_object == "Element2D") {
						for (vector<string>::const_iterator itm=ito->m_method_order.begin(); itm!=ito->m_method_order.end(); ++itm) {
							if (*itm =="setId") {
								set<string> curinput = ito->m_method_input.at(*itm) ;
								setId<Element2D>( curinput, localvar, femodel, kw);
							}
							else if (*itm =="setElemDef") {
								set<string> kwsource;
								if (find(ito->m_method_order.begin(), ito->m_method_order.end(), "source")==ito->m_method_order.end())
									kwsource = p->meshcomp[Parser::MESHCOMP::NODE];
								else
									kwsource = ito->m_method_input.at( "source");
								applyMethod< setElemDef<Element2D, Node>>(*itm, ito->m_method_input, localvar, kwsource, femodel, kw);
							}
						}
					}

					else if (ito->m_object == "Element1D") {
						for (vector<string>::const_iterator itm=ito->m_method_order.begin(); itm!=ito->m_method_order.end(); ++itm) {
							if (*itm =="setId") {
								set<string> curinput = ito->m_method_input.at(*itm) ;
								setId<Element1D>( curinput, localvar, femodel, kw);
							}
							else if (*itm =="setElemDef") {
								set<string> kwsource;
								if (find(ito->m_method_order.begin(), ito->m_method_order.end(), "source")==ito->m_method_order.end())
									kwsource = p->meshcomp[Parser::MESHCOMP::NODE];
								else
									kwsource = ito->m_method_input.at( "source");
								applyMethod< setElemDef<Element1D, Node>>(*itm, ito->m_method_input, localvar, kwsource, femodel, kw);
							}
						}
					}

					else if (ito->m_object == "GroupElements1D") {					
						for (vector<string>::const_iterator itm=ito->m_method_order.begin(); itm!=ito->m_method_order.end(); ++itm) {
							if (*itm =="setId") {
								set<string> curinput = ito->m_method_input.at(*itm) ;
								setId<GroupElements1D>( curinput, localvar, femodel, kw);
							}
							else if (*itm == "setName") {
								applyMethod< setName< GroupElements1D>>(*itm, ito->m_method_input, localvar, femodel, kw);
							}
							else if (*itm =="addInGroup") {
								set<string> kwsource;
								if (find(ito->m_method_order.begin(), ito->m_method_order.end(), "source")==ito->m_method_order.end())
									kwsource = p->meshcomp[Parser::MESHCOMP::ELEMENT1D];
								else
									kwsource = ito->m_method_input.at( "source");
								applyMethod< addInGroup<GroupElements1D, Element1D>>(*itm, ito->m_method_input, localvar, kwsource, femodel, kw);
							}
						}
					}

					else if (ito->m_object == "GroupElements2D") {
						for (vector<string>::const_iterator itm=ito->m_method_order.begin(); itm!=ito->m_method_order.end(); ++itm) {
							if (*itm =="setId") {
								set<string> curinput = ito->m_method_input.at(*itm) ;
								setId<GroupElements2D>( curinput, localvar, femodel, kw);
							}
							else if (*itm == "setName") {
								applyMethod< setName< GroupElements2D>>(*itm, ito->m_method_input, localvar, femodel, kw);
							}
							else if (*itm =="addInGroup") {
								set<string> kwsource;
								if (find(ito->m_method_order.begin(), ito->m_method_order.end(), "source")==ito->m_method_order.end())
									kwsource = p->meshcomp[Parser::MESHCOMP::ELEMENT2D];
								else
									kwsource = ito->m_method_input.at( "source");
								applyMethod< addInGroup<GroupElements2D, Element2D>>( *itm, ito->m_method_input, localvar, kwsource, femodel, kw);
							}
						}
					}

					else if (ito->m_object == "GroupElements3D") {
						for (vector<string>::const_iterator itm=ito->m_method_order.begin(); itm!=ito->m_method_order.end(); ++itm) {
							if (*itm =="setId") {
								set<string> curinput = ito->m_method_input.at(*itm) ;
								setId<GroupElements3D>( curinput, localvar, femodel, kw);
							}
							else if (*itm == "setName") {
								applyMethod< setName< GroupElements3D>>( *itm, ito->m_method_input, localvar, femodel, kw);
							}
							else if (*itm =="addInGroup") {
								set<string> kwsource;
								if (find(ito->m_method_order.begin(), ito->m_method_order.end(), "source")==ito->m_method_order.end())
									kwsource = p->meshcomp[Parser::MESHCOMP::ELEMENT3D];
								else
									kwsource = ito->m_method_input.at( "source");
								applyMethod< addInGroup<GroupElements3D, Element3D>>( *itm, ito->m_method_input, localvar, kwsource, femodel, kw);
							}
						}
					}

					else if (ito->m_object == "GroupGroups") {
						for (vector<string>::const_iterator itm=ito->m_method_order.begin(); itm!=ito->m_method_order.end(); ++itm) {
							if (*itm =="setId") {
								set<string> curinput = ito->m_method_input.at(*itm) ;
								setId<GroupGroups>( curinput, localvar, femodel, kw);
							}


							else if (*itm == "setName") {
								applyMethod< setName< GroupGroups>>( *itm, ito->m_method_input, localvar, femodel, kw);
							}
							else if (*itm =="addInGroup") {
								set<string> kwsource;
								if (find(ito->m_method_order.begin(), ito->m_method_order.end(), "source")==ito->m_method_order.end()) {
									kwsource = p->meshcomp[Parser::MESHCOMP::GELEMENT1D];
									kwsource.insert( p->meshcomp[Parser::MESHCOMP::GELEMENT2D].begin(), p->meshcomp[Parser::MESHCOMP::GELEMENT2D].end());
									kwsource.insert( p->meshcomp[Parser::MESHCOMP::GELEMENT3D].begin(), p->meshcomp[Parser::MESHCOMP::GELEMENT3D].end());
									kwsource.insert( p->meshcomp[Parser::MESHCOMP::GNODE].begin(), p->meshcomp[Parser::MESHCOMP::GNODE].end());
								}
								else
									kwsource = ito->m_method_input.at( "source");
								applyMethod< addInGroup<GroupGroups, GroupGroups>>( *itm, ito->m_method_input, localvar, kwsource, femodel, kw);
							}
						}
					}

					else if ((ito->m_object == "Frame3nodes") ||(ito->m_object == "Frame3points")) {
						for (vector<string>::const_iterator itm=ito->m_method_order.begin(); itm!=ito->m_method_order.end(); ++itm) {
							if (*itm =="setId") {
								set<string> curinput = ito->m_method_input.at(*itm) ;
								setId<Frame>( curinput, localvar, femodel, kw);
							}
							else if (*itm == "setName") {
								applyMethod< setName< Frame>>( *itm, ito->m_method_input, localvar, femodel, kw);
							}
							else if (*itm =="setOrigin") {
								set<string> kwsource;
								if (find(ito->m_method_order.begin(), ito->m_method_order.end(), "source")==ito->m_method_order.end())
									kwsource = p->meshcomp[Parser::MESHCOMP::NODE];
								else
									kwsource = ito->m_method_input.at( "source");
								if (ito->m_object == "Frame3nodes")
									applyMethod< setOriginNode<Frame, Node>>( *itm, ito->m_method_input, localvar, kwsource, femodel, kw);
								else
									applyMethod< setOriginCoord<Frame, Node>>( *itm, ito->m_method_input, localvar, kwsource, femodel, kw);
							}
							else if (*itm =="setFirstAxis") {
								set<string> curinput = ito->m_method_input.at(*itm) ;
								vector<VarBase*> loc = localvar.getVar( *curinput.begin());
								vector<VarBase*> locid = localvar.getVar( *ito->m_method_input.at("setId").begin());
								vector<VarBase*>::const_iterator itid=locid.begin();
								// get direction
								bool spylocal=false;
								vector<VarBase*> locdirection;
								vector<VarBase*>::const_iterator itidirection;
								if (  localvar.varExist( *ito->m_method_input.at("setFirstDirection").begin())) {
									spylocal=true;
									locdirection = localvar.getVar( *ito->m_method_input.at("setFirstDirection").begin());
									itidirection=locdirection.begin();
								}
								for (vector<VarBase*>::const_iterator itv=loc.begin(); itv!=loc.end(); ++itv) {
									// get idvendor of current frame
									Id idcurframe = (*itid)->get<Id>(0);
									Id idfirst;
									if (ito->m_object == "Frame3nodes") {
										// get of node that is defined a sorigin
										Id idorgvendor = (*itv)->get<Id>(0);
										// get idf for origin
										set<string> kwsource=p->meshcomp[Parser::MESHCOMP::NODE];
										searchId<Node>(idfirst, idorgvendor, kwsource);
									}
									else {
										// get of coord that is defined a first 
										vector<double> coord = (*itv)->get<double>();
										// create id for first node to be created
										Id idfirst=Node::getIdfromIdFormat( IdFormat("NotModelNode",femodel->getNodes().getMaxId()+1));
										//add node for first
										Node* ndfirst=new Node(idfirst,coord[0],coord[1],coord[2]);
										femodel->set( ndfirst);
									}
									string strdirection;
									if (spylocal)
										strdirection = (*itidirection)->get<string>(0);
									else
										strdirection = *ito->m_method_input.at("setFirstDirection").begin();
									std::transform(strdirection.begin(), strdirection.end(), strdirection.begin(), ::tolower);
									Frame::AxisName direction;
									if (strdirection=="x")
										direction=Frame::AxisName::X;
									else if (strdirection=="y")
										direction=Frame::AxisName::Y;
									else if (strdirection=="z")
										direction=Frame::AxisName::Z;
									IdFormat idf( kw, idcurframe);
									femodel->get<Frame>( Frame::getIdfromIdFormat( idf))->setFirstDirection( idfirst, direction);
									if (locid.size() == loc.size()) {
										++itid;
										if (spylocal)
											++itidirection;
									}
								}
							}
							else if (*itm =="setPlane") {
								set<string> curinput = ito->m_method_input.at(*itm) ;
								vector<VarBase*> loc = localvar.getVar( *curinput.begin());
								vector<VarBase*> locid = localvar.getVar( *ito->m_method_input.at("setId").begin());
								vector<VarBase*>::const_iterator itid=locid.begin();
								// get direction
								bool spylocal=false;
								vector<VarBase*> locdirection;
								vector<VarBase*>::const_iterator itidirection;
								if (  localvar.varExist( *ito->m_method_input.at("setSecondDirection").begin())) {
									spylocal=true;
									locdirection = localvar.getVar( *ito->m_method_input.at("setSecondDirection").begin());
									itidirection=locdirection.begin();
								}
								for (vector<VarBase*>::const_iterator itv=loc.begin(); itv!=loc.end(); ++itv) {
									// get idvendor of current frame
									Id idcurframe = (*itid)->get<Id>(0);
									Id idfirst;
									if (ito->m_object == "Frame3nodes") {
										// get of node that is defined a sorigin
										Id idorgvendor = (*itv)->get<Id>(0);
										// get idf for origin
										set<string> kwsource=p->meshcomp[Parser::MESHCOMP::NODE];
										searchId<Node>(idfirst, idorgvendor, kwsource);
									}
									else {
										// get of coord that is defined a first 
										vector<double> coord = (*itv)->get<double>();
										// create id for first node to be created
										Id idfirst=Node::getIdfromIdFormat( IdFormat("NotModelNode",femodel->getNodes().getMaxId()+1));
										//add node for first
										Node* ndfirst=new Node(idfirst,coord[0],coord[1],coord[2]);
										femodel->set( ndfirst);
									}
									//get plane definition 
									string strdirection;
									if (spylocal)
										strdirection = (*itidirection)->get<string>(0);
									else
										strdirection = *ito->m_method_input.at("setSecondDirection").begin();
									std::transform(strdirection.begin(), strdirection.end(), strdirection.begin(), ::tolower);
									Frame::AxisName seconddirection;
									if (strdirection=="x")
										seconddirection=Frame::AxisName::X;
									else if (strdirection=="y")
										seconddirection=Frame::AxisName::Y;
									else if (strdirection=="z")
										seconddirection=Frame::AxisName::Z;
									//
									IdFormat idf( kw, idcurframe);
									femodel->get<Frame>( Frame::getIdfromIdFormat( idf))->setSecondDirection( idfirst, seconddirection);
									if (locid.size() == loc.size()) {
										++itid;
										if (spylocal)
											++itidirection;
									}
								}
							}
						}
					}





				}
				return incfile;
			}

			ParseAction::~ParseAction() {
				for(vector<ParsingRule*>::iterator it=m_rule.begin(); it!=m_rule.end(); ++it) {
					delete *it;
				}
				m_rule.clear();
			}

			ParseAction::ParseAction(const ParseAction &other) {
				this->m_block = other.m_block;
				this->m_repeat = other.m_repeat;
				this->m_endblock = other.m_endblock;
				//
				for (vector<ParsingRule*>::const_iterator it=other.m_rule.begin(); it!=other.m_rule.end(); ++it) {
					addParsingRule( (*it)->Clone());
				}
				this->m_object = other.m_object;
			}

			ParseAction& ParseAction::operator=(const ParseAction& other) {
				if (this != &other)	{
					this->m_block = other.m_block;
					this->m_repeat = other.m_repeat;
					this->m_endblock = other.m_endblock;
					//
					for (vector<ParsingRule*>::const_iterator it=other.m_rule.begin(); it!=other.m_rule.end(); ++it) {
						addParsingRule( (*it)->Clone());
					}
					this->m_object = other.m_object;
				}
				return *this;
			}

			void ParseAction::addParsingRule( ParsingRule* pr) {
				m_rule.push_back( pr);
			}


			void ParseAction::parseXml(tinyxml2::XMLElement* element) {
				while (element!=nullptr) {
					string cur=element->Value();
					if (cur== "ParseLine") {
						ParsingRuleLine* pr=new ParsingRuleLine();
						pr->parseXml( element);
						addParsingRule( pr);
						//this->m_rule.push_back( pr);
					}
					else if (cur== "SkipLine") {
						ParsingRuleSKip* pr=new ParsingRuleSKip();
						addParsingRule( pr);
						//this->m_rule.push_back( pr);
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
					else if (cur== "if_find") {
						ParsingRuleLine* pr=new ParsingRuleLine( ParsingRuleLine::CondRule::FIND);
						pr->parseXml( element);
						addParsingRule( pr);
					}
					else if (cur== "if_notfind") {
						ParsingRuleLine* pr=new ParsingRuleLine( ParsingRuleLine::CondRule::NOTFIND);
						pr->parseXml( element);
						addParsingRule( pr);
					}
					else {
						string object;
						if (cur == "Group") {//need to get group type
							if (element->Attribute("type","Node"))
								object =  "GroupNode";
							else if (element->Attribute("type","Element1D"))
								object =  "GroupElements1D";
							else if (element->Attribute("type","Element2D"))
								object =  "GroupElements2D";
							else if (element->Attribute("type","Element3D"))
								object =  "GroupElements3D";
							else if (element->Attribute("type","Group"))
								object =  "GroupGroups";
						}
						else if (cur == "Frame") {
							if (element->Attribute("type","3nodes"))
								object =  "Frame3nodes";
							else if (element->Attribute("type","3points"))
								object =  "Frame3points";
						}
						else if (cur == "Joint") {
							if (element->Attribute("type","spherical"))
								object =  "Joint_spherical";
							else if (element->Attribute("type","revolute"))
								object =  "Joint_revolute";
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
					m_var.insert(make_pair(pl.var(), pl));
					m_order.push_back( pl.var());
					return true;
				}
				else
					return false;
			}

			bool ParsingRuleLine::applyRule( Parser* p,  vectorVar& localvar, string end) const {
				//// apply the offsetline
				//for (int n=0; n<m_offsetline; n++) 
				//	p->nextlineSkip();
				if (end.length()>0 && p->findInCurrentLine( end)) 
					return false;
				else {
					stringstream ss(p->getCurLine());
					// apply catching rule		
					for (vector<string>::const_iterator itv=m_order.begin(); itv!=m_order.end(); ++itv)  {
						//catchParameterValue( m_var.at(*itv), ss, localvar);
						ParseLine pl=m_var.at(*itv);
						if (pl.length()>0) {// fiexed format
							
							if (pl.type()=="UIpos") {
								Var<unsigned int>* curvar = new Var<unsigned int>();
								catchParameterValueinLineFixeFormat(ss, curvar, pl.offset(), pl.length(), pl.repeat());
								//keep only value > 0
								Var<unsigned int>* curvarok = new Var<unsigned int>();
								for(size_t n=0; n<curvar->size(); n++) {
									if (curvar->get(n)>0)
										curvarok->setValue( curvar->get(n));
								}
								delete curvar;
								localvar.setVar( pl.var(), curvarok, vectorVar::VarType::UIpos);
							}
							else if (pl.type()=="UI") {
								Var<unsigned int>* curvar = new Var<unsigned int>();
								catchParameterValueinLineFixeFormat(ss, curvar, pl.offset(), pl.length(), pl.repeat());
								localvar.setVar( pl.var(), curvar, vectorVar::VarType::UI);
							}
							else if (pl.type()=="F") {
								Var<double>* curvar = new Var<double>();
								catchParameterValueinLineFixeFormat(ss, curvar, pl.offset(), pl.length(), pl.repeat());
								localvar.setVar( pl.var(), curvar, vectorVar::VarType::F);
							}
							else if (pl.type()=="C") {
								Var<string>* curvar = new Var<string>();
								catchParameterValueinLineFixeFormat(ss, curvar, pl.offset(), pl.length(), pl.repeat());
								localvar.setVar( pl.var(), curvar, vectorVar::VarType::C);
							}
						}
						else {
							// in priotiry, take separator of rule, if not defined take format separator
							string sep;
							if (pl.separator() !="none")
								sep = pl.separator();
							else {
								if (p->formatinfo.separator != "none")
									sep = p->formatinfo.separator;
								else
									cerr << " Definition of separator is required to parse keyword :" << p->getCurKeyword() << "  !" << endl;
							}
							if (pl.type()=="UIpos") {
								Var<unsigned int>* curvar = new Var<unsigned int>();
								catchParameterValueinLineSeparatorFormat(p->getCurLine(), curvar, pl.offset(),p->formatinfo.separator, pl.repeat());
								//keep only value > 0
								Var<unsigned int>* curvarok = new Var<unsigned int>();
								for(size_t n=0; n<curvar->size(); n++) {
									if (curvar->get(n)>0)
										curvarok->setValue( curvar->get(n));
								}
								delete curvar;
								localvar.setVar( pl.var(), curvarok, vectorVar::VarType::UIpos);
							}
							else if (pl.type()=="UI") {
								Var<unsigned int>* curvar = new Var<unsigned int>();
								catchParameterValueinLineSeparatorFormat(p->getCurLine(), curvar, pl.offset(),p->formatinfo.separator, pl.repeat());
								localvar.setVar( pl.var(), curvar, vectorVar::VarType::UI);
							}
							else if (pl.type()=="F") {
								Var<double>* curvar = new Var<double>();
								catchParameterValueinLineSeparatorFormat(p->getCurLine(), curvar, pl.offset(),p->formatinfo.separator, pl.repeat());
								localvar.setVar( pl.var(), curvar, vectorVar::VarType::F);
							}
							else if (pl.type()=="C") {
								Var<string>* curvar = new Var<string>();
								catchParameterValueinLineSeparatorFormat(p->getCurLine(), curvar, pl.offset(),p->formatinfo.separator, pl.repeat());
								localvar.setVar( pl.var(), curvar, vectorVar::VarType::C);
							}					
						}
					}
					return true;
				}
			}

			bool ParsingRuleSKip::applyRule(  Parser* p,  vectorVar& localvar, string end) const {
				//p->nextlineSkip();
				return true;
			}

			void ParsingRuleLine::parseXml(tinyxml2::XMLElement* element) {
				if ((m_cond==FIND) || (m_cond==NOTFIND)) {
					m_condvar.strvar = element->FirstChildElement("strVar")->GetText();
					m_condvar.strcond = element->FirstChildElement("equal")->GetText();
				}
				element= element->FirstChildElement("ParseRule");
				while(element!=nullptr) {
					ParseLine pl;
					pl.parseXml( element);
					this->addParseLine( pl);
					element = element->NextSiblingElement("ParseRule");	
				}
			}

			void ParseLine::parseXml(tinyxml2::XMLElement* element) {
				m_type = element->Attribute("format");
				m_length = element->IntAttribute("length");
				m_offset = element->IntAttribute("offset");
				m_repeat = element->IntAttribute("repeat");
				m_sep = element->IntAttribute("separator");
				if (element->FirstChildElement("strVar")) {
					m_parseline=false;
					m_parsestr=element->FirstChildElement("strVar")->GetText();
					m_var=element->FirstChildElement("assignVar")->GetText();
				}
				else {
					m_parseline=true;
					m_var = element->GetText();
					m_parsestr="";
				}
			}


			void catchParameterValue( const ParseLine& pl, stringstream& ss, vectorVar& local) {

				if (pl.length()>0) // fiexed format
					if (pl.type()=="UIpos") {
						Var<unsigned int>* curvar = new Var<unsigned int>();
						catchParameterValueinLineFixeFormat(ss, curvar, pl.offset(), pl.length(), pl.repeat());
						// keep only vaue > 0
						//Var<unsigned int>* curvarok = new Var<unsigned int>();
						//for(size_t n=0; n<curvar->size(); n++) {
						//	if (curvar->get(n)>0)
						//		curvarok->setValue( curvar->get(n));
						//}
						//delete curvar;
						local.setVar( pl.var(), curvar, vectorVar::VarType::UIpos);
					}
					else if (pl.type()=="UI") {
						Var<unsigned int>* curvar = new Var<unsigned int>();
						catchParameterValueinLineFixeFormat(ss, curvar, pl.offset(), pl.length(), pl.repeat());
						local.setVar( pl.var(), curvar, vectorVar::VarType::UI);
					}
					else if (pl.type()=="F") {
						Var<double>* curvar = new Var<double>();
						catchParameterValueinLineFixeFormat(ss, curvar, pl.offset(), pl.length(), pl.repeat());
						local.setVar( pl.var(), curvar, vectorVar::VarType::F);
					}
					else if (pl.type()=="C") {
						Var<string>* curvar = new Var<string>();
						catchParameterValueinLineFixeFormat(ss, curvar, pl.offset(), pl.length(), pl.repeat());
						local.setVar( pl.var(), curvar, vectorVar::VarType::C);
					}
					else {
						//\TODO_EJ: separator format
					}
			}

			vectorVar::~vectorVar() {
				clear();
			}

			vectorVar::vectorVar(const vectorVar &other) {
				map_var=other.map_var;
				for(map<string, vector<VarBase*>>::const_iterator it=other.map_var.begin(); it!=other.map_var.end(); ++it) {
					map_var[it->first] = deepCopyVptr(it->second);
				}
			}

			vectorVar& vectorVar::operator= (const vectorVar &other) {
				if (this != &other) {
					map_var=other.map_var;
					for(map<string, vector<VarBase*>>::const_iterator it=other.map_var.begin(); it!=other.map_var.end(); ++it) {
						map_var[it->first] = deepCopyVptr(it->second);
					}
				}
				return *this;
			}


			vector<VarBase*> vectorVar::getVar( const string varname) const {
				vector<VarBase*> v;
				if (map_var.find( varname) != map_var.end()) 
					v= map_var.at(varname);
				return v;
			}

			vectorVar::VarType vectorVar::getVarType( const std::string varname) const {
				if (map_vartype.find( varname) != map_vartype.end()) 
					return map_vartype.at(varname);
				return vectorVar::VarType::UNDEFINED;
			}


			void clear( vector<VarBase*> vbase) {
				for (vector<VarBase*>::iterator it=vbase.begin(); it!=vbase.end(); ++it)
					delete *it;
				vbase.clear();
			}

			void vectorVar::setVar( const string varname, VarBase* value, VarType type) {
				if (map_var.find( varname) == map_var.end()) {
					//clear( map_var[varname]);
					vector<VarBase*> v;
					map_var[varname]=v;
					map_vartype[varname] =  type;
				}
				if (map_vartype[varname] == type)
					map_var[varname].push_back( value);				
			}

			bool vectorVar::varExist( const std::string& key) const {
				if (map_var.find( key) == map_var.end()) 
					return false;
				else
					return true;
			}

			void vectorVar::clear() {
				for (map<string, vector<VarBase*>>::iterator it=map_var.begin(); it!=map_var.end(); ++it) 
					parser::clear(it->second); //\TODO_EJ improve it
				map_var.clear();
			}

			std::vector<VarBase*> deepCopyVptr( const std::vector<VarBase*>& v) {
				std::vector<VarBase*> copy;
				for(std::vector<VarBase*>::const_iterator it=v.begin(); it!=v.end(); ++it)
					copy.push_back( (*it)->clone() );
				return copy;
			}
		}
	}
}
