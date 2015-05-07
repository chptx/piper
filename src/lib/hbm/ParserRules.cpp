#include "ParserRules.h"

#include "xmlTools.h"
#include "FEModel.h"
#include "Metadata.h"

#include <iostream>
#include <fstream>
#include <algorithm>
#include <set>
#include <time.h>
#include <ctype.h>

#include <boost/filesystem.hpp>

#include "hbm/FEModel.h"
#include "xmlTools.h"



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
				else {
					stringstream str;
					str << "[FAILED] using undefined variable: " << varname<< endl;
					throw std::runtime_error(str.str().c_str());
				}
				return v;
			}


			void vectorVar::setVar( const string varname, VarBase* value) {
				if (map_var.find( varname) == map_var.end()) {
					vector<VarBase*> v;
					map_var[varname]=v;
				}
				map_var[varname].push_back( value);				
			}

			void vectorVar::delVar( const string varname) {
				map<string, vector<VarBase*>>::iterator it=map_var.find( varname);
				if (it != map_var.end()) {
					parser::clear(it->second);
					map_var.erase( it);
				}				
			}


			bool vectorVar::varExist( const string& key) const {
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

			vector<VarBase*> deepCopyVptr( const vector<VarBase*>& v) {
				vector<VarBase*> copy;
				for(vector<VarBase*>::const_iterator it=v.begin(); it!=v.end(); ++it)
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
				m["componentModelParameter"] = MESHCOMP::componentModelParameter;
				return m;
			}

			ParserInfo::Map_Comp_String ParserInfo::m_mapCompstr=ParserInfo::create_mapCompstr();

			void ParserInfo::methodInfo::clear() {
				method_name.clear();
				method_input.clear();
				input_type.clear();
			}

			vector<vector<VarBase*>> ParserInfo::methodInfo::getInput( vectorVar& var) const{
				vector<vector<VarBase*>> vloc;
				for (size_t n=0; n<input_type.size(); n++) {
					vector<VarBase*> loc;
					if (input_type[n]!=Method::MethodInputType::Parsed) {
						Var<string>* curvar = new Var<string>( VarBase::TypeVar::C);
						curvar->setValue( method_input[n]);
						var.setVar( method_input[n], curvar);
					}
					loc = var.getVar( method_input[n]);
					vloc.push_back( loc);
				}
				return vloc;
			}

			void ParserInfo::updateInfo::clear() {
				m_mapvariable.clear();
			}

			void ParserInfo::updateInfo::setNewVariable( const string& variable, const string& objectype, const string& objectmethod ) {
				MethodUdpate tmp;
				tmp.objectmethod = objectmethod;
				tmp.objectype = objectype;
				tmp.objectmethod_userinput.clear();
				m_mapvariable[variable] = tmp;
			}

			void ParserInfo::updateInfo::setNewVariable( const string& variable, const string& objectype, const string& objectmethod, const std::string& userinput ) {
				MethodUdpate tmp;
				tmp.objectmethod = objectmethod;
				tmp.objectype = objectype;
				tmp.objectmethod_userinput = userinput;
				m_mapvariable[variable] = tmp;
			}

			bool ParserInfo::updateInfo::isVariableDefined( const std::string& variable) const {
				if (m_mapvariable.find(variable) != m_mapvariable.end()) 
					return true;
				else
					return false;
			}


			void ParserInfo::updateInfo::getVariableUpdateInfo( const std::string& variable, std::string& objectype, std::string& objectmethod ) const {
				if (isVariableDefined( variable)) {
					MethodUdpate tmp = m_mapvariable.at(variable);
					objectype = tmp.objectype;
					objectmethod = tmp.objectmethod;
				}
			}

			bool ParserInfo::updateInfo::hasUserInput( const std::string& variable) const {
				if (m_mapvariable.at(variable).objectmethod_userinput.size()>0)
					return true;
				else
					return false;
			}

			const std::string& ParserInfo::updateInfo::getUserInput( const std::string& variable) const {
				return m_mapvariable.at(variable).objectmethod_userinput;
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

			notfind::notfind(): pos("start") {
				Condition();
			}

			void notfind::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				m_val = element->Attribute("value");
				if (element->Attribute("pos"))
					pos= element->Attribute("pos");
				Term::parseXml( element, p);
			}

			void notfind::eval( ParserInfo* p) {
				Term::eval( p);
				if (pos=="start") {
					std::string strtoeval( p->strtoparse);
					strtoeval.erase(remove_if(strtoeval.begin(), strtoeval.end(), ::isspace), strtoeval.end());
					if (strtoeval.substr( 0,m_val.size()) != m_val)
						p->condstatus = true;
					else
						p->condstatus = false;
				}
				else if (pos=="any") {
					if (p->strtoparse.find( m_val) == string::npos)
						p->condstatus = true;
					else
						p->condstatus = false;
				}
			}

			void find::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				m_val = element->Attribute("value");
				if (element->Attribute("pos"))
					pos= element->Attribute("pos");
				Term::parseXml( element, p);
			}

			find::find(): pos("start") {
				Condition();
			}

			void find::eval( ParserInfo* p) {
				if (p->curkw=="GROUP")
					int a=1;
				Term::eval( p);
				if (pos=="start") {
					std::string strtoeval( p->strtoparse);
					strtoeval.erase(std::remove_if(strtoeval.begin(), strtoeval.end(), ::isspace), strtoeval.end());
					if (strtoeval.substr( 0,m_val.size()) != m_val)
						p->condstatus = false;
					else
						p->condstatus = true;
				}
				else if (pos=="any") {
					if (p->strtoparse.find( m_val) == string::npos)
						p->condstatus = false;
					else
						p->condstatus = true;
				}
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

			void forEach::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				if (element!=nullptr) {
					m_varfor = element->FirstChildElement("variable")->Attribute("name");
					m_variter = element->FirstChildElement("variableAssign")->Attribute("name");
					element=element->FirstChildElement("body");
					if(element==nullptr) {
						cerr << "[FAILED] Definition of parsing rules: " << endl;
						cerr<< "missing body in a conditional action" << endl;
						return;
					}
					body = p->facTerm.Create( element->Name());
					body->parseXml( element, p);
				}
			}

			forEach::~forEach() {
				if (body!=nullptr) {
					body->clear();
					delete body;
				}
			}


			void forEach::eval( ParserInfo* p) {
				vector<string> loc=p->localvar.getVar(m_varfor).back()->get<string>();
				for (size_t n=0; n<loc.size(); n++) {
					Var<string>* curvar = new Var<string>( VarBase::TypeVar::C);
					curvar->setValue( loc[n]);
					p->localvar.setVar( m_variter, curvar);
					body->eval( p);
					p->localvar.delVar( m_variter);
				}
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
				typename map<string, T*>::const_iterator it=m_map.find(key);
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
				p.actionType = parser::ActionType::PARSE;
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

			Parser::Parser(const string file, ActionType type) {
				p.actionType = type;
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
				Factory<Term>::Register("separator", new separator) ;
				Factory<Term>::Register("meshComponent", new meshComponent) ;
				Factory<Term>::Register("elementOrdering", new elementOrdering) ;
				Factory<Term>::Register("rule", new rule) ;

				// cond
				Factory<Term>::Register("doIf", new doIf) ;
				Factory<Term>::Register("doWhile", new doWhile) ;
				Factory<Term>::Register("condition", new Condition) ;
				Factory<Term>::Register("notfind", new notfind) ;
				Factory<Term>::Register("find", new find) ;
				Factory<Term>::Register("equal", new equal) ;
				Factory<Term>::Register("body", new body) ;
				Factory<Term>::Register("forEach", new forEach) ;

				//parse action
				Factory<Term>::Register("nextLine", new nextLine) ;
				Factory<Term>::Register("parseRule", new parseRule) ;
				Factory<Term>::Register("curLine", new curLine) ;
				Factory<Term>::Register("parse", new parse) ;
				Factory<Term>::Register("variableAssign", new variableAssign) ;
				Factory<Term>::Register("variable", new variable) ;

				//utility
				Factory<Term>::Register("generateId", new generateId) ;
				Factory<Term>::Register("append", new append) ;
				Factory<Term>::Register("assign", new assign) ;
				Factory<Term>::Register("clearVar", new clearVar) ;


				//object 
				Factory<Term>::Register("objectModelFile", new objectModelFile) ;
				Factory<Term>::Register("objectNode", new objectNode) ;
				Factory<Term>::Register("objectElement3D", new objectElement3D) ;
				Factory<Term>::Register("objectElement2D", new objectElement2D) ;
				Factory<Term>::Register("objectElement1D", new objectElement1D) ;
				Factory<Term>::Register("objectGroup", new objectGroup) ;
				Factory<Term>::Register("objectFrame", new objectFrame) ;
				Factory<Term>::Register("objectJoint", new objectJoint) ;
				Factory<Term>::Register("objectParameter", new objectParameter) ;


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
				Factory<Term>::Register("setCenter", new setCenter) ;
				Factory<Term>::Register("setAxis", new setAxis) ;
				Factory<Term>::Register("setFrame", new setFrame) ;
				Factory<Term>::Register("setDof", new setDof) ;
				Factory<Term>::Register("setValue", new setValue) ;

				//				
				Factory<Term>::Register("association", new association) ;

				// parameter
				Factory<Term>::Register("parameter", new parameter) ;
			}




			vector<string> Parser::parsefile(  FEModel* femodel, const string filename, OPTION option) {
				p.curnbline=0;
				vector<string> incfiles;
				ifstream file;
				//try {
					p.incfiles.clear();
					p.curfile = filename;
					p.option = option;
					p.femodel=femodel;
					boost::filesystem::path modelFilePath(p.curfile);
					file.open(modelFilePath.string(), ios::in);
					if(!file.is_open())	{
						stringstream str;
						str << "[FAILED] Parse model file: " << endl;
						str << "Can not open model file: " << modelFilePath.string() << endl;
						throw std::runtime_error(str.str().c_str());
						return p.incfiles;
					}
					p.checkKwList();
					p.stream=&file;
					p.defineKwList();

					while (p.getnextkeyword()) {
						//cout << modelFilePath.filename() <<  p.curkw <<endl;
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
						p.incfiles = incfiles;
					}
					file.close();
					return p.incfiles;
				//}
				//catch(std::exception e) { 
				//	std::cerr<<e.what();
				//	file.close();
				//	return p.incfiles;
				//}
			}


			vector<string> Parser::updatefile(  FEModel* femodel, const string& source, const string& target, vector<string> const& msg) {
				vector<string> incfiles;
				p.incfiles.clear();

				p.curfile = source;
				p.option = OPTION::UPDATE_FILES;
				p.femodel=femodel;
				boost::filesystem::path modelFilePath(p.curfile);
				ifstream file(modelFilePath.string(), ios::in);
				if(!file.is_open())
				{
					cerr << "[FAILED] Update model file: " << endl;
					cerr << "Can not open model file: " << modelFilePath.string() << endl;
				}
				p.stream=&file;

				// open outputfile
				boost::filesystem::path targetFilePath(target);
				ofstream foutfile(targetFilePath.string(), ios::out | ios::trunc);
				p.outstream = &foutfile;
				p.checkKwList();
				p.defineKwList();

				// add msg
				if (msg.size() > 0) {
					for (vector<string>::const_iterator it=msg.begin(); it!=msg.end(); ++it)
						*(p.outstream) << p.myFormatinfo.commcar[0] << " " << *it << endl;
					// add local time
					time_t rawtime;
					struct tm * timeinfo;
					time (&rawtime);
					timeinfo = localtime (&rawtime);
					*(p.outstream) << p.myFormatinfo.commcar[0] << " " << asctime(timeinfo) << endl;
				}

				getline( *(p.stream), p.curline);
				while (p.copykeyword( )) {
					p.curupdatecontext.reset();
					p.curupdatecontext.inkw = true;
					p.keywordrules[p.curkw]->eval( &p);
					copyline( *(p.outstream), p.curupdatecontext.updatelinekw);
					p.curupdatecontext.reset();
					p.curupdatecontext.inkw = false;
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
					p.incfiles = incfiles;
				}
				file.close();
				foutfile.close();
				return p.incfiles;

			}




			bool ParserInfo::getnextkeyword() {
				while (!stream->eof()) {
					if (!isRequestedkeyword( curline)) {
						nextlineSkip();
						if (stream->eof() && isRequestedkeyword( curline)) {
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
				getline_skipcomments(*stream, curline, myFormatinfo.commcar, curnbline);
			}

			void ParserInfo::nextlineSkip( ActionType action) {
				if (action==ActionType::PARSE)
					getline_skipcomments(*stream, curline, myFormatinfo.commcar, curnbline);
				else if (action==ActionType::UPDATE) {

					while (getline (*stream,curline)) {
						if (isComment(curline, myFormatinfo.commcar)){
							curline.erase(curline.find_last_not_of(" \r\t")+1);
							curupdatecontext.updatelinekw.push_back( curline);
							curupdatecontext.isupdateline.push_back( false);
							//curline.clear();
						}
						else  {
							return;
						}

					}
				}

			}


			bool ParserInfo::copykeyword( ) {
				while (!stream->eof()) {
					if (!isRequestedkeyword( curline)) {	
						//if (curline.size()>0)
						*outstream << curline << endl;
						if (stream->eof() && isRequestedkeyword( curline)) {
							return true;
						}
						getline( *stream, curline);
					}
					else {
						return true;
					}
				}
				return false;
			}

			bool ParserInfo::isRequestedkeyword( string& testline) {
				curkw.clear();
				bool spy=false;
				keywordcont::const_iterator itk;
				map<size_t, string> score;
				for (itk=keywordlist.begin(); itk!=keywordlist.end(); ++itk) {
					if ( testline.find( *itk) == 0 ) {
						score[itk->length()]=*itk;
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
				for (vector< Association*>::iterator it=m_ass.begin(); it!=m_ass.end(); ++it) {
					delete *it;
				}
				m_ass.clear();

			}

			void ParserInfo::contextReset() {
				updateline.clear();
				strtoparse.clear();
				localvar.clear();
				sourceId.clear();
				curupdatecontext.reset();
			}

			void ParserInfo::checkKwList() {
				// check if al required rules a re described
				keywordlist.clear();
				keywordlist.insert( myFormatinfo.inckw);

				keywordlist.insert(meshcomp[MESHCOMP::componentNode].begin(), meshcomp[MESHCOMP::componentNode].end()); 
				keywordlist.insert(meshcomp[MESHCOMP::componentElement1D].begin(), meshcomp[MESHCOMP::componentElement1D].end()); 
				keywordlist.insert(meshcomp[MESHCOMP::componentElement2D].begin(), meshcomp[MESHCOMP::componentElement2D].end()); 
				keywordlist.insert(meshcomp[MESHCOMP::componentElement3D].begin(), meshcomp[MESHCOMP::componentElement3D].end()); 

				keywordlist.insert(meshcomp[MESHCOMP::componentGNode].begin(), meshcomp[MESHCOMP::componentGNode].end()); 
				keywordlist.insert(meshcomp[MESHCOMP::componentGElement1D].begin(), meshcomp[MESHCOMP::componentGElement1D].end()); 
				keywordlist.insert(meshcomp[MESHCOMP::componentGElement2D].begin(), meshcomp[MESHCOMP::componentGElement2D].end()); 
				keywordlist.insert(meshcomp[MESHCOMP::componentGElement3D].begin(), meshcomp[MESHCOMP::componentGElement3D].end()); 
				keywordlist.insert(meshcomp[MESHCOMP::componentGGroup].begin(), meshcomp[MESHCOMP::componentGGroup].end()); 
				keywordlist.insert(meshcomp[MESHCOMP::componentFrame].begin(), meshcomp[MESHCOMP::componentFrame].end()); 
				keywordlist.insert(meshcomp[MESHCOMP::componentJoint].begin(), meshcomp[MESHCOMP::componentJoint].end()); 
				keywordlist.insert(meshcomp[MESHCOMP::componentModelParameter].begin(), meshcomp[MESHCOMP::componentModelParameter].end()); 
				//
				//check if rules exist for all keywords to parse
				for (set<string>::const_iterator it=keywordlist.begin(); it!=keywordlist.end(); ++it) {
					if (keywordrules.find(*it) == keywordrules.end()) {
						stringstream str;
						str << "[FAILED] Definition of parsing rules: " << endl;
						str << "Missing rules for Keyword: " << *it << endl;
						keywordlist.clear();
						throw std::runtime_error(str.str().c_str());
						return ;
					}
				}
				keywordlist.clear();
			}

			void ParserInfo::defineKwList() {
				// get keyword to parser regarding option
				keywordlist.clear();
				keywordlist.insert( myFormatinfo.inckw);
				if (option==OPTION::MESH_ONLY) {
					keywordlist.insert(meshcomp[MESHCOMP::componentNode].begin(), meshcomp[MESHCOMP::componentNode].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentElement1D].begin(), meshcomp[MESHCOMP::componentElement1D].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentElement2D].begin(), meshcomp[MESHCOMP::componentElement2D].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentElement3D].begin(), meshcomp[MESHCOMP::componentElement3D].end()); 
				}
				if (option==OPTION::UPDATE_FILES) {
					keywordlist.insert(meshcomp[MESHCOMP::componentNode].begin(), meshcomp[MESHCOMP::componentNode].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentModelParameter].begin(), meshcomp[MESHCOMP::componentModelParameter].end()); 
				}
				else if (option==OPTION::DECLA_ONLY) { // TODO: here emulate file with metadata in Vendorformat
					keywordlist.insert(meshcomp[MESHCOMP::componentGNode].begin(), meshcomp[MESHCOMP::componentGNode].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentGElement1D].begin(), meshcomp[MESHCOMP::componentGElement1D].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentGElement2D].begin(), meshcomp[MESHCOMP::componentGElement2D].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentGElement3D].begin(), meshcomp[MESHCOMP::componentGElement3D].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentGGroup].begin(), meshcomp[MESHCOMP::componentGGroup].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentFrame].begin(), meshcomp[MESHCOMP::componentFrame].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentJoint].begin(), meshcomp[MESHCOMP::componentJoint].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentModelParameter].begin(), meshcomp[MESHCOMP::componentModelParameter].end()); 
					// remove kw already parse in mesh_only
					keywordcont tmp;
					set_difference( keywordlist.begin(), keywordlist.end(), 
						meshcomp[MESHCOMP::componentNode].begin(), meshcomp[MESHCOMP::componentNode].end(), inserter( tmp, tmp.begin()));
					keywordlist.clear();
					keywordlist=tmp;
					tmp.clear();
					set_difference( keywordlist.begin(), keywordlist.end(), 
						meshcomp[MESHCOMP::componentElement1D].begin(), meshcomp[MESHCOMP::componentElement1D].end(), inserter( tmp, tmp.begin()));
					keywordlist.clear();
					keywordlist=tmp;
					tmp.clear();
					set_difference( keywordlist.begin(), keywordlist.end(), 
						meshcomp[MESHCOMP::componentElement2D].begin(), meshcomp[MESHCOMP::componentElement2D].end(), inserter( tmp, tmp.begin()));
					keywordlist.clear();
					keywordlist=tmp;
					tmp.clear();
					set_difference( keywordlist.begin(), keywordlist.end(), 
						meshcomp[MESHCOMP::componentElement3D].begin(), meshcomp[MESHCOMP::componentElement3D].end(), inserter( tmp, tmp.begin()));
					keywordlist.clear();
					keywordlist=tmp;
					tmp.clear();
				}
			}

			void formatInformation::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				p->myFormatinfo.format=element->Attribute("format");
				Term::parseXml( element, p);
			}


			void comment::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				parseNames(p->myFormatinfo.commcar, element);
				Term::parseXml( element,p);
			}

			void include::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				p->myFormatinfo.inckw=element->GetText();
				Term::parseXml( element,p);
			}


			void separator::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				p->myFormatinfo.separator=element->GetText();
				if (p->myFormatinfo.separator=="ws") {
					p->myFormatinfo.separator =' ';
				}
				Term::parseXml( element, p);
			}

			void meshComponent::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				element=element->FirstChildElement();
				set<string>  setkw;
				while(element!=nullptr) {
					string cur=element->Name();
					if (cur!="elementOrdering") {
						parseNames(setkw, element);
						p->meshcomp[p->m_mapCompstr[element->Name()]] = setkw;
						setkw.clear();
					}
					else {
						Term* newterm = p->facTerm.Create( element->Name());
						newterm->parseXml( element, p);
					}
					element = element->NextSiblingElement();
				}
			}

			void elementOrdering::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				element=element->FirstChildElement();
				while(element!=nullptr) {
					vector<Id> order;
					parseIds( order, element);
					string cur =element->Value();
					if (cur=="penta")
						Element::setOrderForType( ElementType::ELT_PENTA, order);
					else if (cur=="hexa")
						Element::setOrderForType( ElementType::ELT_HEXA, order);
					element = element->NextSiblingElement();
				}
				delete this;
			}

			void rule::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				if (element!=nullptr) {
					ParserInfo::Kw Kw=element->Attribute("keyword");
					p->curkw = Kw;
					p->curupdateinfo.clear();
					Term::parseXml( element, p); 
					p->keywordrules[Kw]=this;
					p->keywordrulesupdate[Kw] = p->curupdateinfo;
					p->curupdateinfo.clear();
				}
			}

			void rule::eval( ParserInfo* p) {
				p->contextReset();
				p->sourceId.insert( p->curkw);
				Term::eval( p);

			}

			void nextLine::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
			}

			void nextLine::eval( ParserInfo* p) {
				if (p->actionType == UPDATE) {
					//if ((p->curupdatecontext.updatelinekw.size()==0) ||(p->curupdatecontext.updatelinekw.rbegin()->compare(p->curline))) {
					if ((p->curupdatecontext.updatelinekw.size()==0) ||
						(p->curupdatecontext.updatelinekw.rbegin()->compare(p->curline)) ||
						(*(p->curupdatecontext.isupdateline.rbegin()) == false)) {
						p->curupdatecontext.updatelinekw.push_back( p->curline);
						p->curupdatecontext.isupdateline.push_back( false);
					}
				}

				p->nextlineSkip( p->actionType);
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


			void generateId::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				m_start=element->FirstChildElement("start")->FirstChildElement("variable")->Attribute("name");
				m_end=element->FirstChildElement("end")->FirstChildElement("variable")->Attribute("name");
				m_var=element->FirstChildElement("variableAssign")->Attribute("name");
			}


			void generateId::eval( ParserInfo* p) {
				vector<VarBase*> start = p->localvar.getVar(m_start);
				vector<VarBase*> end = p->localvar.getVar(m_end);
				Id idstart= start[start.size()-1]->get<Id>(0);
				Id idend= end[end.size()-1]->get<Id>(0);
				Var<Id>* curvar = new Var<Id>( VarBase::TypeVar::UIpos);
				for(Id n=idstart; n<=idend; n++) {
					curvar->setValue( n);
				}
				p->localvar.setVar( m_var, curvar);
			}

			void append::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				m_value=element->Attribute("value");
				m_var=element->FirstChildElement("variable")->Attribute("name");
				if (element->FirstChildElement("variableAssign"))
					m_varassign=element->FirstChildElement("variableAssign")->Attribute("name");
				else
					m_varassign=m_var;
			}

			void append::eval( ParserInfo* p) {
				string tmp=p->localvar.getVar(m_var).back()->get<string>(0) + m_value;
				Var<string>* curvar = new Var<string>( VarBase::TypeVar::C);
				curvar->setValue( tmp);
				p->localvar.setVar( m_varassign, curvar);
			}

			void clearVar::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				element=element->FirstChildElement("variable");
				while(element!=nullptr) {
					string curvar = element->Attribute("name");
					m_var.push_back( curvar);
					element=element->NextSiblingElement("variable");
				}
			}

			void clearVar::eval( ParserInfo* p) {
				for(vector<string>::const_iterator it=m_var.begin(); it!=m_var.end(); ++it) {
					p->localvar.delVar( *it);
				}
			}


			void assign::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				if (element->FirstChildElement("variable"))
					m_var=element->FirstChildElement("variable")->Attribute("name");
				else
					m_var="none";
				if (element->FirstChildElement("value"))
					m_value=element->FirstChildElement("value")->GetText();
				else
					m_value="none";
				m_varassign=element->FirstChildElement("variableAssign")->Attribute("name");
			}

			void assign::eval( ParserInfo* p) {
				if (m_var!="none")
					p->localvar.setVar( m_varassign, p->localvar.getVar(m_var).back()->clone());
				else if (m_value!="none") {
					Var<string>* curvar = new Var<string>(VarBase::TypeVar::C);
					curvar->setValue( m_value);
					p->localvar.setVar( m_varassign, curvar);
				}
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
				param.m_length = element->IntAttribute("length");
				param.m_offset = element->IntAttribute("offset");
				param.m_repeat = element->IntAttribute("repeat");
				if (element->Attribute("separator")) {
					param.m_sep = element->Attribute("separator");
					if (param.m_sep=="ws") {
						param.m_sep =' ';
					}
				}
				else
					param.m_sep="none";				
				if (element->Attribute("offsetrepeat"))
					param.m_offrepeat = element->IntAttribute("offsetrepeat");
				else {
					if (param.m_length!=0)
						param.m_offrepeat = 0;
					else
						param.m_offrepeat=1;
				}
				m_var = element->FirstChildElement("variableAssign")-> Attribute("name");
				//
				if ((param.m_sep =="none") && (p->myFormatinfo.separator != "none"))
					param.m_sep = p->myFormatinfo.separator;
			}


			void parse::eval(  ParserInfo* p) {
				// parse action
				if (param.m_sep==" ") {
					// replace tabulation by white space in cur string to parse
					replace( p->strtoparse.begin(), p->strtoparse.end(), '\t', ' ');
				}
				stringstream ss(p->strtoparse);

				if (p->actionType == UPDATE) {
					if ((p->curupdatecontext.updatelinekw.size()>0) && (*(p->curupdatecontext.updatelinekw.rbegin()) !=  p->strtoparse)) {
						p->curupdatecontext.updatelinekw.push_back( p->strtoparse);
						p->curupdatecontext.isupdateline.push_back( true);
						p->curupdatecontext.count++;
					}
					else if (p->curupdatecontext.updatelinekw.size()==0) {
						p->curupdatecontext.updatelinekw.push_back( p->strtoparse);
						p->curupdatecontext.isupdateline.push_back( true);
						p->curupdatecontext.count++;
					}
				}
				if (p->actionType == UPDATE) {
					p->curupdatecontext.map_count_var[p->curupdatecontext.count].insert( m_var);
				}

				try {
					if (m_type==Type::UIpos) {
						Var<unsigned int>* curvar = new Var<unsigned int>( VarBase::TypeVar::UI);
						catchValue(ss, curvar, param, m_var);
						//keep only value > 0
						Var<unsigned int>* curvarok = new Var<unsigned int>(VarBase::TypeVar::UI);
						for(size_t n=0; n<curvar->size(); n++) {
							if (curvar->get(n)>0) {
								curvarok->setValue( curvar->get(n));
							}
						}
						delete curvar;
						curvarok->setParam( param);
						p->localvar.setVar( m_var, curvarok);
					}
					else if (m_type==Type::UI) {
						Var<unsigned int>* curvar = new Var<unsigned int>(VarBase::TypeVar::UI);
						catchValue(ss, curvar, param, m_var);
						curvar->setParam( param);
						p->localvar.setVar( m_var, curvar);
					}
					else if (m_type==Type::F) {
						Var<double>* curvar = new Var<double>(VarBase::TypeVar::F);
						catchValue(ss, curvar, param, m_var);
						curvar->setParam( param);
						p->localvar.setVar( m_var, curvar);
					}
					else if (m_type==Type::C) {
						Var<string>* curvar = new Var<string>(VarBase::TypeVar::C);
						catchValue(ss, curvar, param, m_var);
						curvar->setParam( param);
						p->localvar.setVar( m_var, curvar);
					}		
				}
				catch(std::exception e) {
					std::stringstream str;
					str << e.what() << endl;
					FileParts fp=fileparts(p->curfile);
					str << "file :" << fp.name << fp.ext << " at line number " << p->curnbline  << endl;
					throw std::runtime_error(str.str().c_str());
					return ;
				}
				//if ((p->actionType == UPDATE)  && (p->keywordrulesupdate[p->curkw].isVariableDefined( m_var))) {

				//	// object associated with this kw and variable name
				//	std::string objectype, objectmethod;
				//	p->keywordrulesupdate[p->curkw].getVariableUpdateInfo( m_var, objectype, objectmethod );
				//	//std::string method=p->keywordrulesupdate[p->curkw];
				//	//
				////	p->curobjmethod.clear();
				////	p->curobjtype = objectype ;
				////	p->curobjmethod.method_name = objectmethod;
				////	p->curobjmethod.method_input.push_back( m_var);
				////	p->curobjmethod.input_type.push_back( Method::MethodInputType::Parsed);
				////	if (p->keywordrulesupdate[p->curkw].hasUserInput( m_var)) {
				////		p->curobjmethod.method_input.push_back( p->keywordrulesupdate[p->curkw].getUserInput( m_var));
				////		p->curobjmethod.input_type.push_back( Method::MethodInputType::User);
				////	}
				////	applyUpdateObjectMethod( p);
				////	p->curobjmethod.clear();
				////	p->sourceId.clear();
				//}

			}


			void object::eval( ParserInfo* p) {
				p->curobjtype = m_type;
				Term::eval( p);
				p->curobjtype.clear();
			}

			void object::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				p->curobjtype = m_type;
				Term::parseXml( element, p); 
				p->curobjtype.clear();
			}


			void variable::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				m_var = element->Attribute("name");
			}

			void variable::eval( ParserInfo* p) {
				vector<VarBase*> loc=p->localvar.getVar( m_var);
				p->strtoparse = loc[loc.size()-1]->get<string>(0); ;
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
				object::parseXml( element, p); 
			}


			void objectJoint::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				//m_subtypejoint = element->Attribute("type");
				Term::parseXml( element, p); 
			}

			void objectJoint::eval( ParserInfo* p) {
				//if (m_subtypejoint=="REVOLUTE") 
				//	m_type = "JointRevolute";
				//else if (m_subtypejoint=="SPHERICAL") 
				//	m_type = "JointSpherical";
				object::eval( p);
			}


			//void objectParameter::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
			//	Term::parseXml( element, p); 
			//}

			void Method::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				m_methodname = element->Name();
				if (element->FirstChildElement("variable")) {
					m_input.push_back( element->FirstChildElement("variable")->Attribute("name"));
					m_inputType.push_back( Parsed);
				}
				else {
					m_input.push_back( element->GetText());
					m_inputType.push_back( User);
				}
				setupdateInfo( p);
			}

			void Method::setupdateInfo( ParserInfo* p) {

				if (m_input.size()==1)
					p->curupdateinfo.setNewVariable( m_input[0], p->curobjtype, m_methodname);
				else
					p->curupdateinfo.setNewVariable( m_input[0], p->curobjtype, m_methodname, m_input[1]);
			}

			void Method::eval( ParserInfo* p) {
				p->curobjmethod.clear();
				if (p->actionType == ActionType::PARSE) {
					p->curobjmethod.method_name = m_methodname;
					p->curobjmethod.method_input = m_input;
					p->curobjmethod.input_type = m_inputType;
					applyObjectMethod( p);
				}
				else if ((p->actionType == ActionType::UPDATE) && ((p->curobjtype=="Node")||(p->curobjtype=="Parameter"))) {
					p->curobjmethod.clear();
					p->curobjmethod.method_name = m_methodname;
					p->curobjmethod.method_input =  m_input;
					p->curobjmethod.input_type = m_inputType;
					applyUpdateObjectMethod( p);
					p->curobjmethod.clear();
				}
				p->sourceId.clear();
			}

			void setFile::eval( ParserInfo* p) {
				vector<VarBase*> loc = p->localvar.getVar( m_input[0]);
				for (vector<VarBase*>::const_iterator itv=loc.begin(); itv!=loc.end(); ++itv)
					p-> incfiles.push_back( (*itv)->get<string>(0));
				if (p->actionType == UPDATE) {
					copyline( *(p->outstream), p->curupdatecontext.updatelinekw);
					p->curupdatecontext.reset();
				}
			}

			void setId::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				m_methodname = element->Name();
				m_input.push_back( element->FirstChildElement("variable")->Attribute("name"));
				m_inputType.push_back( Parsed);
				if (element->Attribute("source")) {
					m_input.push_back( element->Attribute("source"));
					m_inputType.push_back( User);
				}
				setupdateInfo( p);
			}

				
			void addInGroup::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				m_methodname = element->Name();
				m_input.push_back( element->FirstChildElement("variable")->Attribute("name"));
				m_inputType.push_back( Parsed);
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

			void setOrigin::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				m_methodname = element->Name();
				m_input.push_back( element->FirstChildElement("variable")->Attribute("name"));
				m_inputType.push_back( Parsed);
				m_input.push_back( element->Attribute("type"));
				m_inputType.push_back( User);
			}

			void setFirstAxis::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				m_methodname = element->Name();
				m_input.push_back( element->FirstChildElement("variable")->Attribute("name"));
				m_inputType.push_back( Parsed);
				m_input.push_back( element->Attribute("type"));
				m_inputType.push_back( User);
			}

			void setPlane::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				m_methodname = element->Name();
				m_input.push_back( element->FirstChildElement("variable")->Attribute("name"));
				m_inputType.push_back( Parsed);
				m_input.push_back( element->Attribute("type"));
				m_inputType.push_back( User);
			}

			void setDof::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				m_methodname = element->Name();
				m_input.push_back( element->GetText());
				m_inputType.push_back( User);
			}
			
			void setValue::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				m_methodname = element->Name();
				if (element->FirstChildElement("value")->FirstChildElement("variable")) {
					m_input.push_back( element->FirstChildElement("value")->FirstChildElement("variable")->Attribute("name"));
					m_inputType.push_back( Parsed);
				}
				else {
					m_input.push_back( element->FirstChildElement("value")->GetText());
					m_inputType.push_back( User);
				}			
				m_input.push_back( element->FirstChildElement("type")->GetText());
				m_inputType.push_back( User);
				//
				setupdateInfo( p);
			}


			void parameter::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				// fill context to keep this information 
				string paramname = element->Attribute("name");
				if (element->FirstChildElement("keyword")) {
					element = element->FirstChildElement("keyword");
					vector<IdFormat> vidf;
					while (element!=nullptr) {
						string kw= element->Attribute("kw");
						if (element->FirstChildElement("id")) {
							VId vid;
							parseIds(vid, element->FirstChildElement("id"));
							for (VId::const_iterator it=vid.begin(); it!=vid.end(); ++it) {
								IdFormat cur( kw, *it);
								vidf.push_back( cur);
							}
						}
						else if (element->FirstChildElement("name")) {
							vector<string> namekw;
							parseNames(namekw, element->FirstChildElement("name"));
							for (vector<string>::const_iterator it=namekw.begin(); it!=namekw.end(); ++it) {
								IdFormat cur( kw, *it);
								vidf.push_back( cur);
							}
						}
						element = element->NextSiblingElement("keyword");
					}
					p->parametercontext[paramname] = vidf;
				}
				else {
					set<string> entityname;
					parseNames(entityname, element->FirstChildElement("entityass"));	
					p->parameterentity[paramname] = entityname;
				}
			}


			void applyUpdateObjectMethod( ParserInfo* p) {
				if (p->curobjtype == "Parameter") {	
					if (p->curobjmethod.method_name == "setId") {
						VId id;
						apply_getId<FEModelParameter>( id, p->curobjmethod, p->localvar, p->femodel, p->curkw);
						p->curobjidpiper.clear();
						p->curobjidpiper= id;

						//p->curobjidpiper = apply_getId<FEModelParameter>(p->curobjmethod, p->localvar, p->femodel, p->curkw);
					}
					else if (p->curobjmethod.method_name == "setValue") {
						if (p->curobjidpiper.size()>0) {
							VId::const_iterator itvid=p->curobjidpiper.begin();
							vector<string>::iterator itstr=p->curupdatecontext.updatelinekw.begin();
							vector<bool>::const_iterator itbool;
							//
							vector<vector<VarBase*>> vloc = p->curobjmethod.getInput( p->localvar);
							vector<VarBase*> loc=vloc[0];
							ParseParam pp=loc[0]->getParam();
							string paramname = vloc[1].back()->get<std::string>( 0);
							int count=0;
							for (itbool=p->curupdatecontext.isupdateline.begin(); itbool!=p->curupdatecontext.isupdateline.end(); ++itbool) {
								if (*itbool) { 
									if (p->curupdatecontext.map_count_var[count].find(p->curobjmethod.method_input[0])!= 
										p->curupdatecontext.map_count_var[count].end()) {
											stringstream ss;
											vector<double> paramvalue=p->femodel->get<FEModelParameter>(  *itvid)->get( paramname);
											//
											updateValueCoord( *itstr, ss, paramvalue, pp);
											*itstr= std::string(ss.str());
											//
											++itvid;
											++itstr;
											count++;
									}
									else {
										++itstr;
										count++;
									}
								}
								else {
									++itstr;
								}
							}
						}
						//copyline( *(p->outstream), p->curupdatecontext.updatelinekw);
						//p->curupdatecontext.reset();
					}
				}


				else if (p->curobjtype == "Node") {	
					if (p->curobjmethod.method_name == "setId") {
						VId id;
						apply_getId<Node>( id, p->curobjmethod, p->localvar, p->femodel, p->curkw);
						p->curobjidpiper.clear();
						p->curobjidpiper= id;
					}
					else if (p->curobjmethod.method_name == "setCoord") {
						VId::const_iterator itvid=p->curobjidpiper.begin();
						vector<string>::iterator itstr=p->curupdatecontext.updatelinekw.begin();
						vector<bool>::const_iterator itbool;
						//
						vector<vector<VarBase*>> vloc = p->curobjmethod.getInput( p->localvar);
						vector<VarBase*> loc=vloc[0];
						ParseParam pp=loc[0]->getParam();
						//
						for (itbool=p->curupdatecontext.isupdateline.begin(); itbool!=p->curupdatecontext.isupdateline.end(); ++itbool) {
							if (*itbool) {
								stringstream ss;
								Nodecoord coord=p->femodel->get<Node>( *itvid)->get();
								vector<double> newcoord;
								newcoord.push_back( coord.getX());
								newcoord.push_back( coord.getY());
								newcoord.push_back( coord.getZ());
								//
								updateValueCoord( *itstr, ss, newcoord, pp);
								*itstr= std::string(ss.str());
								//
								++itvid;
								++itstr;
							}
							else {
								++itstr;
							}
						}
						//copyline( *(p->outstream), p->curupdatecontext.updatelinekw);
						//p->curupdatecontext.reset();
					}
				}
			}

			void applyObjectMethod(  ParserInfo* p) {
				if (p->curobjtype == "Parameter") {	
					if (p->curobjmethod.method_name == "setId") {
						p->curobjidpiper = apply_setId<FEModelParameter>(p->curobjmethod, p->localvar, p->femodel, p->curkw);
					}
					else if (p->curobjmethod.method_name == "setValue") {
						applyMethod< apply_setValue< FEModelParameter>>(p->curobjidpiper, p->curobjmethod, p->localvar, p->femodel);
					}
				}

				if (p->curobjtype == "Node") {	
					if (p->curobjmethod.method_name == "setId") {
						p->curobjidpiper = apply_setId<Node>(p->curobjmethod, p->localvar, p->femodel, p->curkw);
					}
					else if (p->curobjmethod.method_name == "setCoord") {
						applyMethod< apply_setCoord< Node>>(p->curobjidpiper, p->curobjmethod, p->localvar, p->femodel);
					}
				}


				else if (p->curobjtype == "Joint") {					
					if (p->curobjmethod.method_name == "setId") {
						p->curobjidpiper = apply_setId<FEJoint>(p->curobjmethod, p->localvar, p->femodel, p->curkw);
					}
					if (p->curobjmethod.method_name == "setType") {
						applyMethod< apply_setType<FEJoint>>(p->curobjidpiper, p->curobjmethod, p->localvar, p->femodel);
					}
					else if (p->curobjmethod.method_name == "setCenter") {
						set<string> kwsource = p->meshcomp[ParserInfo::MESHCOMP::componentNode];
						applyMethod< apply_setCenter<FEJoint>>(p->curobjidpiper, p->curobjmethod, p->localvar, kwsource, p->femodel);
					}
					else if (p->curobjmethod.method_name == "setAxis") {
						set<string> kwsource = p->meshcomp[ParserInfo::MESHCOMP::componentNode];
						applyMethod< apply_setAxis<FEJoint>>(p->curobjidpiper, p->curobjmethod, p->localvar, kwsource, p->femodel);
					}
					else if (p->curobjmethod.method_name == "setDof") {
						set<string> kwsource = p->meshcomp[ParserInfo::MESHCOMP::componentNode];
						applyMethod< apply_setDof<FEJoint>>(p->curobjidpiper, p->curobjmethod, p->localvar, kwsource, p->femodel);
					}
				}


				//else if (p->curobjtype == "JointSpherical") {					
				//	if (p->curobjmethod.method_name == "setId") {
				//		p->curobjidpiper = apply_setId<FEJoint>(p->curobjmethod, p->localvar, p->femodel, p->curkw);
				//	}
				//	else if (p->curobjmethod.method_name == "setCenter") {
				//		set<string> kwsource = p->meshcomp[ParserInfo::MESHCOMP::componentNode];
				//		applyMethod< apply_setCenter<FEJoint>>(p->curobjidpiper, p->curobjmethod, p->localvar, kwsource, p->femodel);
				//	}
				//}					
					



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


			void updateValueCoord( string& str, stringstream& ss, vector<double>& coord, const ParseParam& pp) {
				if (pp.m_length>0) // fiexed format
					updateValueinLineFixeFormat( str, ss, coord, pp);
				else
					updateValueinLineSeparatorFormat( str, ss, coord, pp);
			}

			void updateValueinLineFixeFormat( string& str, stringstream& ss, vector<double>& coord, const ParseParam& pp) {
				if (pp.m_offset>0) {
					ss << str.substr(0, pp.m_offset);
					str.erase(0, pp.m_offset);
				}
				unsigned int n=0;
				while (n<pp.m_repeat) {
					ss << setw( pp.m_length) << coord[n];
					str.erase(0, pp.m_length);
					//ss << str.substr(0, pp.m_length);
					if (pp.m_offrepeat > 0) {
						ss << str.substr(0, pp.m_length);
						str.erase(0, pp.m_offrepeat);
					}
					n++;
				}
				if (str.size() > 0)
					ss << str;
			}

			void updateValueinLineSeparatorFormat( string& str, stringstream& ss, vector<double>& coord, const ParseParam& pp) {
				//find separator in line
				std::vector<std::string> tokens;
				if (pp.m_sep==" ")
					boost::split(tokens, str, boost::is_any_of(pp.m_sep), boost::token_compress_on);
				else
					boost::split(tokens, str, boost::is_any_of(pp.m_sep));
				// offset
				for (int n=0; n<pp.m_offset; n++) {
					ss << tokens[0] << pp.m_sep;
					tokens.erase( tokens.begin());
				}
				unsigned int n=0;
				while (n<pp.m_repeat) {
					ss << coord[n] <<  pp.m_sep;
					tokens.erase( tokens.begin());
					if (pp.m_offrepeat > 1) {
						for (int n=0; n<pp.m_offrepeat; n++) {
							ss << tokens[0] << pp.m_sep;
							tokens.erase( tokens.begin());
						}
					}
					n++;
				}
				// end of line
				while (tokens.size()>0) {
					if (tokens.size()==1)
						ss << tokens[0];
					else
						ss << tokens[0] << pp.m_sep;
					tokens.erase( tokens.begin());
				}
			}
























			//void Association::addId(const set<Id>& id) {
			//	entity_id.insert(id.begin(), id.end());
			//}



			void AssociationEntity::parseXml( tinyxml2::XMLElement* element) {
				type = TYPE::ENTITY;
				name = element->Attribute("name");
				element = element->FirstChildElement("keyword");
				entity_idf = keywordParseXml( element);
				if (name=="Auto")
					setAuto();
			}

			void AssociationEntity::fillMetadata( Metadata& metadata, FEModel* femodel) {
				if (entity_idf.size()>0) {
					Entity newentity;
					// based on keyword, get type of mesh component
					for (vector<IdFormat>::const_iterator it=entity_idf.begin(); it!=entity_idf.end(); ++it) {
						if (!GroupGroups::isRegisteredIdFormat( *it)) {
							stringstream str;
							str << "[FAILED] For entity: " << name << endl;
							str << " Group (" << it->m_k() <<"-"<<it->m_id().m_id()<<"-"<<it->m_id().m_idstr() <<") is not defined in model"<<endl;
							throw std::runtime_error(str.str().c_str());
						}
						Id id = GroupGroups::getIdfromIdFormat( *it) ;
						if (femodel->idExist<GroupElements1D>( id)) {
							if (name!="Auto") {
								newentity.setName( name);
								newentity.groupElement1D.insert(id);
								//metadata.addEntity( newentity);
							}
							else {
								newentity.setName( femodel->get<GroupElements1D>( id)->getName());
								newentity.groupElement1D.insert( id);
								//metadata.addEntity( newentity);
							}
						}
						else if (femodel->idExist<GroupElements2D>( id)) {
							if (name!="Auto") {
								newentity.setName( name);
								newentity.groupElement2D.insert(id);
								//metadata.addEntity( newentity);
							}
							else {
								newentity.setName( femodel->get<GroupElements2D>( id)->getName());
								newentity.groupElement2D.insert( id);
								//metadata.addEntity( newentity);
							}
						}
						else if (femodel->idExist<GroupElements3D>( id)) {
							if (name!="Auto") {
								newentity.setName( name);
								newentity.groupElement3D.insert(id);
								//metadata.addEntity( newentity);
							}
							else {
								newentity.setName( femodel->get<GroupElements3D>( id)->getName());
								newentity.groupElement3D.insert( id);
								//metadata.addEntity( newentity);
							}
						}
						else if (femodel->idExist<GroupGroups>( id)) {
							if (name!="Auto") {
								newentity.setName( name);
								set<Id> vgid=femodel->get<GroupGroups>( id)->get();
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
								//metadata.addEntity( newentity);
							}
							else {
								newentity.setName( femodel->get<GroupGroups>( id)->getName());
								set<Id> vgid=femodel->get<GroupGroups>( id)->get();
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
								//metadata.addEntity( newentity);
							}
						}
						if (name=="Auto") {
							metadata.addEntity( newentity);
							newentity.groupNode.clear();
							newentity.groupElement1D.clear();
							newentity.groupElement2D.clear();
							newentity.groupElement3D.clear();
						}
					}
					if (name!="Auto")
						metadata.addEntity( newentity);
				}
			}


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
					stringstream str;
					str << "[FAILED] For landmarks: " << name << endl;
					str << "Invalid type for landmark :" << name << "." << endl;
					throw std::runtime_error(str.str().c_str());
					return;
				}
				element = element->FirstChildElement("keyword");
				entity_idf = keywordParseXml( element);
				if (name=="Auto")
					setAuto();
			}

			vector<IdFormat> keywordParseXml( tinyxml2::XMLElement* element) {
				vector<IdFormat> vidf;
				while (element!=nullptr) {
					string kw =element->Attribute("kw");
					if (element->FirstChildElement("id")) {
						VId vid;
						parseIds( vid, element->FirstChildElement("id"));
						for (VId::const_iterator it=vid.begin(); it!=vid.end(); ++it) {
							IdFormat idf(kw, *it);
							vidf.push_back( idf);
						}
					}
					if (element->FirstChildElement("name")) {
						vector<string> vname;
						parseNames( vname, element->FirstChildElement("name"));
						for (vector<string>::const_iterator it=vname.begin(); it!=vname.end(); ++it) {
							IdFormat idf(kw, *it);
							vidf.push_back( idf);
						}
					}
					element = element->NextSiblingElement("keyword");
				}
				return vidf;
			}

			void AssociationLandmarks::fillMetadata( Metadata& metadata, FEModel* femodel) {
				if (entity_idf.size()>0) {
					SId idgn;
					for (vector<IdFormat>::const_iterator it=entity_idf.begin(); it!=entity_idf.end(); ++it) {
						if (!GroupGroups::isRegisteredIdFormat( *it)) {
							stringstream str;
							str << "[FAILED] For landmarks: " << name << endl;
							str << " Group (" << it->m_k() <<"-"<<it->m_id().m_id()<<"-"<<it->m_id().m_idstr() <<") is not defined in model"<<endl;
							throw std::runtime_error(str.str().c_str());
						}
						idgn.insert( GroupNode::getIdfromIdFormat( *it));
					}
					if (name!="Auto") {
						Landmark newlandmark( name, m_typelandmark, idgn);
						metadata.addLandmark( newlandmark);
					}
					else {
						Landmark newlandmark(femodel->get<GroupNode>( GroupNode::getIdfromIdFormat( *entity_idf.begin()))->getName(),m_typelandmark, idgn);
						metadata.addLandmark( newlandmark);
					}
				}
			}

            void AssociationControlPoint::parseXml( tinyxml2::XMLElement* element) {
                type = TYPE::CONTROLPOINT;
                _id = std::atoi(element->Attribute("id"));
				_ctrlPtRole = std::string(element->Attribute("role"));
				
				element = element->FirstChildElement("keyword");
                entity_idf = keywordParseXml( element);

			//	if (name=="Auto")
			//		setAuto();
			}

            void AssociationControlPoint::fillMetadata( Metadata& metadata, FEModel* femodel) {
				if (entity_idf.size()>0) {         
					SId idgn;
					for (vector<IdFormat>::const_iterator it=entity_idf.begin(); it!=entity_idf.end(); ++it) {
						if (!GroupGroups::isRegisteredIdFormat( *it)) {
							stringstream str;
							str << "[FAILED] For controlpoint: " << _id << endl;
							str << " Group (" << it->m_k() <<"-"<<it->m_id().m_id()<<"-"<<it->m_id().m_idstr() <<") is not defined in model"<<endl;
							throw std::runtime_error(str.str().c_str());
						}
						idgn.insert( GroupNode::getIdfromIdFormat( *it));
					}
		
				//	SId idgn;
				//	for (set<Id>::const_iterator it=entity_id.begin(); it!=entity_id.end(); ++it)
				//		idgn.insert( *it);

                    InteractionControlPoint ctrlPt(idgn);
                    ctrlPt.reSetControlPtId(_id);
                    ctrlPt.setControlPointRole(_ctrlPtRole.c_str());// name, m_typelandmark, idgn);
                    ctrlPt.duplicateCtrlPtFromFEModel(*femodel);
                    metadata.addInteractionControlPoint( ctrlPt);
		
				}
			}

			void AssociationJoint::parseXml( tinyxml2::XMLElement* element) {
				type = TYPE::JOINT;
				name = element->Attribute("name");
				entityA = element->FirstChildElement("entity_1")->GetText();
				entityB = element->FirstChildElement("entity_2")->GetText();
				element = element->FirstChildElement("jointDefinition");
				if (element->FirstChildElement("setKJoint")) {
					hasKJointid=true;
					idf_KJoint = keywordParseXml( element->FirstChildElement("setKJoint")->FirstChildElement("keyword"));
				}
				if (element->FirstChildElement("setFrame")) {
					hasFrameid=true;
					hasCenterid=false;
					idf_Frame = keywordParseXml( element->FirstChildElement("setFrame")->FirstChildElement("keyword"));
				}
				if (element->FirstChildElement("setCenter")) {
					hasFrameid=false;
					hasCenterid=true;
					idf_Center = keywordParseXml( element->FirstChildElement("setCenter")->FirstChildElement("keyword"));
				}
				if (element->FirstChildElement("setDof")) {
					hasDof=true;
					parseValue(dof, element->FirstChildElement("setDof"));
					if (dof.size()!=6) {
						stringstream str;
						str << "[FAILED] For joint: " << name << endl;
						str << " dof size is is not equal to 6 "<<endl;
						throw std::runtime_error(str.str().c_str());
					}
				}
			}

			void AssociationJoint::fillMetadata( Metadata& metadata, FEModel* femodel) {
				EntityJoint newJoint( name);
				if (!metadata.hasEntity( entityA)) {
					stringstream str;
					str << "[FAILED] For joint: " << name << endl;
					str << " Entity " << entityA <<" is not defined in model"<<endl;
					throw std::runtime_error(str.str().c_str());

				}
				if (!metadata.hasEntity( entityB)) {
					stringstream str;
					str << "[FAILED] For joint: " << name << endl;
					str << " Entity " << entityB <<" is not defined in model"<<endl;
					throw std::runtime_error(str.str().c_str());
				}
				newJoint.setEntity1( entityA);
				newJoint.setEntity2( entityB);
				if (hasKJointid) {
					if (!FEJoint::isRegisteredIdFormat( idf_KJoint[0])) {
						stringstream str;
						str << "[FAILED] For joint: " << name << endl;
						str << " FEJoint (" << idf_KJoint[0].m_k() <<"-"<<idf_KJoint[0].m_id().m_id()<<"-"<<idf_KJoint[0].m_id().m_idstr() <<") is not defined in model"<<endl;
						throw std::runtime_error(str.str().c_str());
					}
					//newJoint.setFEJointId( FEJoint::getIdfromIdFormat( idf_KJoint[0]));
					newJoint.setFrameId( femodel->get<FEJoint>( FEJoint::getIdfromIdFormat( idf_KJoint[0]))->getJointFrameId());
					newJoint.setDof( femodel->get<FEJoint>( FEJoint::getIdfromIdFormat( idf_KJoint[0]))->getDoF());
					newJoint.setCenterId( femodel->get<Frame>( newJoint.getFrameId())->getOriginId());
				}
				if (hasFrameid && !hasCenterid) {
					if (!Frame::isRegisteredIdFormat( idf_Frame[0])) {
						stringstream str;
						str << "[FAILED] For joint: " << name << endl;
						str << " Frame (" << idf_Frame[0].m_k() <<"-"<<idf_Frame[0].m_id().m_id()<<"-"<<idf_Frame[0].m_id().m_idstr() <<") is not defined in model"<<endl;
						throw std::runtime_error(str.str().c_str());
					}
					newJoint.setFrameId(  Frame::getIdfromIdFormat( idf_Frame[0]));
					newJoint.setCenterId( femodel->get<Frame>( newJoint.getFrameId())->getOriginId());
				}
				else if (!hasFrameid && hasCenterid) {
					if (!Node::isRegisteredIdFormat( idf_Center[0])) {
						stringstream str;
						str << "[FAILED] For joint: " << name << endl;
						str << " Node center (" << idf_Center[0].m_k() <<"-"<<idf_Center[0].m_id().m_id()<<"-"<<idf_Center[0].m_id().m_idstr() <<") is not defined in model"<<endl;
						throw std::runtime_error(str.str().c_str());
					}
					Id idfr = Frame::getIdfromIdFormat( IdFormat("FrameAdded",femodel->getJoints().getMaxId()+1));
					Frame* fr = new Frame( idfr);
					fr->setOrigin( Node::getIdfromIdFormat( idf_Center[0]));
					femodel->set<Frame>( fr);
					newJoint.setFrameId( idfr);
					newJoint.setCenterId( femodel->get<Frame>( newJoint.getFrameId())->getOriginId());
				}
				if (hasDof) {
					std::array<bool,6> arraydof;
					int n=0;
					for (std::vector<bool>::const_iterator it=dof.begin(); it!=dof.end(); ++it) {
						arraydof[n] = *it;
						n++;
					}
					newJoint.setDof( arraydof);
				}
				metadata.addJoint( newJoint);
			}

			void ParserInfo::addAssociation( Association* ass) {
				m_ass.push_back( ass);
			}

			ParserInfo::MESHCOMP ParserInfo::getMeshComp(const string& kw) const {
				for(MeshCompCont::const_iterator it=meshcomp.begin(); it!=meshcomp.end(); ++it) {
					if (it->second.find( kw) != it->second.end())
						return it->first;
				}
				return ParserInfo::MESHCOMP::UNDEFINED;
			}

			void association::parseXml( tinyxml2::XMLElement* element, ParserInfo* p) {
				element = element->FirstChildElement();
				while (element!=nullptr) {// asso for piper entity
					string cur=element->Value();
					if (cur == "entity") {// asso for piper entity
						AssociationEntity* newass=new AssociationEntity();
						newass->parseXml( element);
						p->addAssociation( newass);
					}
					if (cur == "landmarks" ){ //asso for landmark entity
						AssociationLandmarks* newass=new AssociationLandmarks();
						newass->parseXml( element);
						p->addAssociation( newass);
					}
                    if (cur == "controlPoint" ){ //asso for controlpoint entity
						AssociationLandmarks* newass=new AssociationLandmarks();
						newass->parseXml( element);
//						newass->setMeshComp(  p->getMeshComp( newass->kw));
						p->addAssociation( newass);
					}
					if (cur == "joint" ){ //asso for landmark entity
						AssociationJoint* newass=new AssociationJoint();
						newass->parseXml( element);
						p->addAssociation( newass);
					}
					element = element->NextSiblingElement();
				}
			}








			void Parser::fillMetadata( FEModel* femodel, Metadata& metadata) {
				for (vector< Association*>::const_iterator it=p.m_ass.begin(); it!=p.m_ass.end(); ++it) {
						(*it)->fillMetadata( metadata, femodel);
				}
			}


			void Parser::cleanParameter( FEModel* femodel) {
				//
				std::map<std::string, VId> parameterRequired;
				for(ParserInfo::parameterContextCont::const_iterator it=p.parametercontext.begin(); it!=p.parametercontext.end(); ++it) {
					string paramname = it->first;
					vector<IdFormat> vidf=it->second;
					VId vid;
					for (vector<IdFormat>::const_iterator itt=vidf.begin(); itt!=vidf.end(); ++itt) {
						if (FEModelParameter::isRegisteredIdFormat( *itt))
							vid.push_back( FEModelParameter::getIdfromIdFormat( *itt));
					}
					parameterRequired[paramname] = vid;
				}
				//
				VId paramid=femodel->getParameters().listId();
				VId idtodelete;
				for (VId::const_iterator it=paramid.begin(); it!=paramid.end(); ++it) {
					FEModelParameter* paramcur= femodel->get<FEModelParameter>( *it);
					Id curid=*it;
					set<string> paramnames = paramcur->getListParameterNames();
					for (set<string>::const_iterator itt=paramnames.begin(); itt!=paramnames.end(); ++itt) {
						string curname=*itt;
						// check if this param is required for this id
						if (parameterRequired.find( curname) != parameterRequired.end()) {
							if ( std::find(parameterRequired[curname].begin(), parameterRequired[curname].end(), curid) ==  parameterRequired[curname].end()) {
								// we delete this parameter for this id
								paramcur->deleteParam( curname);
							}
						}
					}
					if (paramcur->size() == 0)
						idtodelete.push_back( curid);
				}
				if (idtodelete.size() > 0) {
					for (VId::const_iterator it = idtodelete.begin(); it!=idtodelete.end(); ++it) {
						femodel->getParameters().delEntity( *it);
						FEModelParameter::unregisteredId( *it);
					}
				}
			}







		}
	}
}
