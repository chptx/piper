#include "ParserRules.h"

#include "xmlTools.h"
#include "FEModel.h"
#include "Metadata.h"

#include <iostream>
#include <fstream>
#include <algorithm>

#include <boost/filesystem.hpp>

#include "hbm\FEModel.h"
#include "xmlTools.h"

#include <boost/filesystem.hpp>


using namespace std;
namespace piper {
	namespace hbm {
		namespace parser {

			void clear( vector<VarBase*> vbase) {
				for (vector<VarBase*>::iterator it=vbase.begin(); it!=vbase.end(); ++it)
					delete *it;
				vbase.clear();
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
				map_vartype.clear();
			}

			std::vector<VarBase*> deepCopyVptr( const std::vector<VarBase*>& v) {
				std::vector<VarBase*> copy;
				for(std::vector<VarBase*>::const_iterator it=v.begin(); it!=v.end(); ++it)
					copy.push_back( (*it)->clone() );
				return copy;
			}


			ParserInfo::Map_Comp_String ParserInfo::create_mapCompstr() {
				ParserInfo::Map_Comp_String m;
				m["componentNode"] = MESHCOMP::componentNode;
				m["componentElement1D"] = MESHCOMP::componentElement1D;
				m["componentElement2D"] = MESHCOMP::componentElement2D;
				m["componentElement3D"] = MESHCOMP::componentElement3D;
				m["componentGNode"] = MESHCOMP::componentGNode;
				m["componentGElement1D"] = MESHCOMP::componentGElement1D;
				m["componentGElement2D"] = MESHCOMP::componentGElement2D;
				m["componentGElement3D"] = MESHCOMP::componentGElement3D;
				m["componentGGroup"] = MESHCOMP::componentGGroup;
				m["componentFrame"] = MESHCOMP::componentFrame;
				m["componentJoint"] = MESHCOMP::componentJoint;
				return m;
			}

			ParserInfo::Map_Comp_String ParserInfo::m_mapCompstr=ParserInfo::create_mapCompstr();

			void ParserInfo::methodInfo::clear() {
				method_name.clear();
				method_input.clear();
			}

			std::vector<VarBase*> ParserInfo::methodInfo::getInput( const vectorVar& var) const{
				std::vector<VarBase*> loc;
				if (input_type==Method::MethodInputType::Parsed)
					// local variable for method input
						loc = var.getVar( method_input);
				else {
					Var<string>* curvar = new Var<string>( );
					curvar->setValue( method_input);
					loc.push_back( curvar);
				}
				return loc;
			}

			void Term::clear() {
				vector<Term*>::iterator it;
				for(it=children.begin(); it!=children.end(); ++it) {
					(*it)->clear( );
					delete (*it);
				}

			}

			void Term::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				if (element!=nullptr) {
					element=element->FirstChildElement();
					while(element!=nullptr) {
						cout << element->Name() << "!" << endl;
						string toto = element->Name();
						if (toto.compare("objectGroup")==0)
							int toto=1;
						Term* newterm = p->facTerm.Create( element->Name());
						if (newterm==nullptr) {
							cerr << "[FAILED] Definition of parsing rules: " << endl;
							cerr<< "Unkonw command: " << element->Name() << endl;
						}
						newterm->parseXml( element, p);
						addTerm( newterm);
						element = element->NextSiblingElement();
					}
				}
			}

			void Term::addTerm( Term* t) {
				children.push_back( t);
			}

			void Term::eval( ParserInfo* p) {
				vector<Term*>::iterator it;
				for(it=children.begin(); it!=children.end(); ++it) {
					(*it)->eval( p);
				}
			}


			TermWithCondition::~TermWithCondition() {
				if (condition!=nullptr) {
					condition->clear();
					delete condition;
				}
				if (body!=nullptr) {
					body->clear();
					delete body;
				}
			}

			void TermWithCondition::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				if (element!=nullptr) {
					element=element->FirstChildElement("condition");
					if(element==nullptr) {
						cerr << "[FAILED] Definition of parsing rules: " << endl;
						cerr<< "missing condition in a conditional action" << endl;
						return;
					}
					condition = new Condition();
					condition->parseXml( element, p);
					element=element->NextSiblingElement("body");
					if(element==nullptr) {
						cerr << "[FAILED] Definition of parsing rules: " << endl;
						cerr<< "missing body in a conditional action" << endl;
						return;
					}
					body = p->facTerm.Create( element->Name());
					body->parseXml( element, p);
				}
			}


