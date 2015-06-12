#include "ParserContext.h"

#include "ParserFormatRule.h"
#include "ParserModelDescription.h"
#include "Helper.h"


using namespace std;
namespace piper {
	namespace hbm {
		namespace parser {

			void methodContext::clear() {
				method_name.clear();
				method_input.clear();
				input_type.clear();
			}

			vector<vector<VarBase*>> methodContext::getInput( vectorVar& var) const{
				vector<vector<VarBase*>> vloc;
				for (size_t n=0; n<input_type.size(); n++) {
					vector<VarBase*> loc;
					if (input_type[n]!=MethodInputType::Parsed) {
						Var<string>* curvar = new Var<string>( VarBase::TypeVar::C);
						curvar->setValue( method_input[n]);
						var.setVar( method_input[n], curvar);
					}
					loc = var.getVar( method_input[n]);
					vloc.push_back( loc);
				}
				return vloc;
			}


			ParserContext::ParserContext(): stream(nullptr), outstream(nullptr), femodel(nullptr), countline(0) {}
			ParserContext::~ParserContext() {
				facTerm.clear();
			}


			ParserContext::Map_Comp_String ParserContext::create_mapCompstr() {
				ParserContext::Map_Comp_String m;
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

			ParserContext::Map_Comp_String ParserContext::m_mapCompstr=ParserContext::create_mapCompstr();

			void ParserContext::init() {
				resultcondition = false;

				FactoryTerm::Register("formatInformation", new formatInformation) ;
				FactoryTerm::Register("comment", new comment) ;
				FactoryTerm::Register("include", new include) ;
				FactoryTerm::Register("separator", new separator) ;
				FactoryTerm::Register("meshComponent", new meshComponent) ;
				FactoryTerm::Register("elementOrdering", new elementOrdering) ;
				FactoryTerm::Register("rule", new rule) ;

				// cond
				FactoryTerm::Register("doIf", new doIf) ;
				FactoryTerm::Register("doWhile", new doWhile) ;
				FactoryTerm::Register("condition", new Condition) ;
				FactoryTerm::Register("notfind", new notfind) ;
				FactoryTerm::Register("find", new find) ;
				FactoryTerm::Register("equal", new equal) ;
				FactoryTerm::Register("body", new body) ;
				FactoryTerm::Register("forEach", new forEach) ;

				//parse action
				FactoryTerm::Register("nextLine", new nextLine) ;
				FactoryTerm::Register("parseRule", new parseRule) ;
				FactoryTerm::Register("curLine", new curLine) ;
				FactoryTerm::Register("parse", new parse) ;
				FactoryTerm::Register("variableAssign", new variableAssign) ;
				FactoryTerm::Register("variable", new variable) ;

				//utility
				FactoryTerm::Register("generateId", new generateId) ;
				FactoryTerm::Register("append", new append) ;
				FactoryTerm::Register("assign", new assign) ;
				FactoryTerm::Register("clearVar", new clearVar) ;


				//object 
				FactoryTerm::Register("objectModelFile", new objectModelFile) ;
				FactoryTerm::Register("objectNode", new objectNode) ;
				FactoryTerm::Register("objectElement3D", new objectElement3D) ;
				FactoryTerm::Register("objectElement2D", new objectElement2D) ;
				FactoryTerm::Register("objectElement1D", new objectElement1D) ;
				FactoryTerm::Register("objectGroup", new objectGroup) ;
				FactoryTerm::Register("objectFrame", new objectFrame) ;
				FactoryTerm::Register("objectJoint", new objectJoint) ;
				FactoryTerm::Register("objectParameter", new objectParameter) ;


				// object method
				FactoryTerm::Register("setFile", new setFile) ;
				FactoryTerm::Register("setId", new setId) ;				
				FactoryTerm::Register("setType", new setType) ;
				FactoryTerm::Register("setName", new setName) ;
				FactoryTerm::Register("setCoord", new setCoord) ;
				FactoryTerm::Register("setElemDef", new setElemDef) ;
				FactoryTerm::Register("addInGroup", new addInGroup) ;
				FactoryTerm::Register("sourceId", new sourceId) ;
				FactoryTerm::Register("setOrigin", new setOrigin) ;
				FactoryTerm::Register("setFirstAxis", new setFirstAxis) ;
				FactoryTerm::Register("setPlane", new setPlane) ;
				FactoryTerm::Register("setFirstDirection", new setFirstDirection) ;
				FactoryTerm::Register("setSecondDirection", new setSecondDirection) ;
				FactoryTerm::Register("setCenter", new setCenter) ;
				FactoryTerm::Register("setAxis", new setAxis) ;
				FactoryTerm::Register("setFrame", new setFrame) ;
				FactoryTerm::Register("setDof", new setDof) ;
				FactoryTerm::Register("setValue", new setValue) ;

				// parameter
				FactoryTerm::Register("parameter", new parameter) ;
			}

			void ParserContext::nextlineSkip( ) {
				if (isParsing())
					getline_skipcomments(*stream, curline, m_format.commcar, countline);
				else if (isUpdating()) {

					while (getline (*stream,curline)) {
						if (isComment(curline, m_format.commcar)){
							curline.erase(curline.find_last_not_of(" \r\t")+1);
							updatecontext.updatelinekw.push_back( curline);
							updatecontext.isupdateline.push_back( false);
						}
						else  {
							return;
						}

					}
				}

			}

			//void ParserContext::nextlineSkip() {
			//	getline_skipcomments(*stream, curline, m_format.commcar, countline);
			//}


			void ParserContext::checkKwList() {
				// check if al required rules a re described
				keywordlist.clear();
				keywordlist.insert( m_format.inckw);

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

			void ParserContext::defineKwList() {
				// get keyword to parser regarding option
				keywordlist.clear();
				keywordlist.insert( m_format.inckw);
				if (m_option==OPTION::MESH_ONLY) {
					keywordlist.insert(meshcomp[MESHCOMP::componentNode].begin(), meshcomp[MESHCOMP::componentNode].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentElement1D].begin(), meshcomp[MESHCOMP::componentElement1D].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentElement2D].begin(), meshcomp[MESHCOMP::componentElement2D].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentElement3D].begin(), meshcomp[MESHCOMP::componentElement3D].end()); 
				}
				if (m_option==OPTION::UPDATE_FILES) {
					keywordlist.insert(meshcomp[MESHCOMP::componentNode].begin(), meshcomp[MESHCOMP::componentNode].end()); 
					keywordlist.insert(meshcomp[MESHCOMP::componentModelParameter].begin(), meshcomp[MESHCOMP::componentModelParameter].end()); 
				}
				else if (m_option==OPTION::DECLA_ONLY) { // TODO: here emulate file with metadata in Vendorformat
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

			void ParserContext::contextReset() {
				updateline.clear();
				strtoparse.clear();
				localvar.clear();
				vsourceId.clear();
				updatecontext.reset();
			}

			bool ParserContext::getnextkeyword() {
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


			bool ParserContext::isRequestedkeyword( string& testline) {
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


			bool ParserContext::copykeyword( ) {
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

			MESHCOMP ParserContext::getMeshCompfromString( const string& str) {
				return m_mapCompstr[ str];
			}
		}
	}
}