			bool Condition::getConditionValue( ParserInfo* p) {
				eval( p);
				return p->condstatus;
			}

			void notfind::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				m_val = element->Attribute("value");
				Term::parseXml( element, p);
			}

			void notfind::eval( ParserInfo* p) {
				Term::eval( p);
				if (p->strtoparse.find(m_val) == string::npos)
					p->condstatus = true;
				else
					p->condstatus = false;
			}

			void find::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				m_val = element->Attribute("value");
				Term::parseXml( element, p);
			}

			void find::eval( ParserInfo* p) {
				Term::eval( p);
				if (p->strtoparse.find(m_val) != string::npos)
					p->condstatus = true;
				else
					p->condstatus = false;
			}


			void equal::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				m_val = element->Attribute("value");
				Term::parseXml( element, p);
			}

			void equal::eval( ParserInfo* p) {
				Term::eval( p);
				if (p->strtoparse == m_val)
					p->condstatus = true;
				else
					p->condstatus = false;
			}


			void doWhile::eval( ParserInfo* p) {
				while(condition->getConditionValue( p)) 
					body->eval( p);
			}

			void doIf::eval( ParserInfo* p) {
				if(condition->getConditionValue( p)) 
					body->eval( p);
			}

			template< typename T>
			map<string,T*> Factory<T>::m_map= map<string,T*>();

			template< typename T>
			void Factory<T>::Register(const string& key,T* obj)
			{
				if(m_map.find(key)==m_map.end()) {
					m_map[key]=obj;
				}
			}

			template< typename T>
			T* Factory<T>::Create(const string& key) const
			{
				T* tmp=0;
				std::map<string, T*>::const_iterator it=m_map.find(key);
				if(it!=m_map.end())  {
					tmp=((*it).second)->Clone();
				}
				return tmp;
			}

			template< typename T>
			void Factory<T>::clear( ) {
				if(m_map.size()>0){
					for(map<string,Term*>::iterator itc=m_map.begin(); itc!=m_map.end(); ++itc) 
						if(itc->second != nullptr)
							delete itc->second;
					m_map.clear();
				}
			}


			Parser::~Parser() {
				clear();
			}


			Parser::Parser(const string file) {
				init();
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
				//
				element = model.FirstChildElement("format_description");
				Term::parseXml( element, &p);
			}





			void Parser::init( ) {
				Factory<Term>::Register("formatInformation", new formatInformation) ;
				Factory<Term>::Register("comment", new comment) ;
				Factory<Term>::Register("include", new include) ;
				Factory<Term>::Register("meshComponent", new meshComponent) ;
				Factory<Term>::Register("rule", new rule) ;
				// cond
				Factory<Term>::Register("doIf", new doIf) ;
				Factory<Term>::Register("doWhile", new doWhile) ;
				Factory<Term>::Register("condition", new Condition) ;
				Factory<Term>::Register("notfind", new notfind) ;
				Factory<Term>::Register("find", new find) ;
				Factory<Term>::Register("equal", new equal) ;
				Factory<Term>::Register("body", new body) ;

				//parse action
				Factory<Term>::Register("nextLine", new nextLine) ;
				Factory<Term>::Register("parseRule", new parseRule) ;
				Factory<Term>::Register("curLine", new curLine) ;
				Factory<Term>::Register("parse", new parse) ;
				Factory<Term>::Register("variableAssign", new variableAssign) ;
				Factory<Term>::Register("variable", new variable) ;
				//object 
				Factory<Term>::Register("objectModelFile", new objectModelFile) ;
				Factory<Term>::Register("objectNode", new objectNode) ;
				Factory<Term>::Register("objectElement3D", new objectElement3D) ;
				Factory<Term>::Register("objectElement2D", new objectElement2D) ;
				Factory<Term>::Register("objectElement1D", new objectElement1D) ;
				Factory<Term>::Register("objectGroup", new objectGroup) ;
				Factory<Term>::Register("objectFrame", new objectFrame) ;


				// object method
				Factory<Term>::Register("setFile", new setFile) ;
				Factory<Term>::Register("setId", new setId) ;				
				Factory<Term>::Register("setType", new setType) ;
				Factory<Term>::Register("setName", new setName) ;
				Factory<Term>::Register("setCoord", new setCoord) ;
				Factory<Term>::Register("setElemDef", new setElemDef) ;
				Factory<Term>::Register("addInGroup", new addInGroup) ;
				Factory<Term>::Register("sourceId", new sourceId) ;
				Factory<Term>::Register("setOrigin", new setOrigin) ;
				Factory<Term>::Register("setFirstAxis", new setFirstAxis) ;
				Factory<Term>::Register("setPlane", new setPlane) ;
				Factory<Term>::Register("setFirstDirection", new setFirstDirection) ;
				Factory<Term>::Register("setSecondDirection", new setSecondDirection) ;

			}

			vector<string> Parser::parsefile(  FEModel* femodel, const string filename, OPTION option) {
				cout << filename << endl;
				vector<string> incfiles;
				p.incfiles.clear();

				m_filename = filename;
				m_option = option;
				p.femodel=femodel;
				boost::filesystem::path modelFilePath(m_filename);
				ifstream file(modelFilePath.string(), ios::in);
				if(!file.is_open())
				{
					cerr << "[FAILED] Parse model file: " << endl;
					cerr << "Can not open model file: " << modelFilePath.string() << endl;
				}
				p.stream=&file;
				if (!p.defineKwList( option))
					return p.incfiles;


				while (p.getnextkeyword()) {
					//cout << p.curkw << endl;
					//if (p.curkw=="*DEFINE_COORDINATE_SYSTEM_TITLE")
					//	int toto=1;
					p.keywordrules[p.curkw]->eval( &p);
				}

				if (p.incfiles.size()>0) {
					vector<string> incfiles;
					for(vector<string>::const_iterator it=p.incfiles.begin(); it!=p.incfiles.end(); ++it) {
						boost::filesystem::path modelIncPath(*it);
						string tmp;
						if (!modelIncPath.has_parent_path())
							tmp = modelFilePath.parent_path().string() + "/" + *it;
						else tmp=*it;
						incfiles.push_back( tmp);
					}
					return incfiles;
				}
				return p.incfiles;
			}


			bool ParserInfo::getnextkeyword() {
				while (!stream->eof()) {
					if (!isRequestedkeyword()) {
						nextlineSkip();
						if (stream->eof() && isRequestedkeyword()) {
							return true;
						}
					}
					else {
						return true;//here a card to read
					}
				}
				return false;
			}


			void ParserInfo::nextlineSkip() {
				getline_skipcomments(*stream, curline, formatinfo.commcar);
			}

			bool ParserInfo::isRequestedkeyword() {
				curkw.clear();
				bool spy=false;
				keywordcont::const_iterator itk;
				map<size_t, string> score;
				for (itk=keywordlist.begin(); itk!=keywordlist.end(); ++itk) {
					string curkw = *itk;
					if ( curline.find( curkw) == 0 ) {
						score[curkw.length()]=*itk;
					}
				}
				if (score.size()>0) {
					curkw = score.rbegin()->second;
					spy=true;
				}
				return spy;
			}

			ParserInfo::~ParserInfo() {
				facTerm.clear();
			}

			bool ParserInfo::defineKwList( OPTION option) {
				// get keyword to parser regarding option
				keywordlist.clear();
				keywordlist.insert( formatinfo.inckw);
				if (option==OPTION::MESH_ONLY) {
					keywordlist.insert(meshcomp[MESHCOMP::componentNode].begin(), meshcomp[MESHCOMP::componentNode].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentElement1D].begin(), meshcomp[MESHCOMP::componentElement1D].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentElement2D].begin(), meshcomp[MESHCOMP::componentElement2D].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentElement3D].begin(), meshcomp[MESHCOMP::componentElement3D].end()); 
				}
				else if (option==OPTION::DECLA_ONLY) { // TODO: here emulate file with metadata in Vendorformat
					keywordlist.insert(meshcomp[MESHCOMP::componentGNode].begin(), meshcomp[MESHCOMP::componentGNode].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentGElement1D].begin(), meshcomp[MESHCOMP::componentGElement1D].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentGElement2D].begin(), meshcomp[MESHCOMP::componentGElement2D].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentGElement3D].begin(), meshcomp[MESHCOMP::componentGElement3D].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentGGroup].begin(), meshcomp[MESHCOMP::componentGGroup].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentFrame].begin(), meshcomp[MESHCOMP::componentFrame].end()); 
					//keywordlist.insert(meshcomp[MESHCOMP::componentJoint].begin(), meshcomp[MESHCOMP::componentJoint].end()); 
				}

				//check if rules exist for all keywords to parse
				for (set<string>::const_iterator it=keywordlist.begin(); it!=keywordlist.end(); ++it) {
					if (keywordrules.find(*it) == keywordrules.end()) {
						cerr << "[FAILED] Definition of parsing rules: " << endl;
						cerr << "Missing rules for Keyword: " << *it << endl;
						return false;
					}
				}
				return true;
			}

			void formatInformation::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				p->formatinfo.format=element->Attribute("format");
				Term::parseXml( element, p);
			}


			void comment::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				p->formatinfo.commcar=element->GetText();
				Term::parseXml( element,p);
			}

			void include::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				p->formatinfo.inckw=element->GetText();
				Term::parseXml( element,p);
			}


			void separator::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				p->formatinfo.separator=element->GetText();
				Term::parseXml( element, p);
			}

			void meshComponent::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				element=element->FirstChildElement();
				set<string>  setkw;
				while(element!=nullptr) {
					parseNames(setkw, element);
					p->meshcomp[p->m_mapCompstr[element->Name()]] = setkw;
					setkw.clear();
					element = element->NextSiblingElement();
				}
			}

			void rule::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				if (element!=nullptr) {
					ParserInfo::Kw Kw=element->Attribute("keyword");
					Term::parseXml( element, p); 
					p->keywordrules[Kw]=this;
				}
			}

			void rule::eval( ParserInfo* p) {
				p->localvar.clear();
				p->sourceId.clear();
				p->sourceId.insert( p->curkw);
				Term::eval( p);

			}

			void nextLine::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
			}

			void nextLine::eval( ParserInfo* p) {
				p->nextlineSkip();
			}


			void parseRule::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				Term::parseXml( element, p); 
			}

			void parseRule::eval( ParserInfo* p) {
				Term::eval( p);
			}







			void curLine::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
			}

			void curLine::eval( ParserInfo* p) {
				p->strtoparse.clear();
				p->strtoparse =  p->curline;
			}


			parse::Type parse::getTypefromStr( const string& typestr) {
				if (typestr=="UIpos")
					return Type::UIpos;
				if (typestr=="UI")
					return Type::UI;
				if (typestr=="F")
					return Type::F;
				if (typestr=="C")
					return Type::C;
				return Type::UNDEF;
			}

			void parse::parseXml(  tinyxml2::XMLElement* element, ParserInfo* p) {
				m_type = getTypefromStr(element->Attribute("format"));
				m_length = element->IntAttribute("length");
				m_offset = element->IntAttribute("offset");
				m_repeat = element->IntAttribute("repeat");
				m_sep = element->Attribute("separator");
				m_var = element->FirstChildElement("variableAssign")-> Attribute("name");
			}


			void parse::eval(  ParserInfo* p) {
				// parse action
				stringstream ss(p->strtoparse);
				string sep="none";
				if (m_sep !="none")
					sep = m_sep;
				else {
					if (p->formatinfo.separator != "none")
						sep = p->formatinfo.separator;
					else if (m_length==0)
						cerr << " Definition of separator is required to parse keyword :" << p->curkw << "  !" << endl;
				}
				if (sep=="ws")
					sep =' ';
				if (m_type==Type::UIpos) {
					Var<unsigned int>* curvar = new Var<unsigned int>();
					catchValue(ss, curvar, m_offset, m_length, sep, m_repeat);
					//keep only value > 0
					Var<unsigned int>* curvarok = new Var<unsigned int>();
					for(size_t n=0; n<curvar->size(); n++) {
						if (curvar->get(n)>0)
							curvarok->setValue( curvar->get(n));
					}
					delete curvar;
					p->localvar.setVar( m_var, curvarok, vectorVar::VarType::UIpos);
				}
				else if (m_type==Type::UI) {
					Var<unsigned int>* curvar = new Var<unsigned int>();
					catchValue(ss, curvar, m_offset, m_length, sep, m_repeat);
					p->localvar.setVar( m_var, curvar, vectorVar::VarType::UI);
				}
				else if (m_type==Type::F) {
					Var<double>* curvar = new Var<double>();
					catchValue(ss, curvar, m_offset, m_length, sep, m_repeat);
					p->localvar.setVar( m_var, curvar, vectorVar::VarType::F);
				}
				else if (m_type==Type::C) {
					Var<string>* curvar = new Var<string>();
					catchValue(ss, curvar, m_offset, m_length, sep, m_repeat);
					p->localvar.setVar( m_var, curvar, vectorVar::VarType::C);
				}					
			}


			void object::eval( ParserInfo* p) {
				p->curobjtype = m_type;
				if (m_type=="GroupGroups")
					int tutu=1;
				Term::eval( p);
				p->curobjtype.clear();
			}



			//void object::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
			//	m_type = element->Attribute("type");
			//	Term::parseXml( element, p); 
			//}

			void variable::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				m_var = element->Attribute("name");
			}

			void variable::eval( ParserInfo* p) {
				std::vector<VarBase*> loc=p->localvar.getVar( m_var);
				p->strtoparse = loc[0]->get<string>(0); ;
			}

			void objectModelFile::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				Term::parseXml( element, p); 
			}

			void objectNode::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				Term::parseXml( element, p); 
			}

			void objectElement3D::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				Term::parseXml( element, p); 
			}

			void objectElement2D::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				Term::parseXml( element, p); 
			}

			void objectElement1D::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				Term::parseXml( element, p); 
			}

			void objectGroup::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				string contentype = element->Attribute("type");
				if (contentype=="Node")
					m_type = "GroupNode";
				else if (contentype=="Element3D")
					m_type = "GroupElements3D";
				else if (contentype=="Element2D")
					m_type = "GroupElements2D";
				else if (contentype=="Element1D")
					m_type = "GroupElements1D";
				else if (contentype=="Group")
					m_type = "GroupGroups";
				Term::parseXml( element, p); 
			}

			void objectFrame::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				Term::parseXml( element, p); 
			}

			void Method::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				m_methodname = element->Name();
				if (element->FirstChildElement("variable")) {
					m_input = element->FirstChildElement("variable")->Attribute("name");
					m_inputType = Parsed;
				}
				else {
					m_input = element->GetText();
					m_inputType = User;
				}
			}

			void Method::eval( ParserInfo* p) {
				p->curobjmethod.method_name = m_methodname;
				p->curobjmethod.method_input = m_input;
				p->curobjmethod.input_type = m_inputType;
				applyObjectMethod( p);
				p->curobjmethod.clear();
				p->sourceId.clear();
			}



			//void setFile::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
			//	m_var = element->FirstChildElement("variable")->Attribute("name");
			//}

			void setFile::eval( ParserInfo* p) {
				vector<VarBase*> loc = p->localvar.getVar( m_input);
				for (vector<VarBase*>::const_iterator itv=loc.begin(); itv!=loc.end(); ++itv)
					p-> incfiles.push_back( (*itv)->get<string>(0));
			}

			//void setId::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
			//	m_input = element->FirstChildElement("variable")->Attribute("name");
			//}

			//void setId::eval( ParserInfo* p) {
			//	p->curobjmethod = "setId";
			//	p->curobjmethod_input = m_input;
			//	applyObjectMethod( p);
			//	p->curobjmethod.clear();
			//	p->curobjmethod_input.clear();
			//}

			//void setName::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
			//	m_input = element->FirstChildElement("variable")->Attribute("name");
			//}

			//void setName::eval( ParserInfo* p) {
			//	p->curobjmethod = "setName";
			//	p->curobjmethod_input = m_input;
			//	applyObjectMethod( p);
			//	p->curobjmethod.clear();
			//	p->curobjmethod_input.clear();
			//}

			//void setType::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
			//	if (element->FirstChildElement("variable"))
			//		m_input = element->FirstChildElement("variable")->Attribute("name");
			//	else
			//		m_input = element->GetText();
			//}

			//void setType::eval( ParserInfo* p) {
			//	p->curobjmethod = "setType";
			//	p->curobjmethod_input = m_input;
			//	applyObjectMethod( p);
			//	p->curobjmethod.clear();
			//	p->curobjmethod_input.clear();
			//}

			//void setCoord::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
			//	m_input = element->FirstChildElement("variable")->Attribute("name");
			//}

			//void setCoord::eval( ParserInfo* p) {
			//	p->curobjmethod = "setCoord";
			//	p->curobjmethod_input = m_input;
			//	applyObjectMethod( p);
			//	p->curobjmethod.clear();
			//	p->curobjmethod_input.clear();
			//}

			//void setElemDef::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
			//	m_input = element->FirstChildElement("variable")->Attribute("name");
			//}

			//void setElemDef::eval( ParserInfo* p) {
			//	p->curobjmethod = "setElemDef";
			//	p->curobjmethod_input = m_input;
			//	applyObjectMethod( p);
			//	p->curobjmethod.clear();
			//	p->curobjmethod_input.clear();
			//	p->sourceId.clear();
			//}

			void addInGroup::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				m_methodname = element->Name();
				m_input = element->FirstChildElement("variable")->Attribute("name");
				m_inputType = Parsed;
				if (element->FirstChildElement("sourceId")) {
					Term* newterm = p->facTerm.Create("sourceId");
					newterm->parseXml( element->FirstChildElement("sourceId"), p);
					addTerm( newterm);
				}
			}

			void addInGroup::eval( ParserInfo* p) {
				Term::eval( p);
				Method::eval(p);
			}

			void sourceId::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				parseNames( m_source, element);
			}

			void sourceId::eval( ParserInfo* p) {
				p->sourceId = m_source;
			}


			//void setOrigin::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
			//	m_input = element->FirstChildElement("variable")->Attribute("name");
			//}

			//void setOrigin::eval( ParserInfo* p) {
			//	Term::eval( p);
			//	p->curobjmethod = "setOrigin";
			//	p->curobjmethod_input = m_input;
			//	applyObjectMethod( p);
			//	p->curobjmethod.clear();
			//	p->curobjmethod_input.clear();
			//}
				
			//void setFirstAxis::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
			//	m_input = element->FirstChildElement("variable")->Attribute("name");
			//}

			//void setFirstAxis::eval( ParserInfo* p) {
			//	Term::eval( p);
			//	p->curobjmethod = "setFirstAxis";
			//	p->curobjmethod_input = m_input;
			//	applyObjectMethod( p);
			//	p->curobjmethod.clear();
			//	p->curobjmethod_input.clear();
			//}		


			//void setPlane::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
			//	m_input = element->FirstChildElement("variable")->Attribute("name");
			//}

			//void setPlane::eval( ParserInfo* p) {
			//	Term::eval( p);
			//	p->curobjmethod = "setPlane";
			//	p->curobjmethod_input = m_input;
			//	applyObjectMethod( p);
			//	p->curobjmethod.clear();
			//	p->curobjmethod_input.clear();
			//}		
				
			//void setFirstDirection::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
			//	if (element->FirstChildElement("variable"))
			//		m_input = element->FirstChildElement("variable")->Attribute("name");
			//	else
			//		m_input = element->GetText();
			//}

			//void setFirstDirection::eval( ParserInfo* p) {
			//	Term::eval( p);
			//	p->curobjmethod = "setFirstDirection";
			//	p->curobjmethod_input = m_input;
			//	applyObjectMethod( p);
			//	p->curobjmethod.clear();
			//	p->curobjmethod_input.clear();
			//}	

			//void setSecondDirection::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
			//	if (element->FirstChildElement("variable"))
			//		m_input = element->FirstChildElement("variable")->Attribute("name");
			//	else
			//		m_input = element->GetText();
			//}

			//void setSecondDirection::eval( ParserInfo* p) {
			//	Term::eval( p);
			//	p->curobjmethod = "setSecondDirection";
			//	p->curobjmethod_input = m_input;
			//	applyObjectMethod( p);
			//	p->curobjmethod.clear();
			//	p->curobjmethod_input.clear();
			//}


			void applyObjectMethod(  ParserInfo* p) {
				if (p->curobjtype == "Node") {					
					if (p->curobjmethod.method_name == "setId") {
						p->curobjidpiper = apply_setId<Node>(p->curobjmethod, p->localvar, p->femodel, p->curkw);
					}
					else if (p->curobjmethod.method_name == "setCoord") {
						applyMethod< apply_setCoord< Node>>(p->curobjidpiper, p->curobjmethod, p->localvar, p->femodel);
					}
				}
				else if ((p->curobjtype == "Joint_spherical") || (p->curobjtype == "Joint_revolute")) {					
					if (p->curobjmethod.method_name == "setId") {
						p->curobjidpiper = apply_setId<Joint>(p->curobjmethod, p->localvar, p->femodel, p->curkw);
						//string type;
						//if (p->curobjmethod == "Joint_spherical")
						//	type = "spherical";
						//else
						//	type = "revolute";
						//applyMethod< setType<Joint>>(*itm,ito->m_method_input, localvar, femodel, kw, type);
					}
				}


				else if (p->curobjtype == "GroupNode") {					
					if (p->curobjmethod.method_name == "setId") {
						p->curobjidpiper = apply_setId<GroupNode>(p->curobjmethod, p->localvar, p->femodel, p->curkw);
					}
					if (p->curobjmethod.method_name == "setName") {
						applyMethod< apply_setName<GroupNode>>(p->curobjidpiper, p->curobjmethod, p->localvar,  p->femodel);
					}
					else if (p->curobjmethod.method_name == "addInGroup") {
						set<string> kwsource = p->meshcomp[ParserInfo::MESHCOMP::componentNode];
						applyMethod< apply_addInGroup<GroupNode, Node>>(p->curobjidpiper, p->curobjmethod, p->localvar, kwsource, p->femodel);
					}
				}


				else if (p->curobjtype == "Element3D") {
					if (p->curobjmethod.method_name == "setId") {
						p->curobjidpiper = apply_setId<Element3D>(p->curobjmethod, p->localvar, p->femodel, p->curkw);
					}
					else if (p->curobjmethod.method_name == "setElemDef") {
						set<string> kwsource = p->meshcomp[ParserInfo::MESHCOMP::componentNode];
						applyMethod< apply_setElemDef<Element3D>>(p->curobjidpiper, p->curobjmethod, p->localvar, kwsource, p->femodel);
					}

				}

				else if (p->curobjtype == "Element2D") {
					if (p->curobjmethod.method_name == "setId") {
						p->curobjidpiper = apply_setId<Element2D>(p->curobjmethod, p->localvar, p->femodel, p->curkw);
					}
					else if (p->curobjmethod.method_name == "setElemDef") {
						set<string> kwsource = p->meshcomp[ParserInfo::MESHCOMP::componentNode];
						applyMethod< apply_setElemDef<Element2D>>(p->curobjidpiper, p->curobjmethod, p->localvar, kwsource, p->femodel);
					}
				}

				else if (p->curobjtype == "Element1D") {
					if (p->curobjmethod.method_name == "setId") {
						p->curobjidpiper = apply_setId<Element1D>(p->curobjmethod, p->localvar, p->femodel, p->curkw);
					}
					else if (p->curobjmethod.method_name == "setElemDef") {
						set<string> kwsource = p->meshcomp[ParserInfo::MESHCOMP::componentNode];
						applyMethod< apply_setElemDef<Element1D>>(p->curobjidpiper, p->curobjmethod, p->localvar, kwsource, p->femodel);
					}
				}

				else if (p->curobjtype == "GroupElements1D") {					
					if (p->curobjmethod.method_name == "setId") {
						p->curobjidpiper = apply_setId<GroupElements1D>(p->curobjmethod, p->localvar, p->femodel, p->curkw);
					}
					if (p->curobjmethod.method_name == "setName") {
						applyMethod< apply_setName<GroupElements1D>>(p->curobjidpiper, p->curobjmethod, p->localvar,  p->femodel);
					}
					else if (p->curobjmethod.method_name == "addInGroup") {
						set<string> kwsource;
						if (p->sourceId.size()==0)
							kwsource = p->meshcomp[ParserInfo::MESHCOMP::componentElement1D];
						else
							kwsource = p->sourceId;
						applyMethod< apply_addInGroup<GroupElements1D, Element1D>>(p->curobjidpiper, p->curobjmethod, p->localvar, kwsource, p->femodel);
					}
				}

				else if (p->curobjtype == "GroupElements2D") {
					if (p->curobjmethod.method_name == "setId") {
						p->curobjidpiper = apply_setId<GroupElements2D>(p->curobjmethod, p->localvar, p->femodel, p->curkw);
					}
					if (p->curobjmethod.method_name == "setName") {
						applyMethod< apply_setName<GroupElements2D>>(p->curobjidpiper, p->curobjmethod, p->localvar,  p->femodel);
					}
					else if (p->curobjmethod.method_name == "addInGroup") {
						set<string> kwsource;
						if (p->sourceId.size()==0)
							kwsource = p->meshcomp[ParserInfo::MESHCOMP::componentElement2D];
						else
							kwsource = p->sourceId;
						applyMethod< apply_addInGroup<GroupElements2D, Element2D>>(p->curobjidpiper, p->curobjmethod, p->localvar, kwsource, p->femodel);
					}
				}

				else if (p->curobjtype == "GroupElements3D") {
					if (p->curobjmethod.method_name == "setId") {
						p->curobjidpiper = apply_setId<GroupElements3D>(p->curobjmethod, p->localvar, p->femodel, p->curkw);
					}
					if (p->curobjmethod.method_name == "setName") {
						applyMethod< apply_setName<GroupElements3D>>(p->curobjidpiper, p->curobjmethod, p->localvar,  p->femodel);
					}
					else if (p->curobjmethod.method_name == "addInGroup") {
						set<string> kwsource;
						if (p->sourceId.size()==0)
							kwsource = p->meshcomp[ParserInfo::MESHCOMP::componentElement3D];
						else
							kwsource = p->sourceId;
						applyMethod< apply_addInGroup<GroupElements3D, Element3D>>(p->curobjidpiper, p->curobjmethod, p->localvar, kwsource, p->femodel);
					}
				}

				else if (p->curobjtype == "GroupGroups") {
					if (p->curobjmethod.method_name == "setId") {
						p->curobjidpiper = apply_setId<GroupGroups>(p->curobjmethod, p->localvar, p->femodel, p->curkw);
					}
					if (p->curobjmethod.method_name == "setName") {
						applyMethod< apply_setName<GroupGroups>>(p->curobjidpiper, p->curobjmethod, p->localvar,  p->femodel);
					}
					else if (p->curobjmethod.method_name == "addInGroup") {
						set<string> kwsource;
						if (p->sourceId.size()==0) {
							kwsource = p->meshcomp[ParserInfo::MESHCOMP::componentGElement1D];
							kwsource.insert( p->meshcomp[ParserInfo::MESHCOMP::componentGElement2D].begin(), p->meshcomp[ParserInfo::MESHCOMP::componentGElement2D].end());
							kwsource.insert( p->meshcomp[ParserInfo::MESHCOMP::componentGElement3D].begin(), p->meshcomp[ParserInfo::MESHCOMP::componentGElement3D].end());
							kwsource.insert( p->meshcomp[ParserInfo::MESHCOMP::componentGNode].begin(), p->meshcomp[ParserInfo::MESHCOMP::componentGNode].end());
						}
						else
							kwsource = p->sourceId;
						applyMethod< apply_addInGroup<GroupGroups, GroupGroups>>(p->curobjidpiper, p->curobjmethod, p->localvar, kwsource, p->femodel);
					}
				}

				else if (p->curobjtype == "Frame") {
					if (p->curobjmethod.method_name == "setId") {
						p->curobjidpiper = apply_setId<Frame>(p->curobjmethod, p->localvar, p->femodel, p->curkw);
					}
					else if (p->curobjmethod.method_name == "setType") {
						applyMethod< apply_setType<Frame>>(p->curobjidpiper, p->curobjmethod, p->localvar, p->femodel);
					}
					else if (p->curobjmethod.method_name == "setName") {
						applyMethod< apply_setName<Frame>>(p->curobjidpiper, p->curobjmethod, p->localvar, p->femodel);
					}
					else if (p->curobjmethod.method_name == "setOrigin") {
						set<string> kwsource = p->meshcomp[ParserInfo::MESHCOMP::componentNode];
						applyMethod< apply_setOrigin<Frame>>(p->curobjidpiper, p->curobjmethod, p->localvar, kwsource, p->femodel);
					}
					else if (p->curobjmethod.method_name == "setFirstAxis") {
						set<string> kwsource = p->meshcomp[ParserInfo::MESHCOMP::componentNode];
						applyMethod< apply_setFirstAxis<Frame>>(p->curobjidpiper, p->curobjmethod, p->localvar, kwsource, p->femodel);
					}
					else if (p->curobjmethod.method_name == "setPlane") {
						set<string> kwsource = p->meshcomp[ParserInfo::MESHCOMP::componentNode];
						applyMethod< apply_setPlane<Frame>>(p->curobjidpiper, p->curobjmethod, p->localvar, kwsource, p->femodel);
					}
					else if (p->curobjmethod.method_name == "setFirstDirection") {
						applyMethod< apply_setFirstDirection<Frame>>(p->curobjidpiper, p->curobjmethod, p->localvar, p->femodel);
					}
					else if (p->curobjmethod.method_name == "setSecondDirection") {
						applyMethod< apply_setSecondDirection<Frame>>(p->curobjidpiper, p->curobjmethod, p->localvar, p->femodel);
					}
				}






			}


		}
	}
}