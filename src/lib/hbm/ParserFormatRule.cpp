#include "ParserFormatRule.h"

#include "xmlTools.h"
#include "Element.h"
#include "Helper.h"

#include <iostream>
#include <string>
#include <algorithm>

#define BOOST_FILESYSTEM_NO_DEPRECATED
#include <boost/filesystem.hpp>

using namespace std;
namespace piper {
	namespace hbm {
		namespace parser {




			ParserFormatRule::ParserFormatRule( const string& file, ParserContext& context) {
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
				Term::parseXml( element, &context);
				//
				//Term::eval( &context);
			}





			bool formatInformation::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				m_format=element->Attribute("format");
				Term::parseXml( element, p);
				eval( p);
				return false;
			}

			void formatInformation::eval( ParserContext* p) {
				p->m_format.format = m_format;
				Term::eval( p);
			}

			bool comment::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				parseNames(m_comment, element);
				return true;
			}

			void comment::eval( ParserContext* p) {
				p->m_format.commcar = m_comment;
			}

			bool include::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				parseNames(m_include, element);
				return true;
			}

			void include::eval( ParserContext* p) {
				p->m_format.inckw = m_include;
			}

			bool separator::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				m_sep=element->GetText();
				if (m_sep=="ws") {
					m_sep =' ';
				}
				return true;
			}

			void separator::eval( ParserContext* p) {
				p->m_format.separator = m_sep;
			}

			bool meshComponent::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				element=element->FirstChildElement();
				ParserContext::keywordcont  setkw;
				while(element!=nullptr) {
					string cur=element->Name();
					if (cur!="elementOrdering") {
						parseNames(setkw, element);
						p->setKeywords( element->Name(), setkw);
						setkw.clear();
					}
					else {
						Term* newterm = p->facTerm.Create( element->Name());
						newterm->parseXml( element, p);
					}
					element = element->NextSiblingElement();
				}
				return false;
			}

			bool elementOrdering::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				element=element->FirstChildElement();
				while(element!=nullptr) {
					vector<Id> order;
					parseIds( order, element);
					string cur =element->Value();
					if (cur=="penta")
						Element3D::setOrderForType( ElementType::ELT_PENTA, order);
					else if (cur=="hexa")
						Element3D::setOrderForType( ElementType::ELT_HEXA, order);
					element = element->NextSiblingElement();
				}
				return false;
			}

			bool rule::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				if (element!=nullptr) {
					ParserContext::Kw Kw=element->Attribute("keyword");
					Term::parseXml( element, p); 
					p->keywordrules[Kw]=this;
				}
				return false;
			}

			void rule::eval( ParserContext* p) {
				p->contextReset();
				p->vsourceId.insert( p->getCurKw());
				Term::eval( p);
			}

			bool Condition::getConditionValue( ParserContext* p) {
				eval( p);
				return p->resultcondition;
			}

			TermWithCondition::TermWithCondition(): condition(nullptr), body(nullptr)  {}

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

			bool TermWithCondition::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				if (element!=nullptr) {
					element=element->FirstChildElement("condition");
					if(element==nullptr) {
						cerr << "[FAILED] Definition of parsing rules: " << endl;
						cerr<< "missing condition in a conditional action" << endl;
						return false;
					}
					condition = new Condition();
					condition->parseXml( element, p);
					element=element->NextSiblingElement("body");
					if(element==nullptr) {
						cerr << "[FAILED] Definition of parsing rules: " << endl;
						cerr<< "missing body in a conditional action" << endl;
						return false;
					}
					body = p->facTerm.Create( element->Name());
					body->parseXml( element, p);
				}
				else return false;
			}


			notfind::notfind(): pos("start") {
				Condition();
			}

			bool notfind::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				m_val = element->Attribute("value");
				if (element->Attribute("pos"))
					pos= element->Attribute("pos");
				Term::parseXml( element, p);
				return true;
			}

			void notfind::eval( ParserContext* p) {
				Term::eval( p);
				if (pos=="start") {
					std::string strtoeval( p->strtoparse);
					strtoeval.erase(remove_if(strtoeval.begin(), strtoeval.end(), ::isspace), strtoeval.end());
					if (strtoeval.substr( 0,m_val.size()) != m_val)
						p->resultcondition = true;
					else
						p->resultcondition = false;
				}
				else if (pos=="any") {
					if (p->strtoparse.find( m_val) == string::npos)
						p->resultcondition = true;
					else
						p->resultcondition = false;
				}
			}

			bool find::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				m_val = element->Attribute("value");
				if (element->Attribute("pos"))
					pos= element->Attribute("pos");
				Term::parseXml( element, p);
				return true;
			}

			find::find(): pos("start") {
				Condition();
			}

			void find::eval( ParserContext* p) {
				Term::eval( p);
				if (pos=="start") {
					std::string strtoeval( p->strtoparse);
					strtoeval.erase(std::remove_if(strtoeval.begin(), strtoeval.end(), ::isspace), strtoeval.end());
					if (strtoeval.substr( 0,m_val.size()) != m_val)
						p->resultcondition = false;
					else
						p->resultcondition = true;
				}
				else if (pos=="any") {
					if (p->strtoparse.find( m_val) == string::npos)
						p->resultcondition = false;
					else
						p->resultcondition = true;
				}
			}

			bool equal::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				m_val = element->Attribute("value");
				Term::parseXml( element, p);
				return true;
			}

			void equal::eval( ParserContext* p) {
				Term::eval( p);
				if (p->strtoparse == m_val)
					p->resultcondition = true;
				else
					p->resultcondition = false;
			}


			void doWhile::eval( ParserContext* p) {
				while(condition->getConditionValue( p)) 
					body->eval( p);
			}

			void doIf::eval( ParserContext* p) {
				if(condition->getConditionValue( p)) 
					body->eval( p);
			}

			bool forEach::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				if (element!=nullptr) {
					m_varfor = element->FirstChildElement("variable")->Attribute("name");
					m_variter = element->FirstChildElement("variableAssign")->Attribute("name");
					element=element->FirstChildElement("body");
					if(element==nullptr) {
						cerr << "[FAILED] Definition of parsing rules: " << endl;
						cerr<< "missing body in a conditional action" << endl;
						return false;
					}
					body = p->facTerm.Create( element->Name());
					body->parseXml( element, p);
				}
				return true;
			}


			forEach::~forEach() {
				if (body!=nullptr) {
					body->clear();
					delete body;
				}
			}


			void forEach::eval( ParserContext* p) {
				vector<string> loc=p->localvar.getVar(m_varfor).back()->get<string>();
				for (size_t n=0; n<loc.size(); n++) {
					Var<string>* curvar = new Var<string>( Type::C);
					curvar->setValue( loc[n]);
					p->localvar.setVar( m_variter, curvar);
					body->eval( p);
					p->localvar.delVar( m_variter);
				}
			}				


			bool nextLine::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				return true;
			}

			void nextLine::eval( ParserContext* p) {
				if (p->isUpdating()) {
					if ((p->updatecontext.updatelinekw.size()==0) ||
						(p->updatecontext.updatelinekw.rbegin()->compare(p->curline)) ||
						(*(p->updatecontext.isupdateline.rbegin()) == false)) {
						p->updatecontext.updatelinekw.push_back( p->curline);
						p->updatecontext.isupdateline.push_back( false);
					}
				}
				p->nextlineSkip();
			}



			bool curLine::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				return true;
			}

			void curLine::eval( ParserContext* p) {
				p->strtoparse.clear();
				p->strtoparse =  p->curline;
			}

            void parseRule::eval(ParserContext* p) {
                Term::eval(p);
                if (p->isUpdating()) {
                    if ((p->updatecontext.updatelinekw.size()>0) && (*(p->updatecontext.updatelinekw.rbegin()) != p->strtoparse)) {
                        p->updatecontext.updatelinekw.push_back(p->strtoparse);
                        p->updatecontext.isupdateline.push_back(true);
                        p->updatecontext.count++;
                    }
                    else if (p->updatecontext.updatelinekw.size() == 0) {
                        p->updatecontext.updatelinekw.push_back(p->strtoparse);
                        p->updatecontext.isupdateline.push_back(true);
                        p->updatecontext.count++;
                    }
                    for (auto it = m_paramparse.begin(); it != m_paramparse.end(); ++it)
                        p->updatecontext.map_count_var[p->updatecontext.count].insert(it->first);
                }

                try {
                    // catch values in lines
                    varCont var;
                    for (auto it = m_paramparse.begin(); it != m_paramparse.end(); ++it) {
                        switch (it->second.m_type) {
                        case Type::UIpos: {
                            var[it->first] = new Var<unsigned int>(it->second.m_type);
                            break;
                        }
                        case Type::UI: {
                            var[it->first] = new Var<unsigned int>(it->second.m_type);
                            break;
                        }
                        case Type::F: {
                            var[it->first] = new Var<double>(it->second.m_type);
                            break;
                        }
                        case Type::C: {
                            var[it->first] = new Var<string>(it->second.m_type);
                            break;
                        }
                        }
                    }
                    catchValues(p->strtoparse, var, m_paramparse, m_catchparam);
                    // manage default value
                    for (auto it = var.begin(); it != var.end(); ++it) {
                        size_t sizevar = it->second->size();
                        if (sizevar == 0 && m_paramparse[it->first].hasDefault) {
                            if (it->second->getType() == Type::C) {
                                std::string defaultval = m_paramparse[it->first].m_default;
                                for (int n = 0; n < m_paramparse[it->first].m_repeat; n++) {
                                    std::stringstream os(defaultval);
                                    operator>>(os, (Var<std::string>*)(it->second));
                                }
                            }
                            else if (it->second->getType() == Type::F) {
                                std::string defaultval = m_paramparse[it->first].m_default;
                                std::stringstream os(defaultval);
                                for (int n = 0; n < m_paramparse[it->first].m_repeat; n++) {
                                    std::stringstream os(defaultval);
                                    operator>>(os, (Var<double>*)(it->second));
                                }
                            }
                            else {
                                std::string defaultval = m_paramparse[it->first].m_default;
                                for (int n = 0; n < m_paramparse[it->first].m_repeat; n++) {
                                    std::stringstream os(defaultval);
                                    operator>>(os, (Var<unsigned int>*)(it->second));
                                }
                            }
                        }
                        else if (sizevar == 0 && !m_paramparse[it->first].hasDefault) {
                            std::stringstream str;
                            str << "Variable: " << it->first << ": exptected size (" << m_paramparse[it->first].m_repeat << ") is not respected - current size(" << sizevar << ")" << std::endl;
                            throw std::runtime_error(str.str().c_str());
                            return;
                        }
                    }
                    //set var in local var
                    for (auto it = var.begin(); it != var.end(); ++it) {
                        if (p->isUpdating())
                            it->second->setParam(m_paramparse[it->first]);
                        p->localvar.setVar(it->first, it->second);
                    }
                }
                catch (std::exception e) {
                    std::stringstream str;
                    str << e.what() << endl;
                    boost::filesystem::path curfilePath(p->getCurrentfile());
                    str << "file :" << curfilePath.filename() << " at line number " << p->getCountLine() << endl;
                    throw std::runtime_error(str.str().c_str());
                    return;
                }
            }



            bool parseRule::parseXml(tinyxml2::XMLElement* element, ParserContext* p) {
                Term::parseXml(element, p);
                element = element->FirstChildElement("parse");
                while (element != nullptr) {
                    std::string varnam = element->FirstChildElement("variableAssign")->Attribute("name");
                    Type type = getTypefromStr(element->Attribute("format"));

                    //switch (type) {
                    //case Type::UIpos: {
                    //    m_var[varnam] = new Var<unsigned int>(type);
                    //    break;
                    //}
                    //case Type::UI: {
                    //    m_var[varnam] = new Var<unsigned int>(type);
                    //    break;
                    //}
                    //case Type::F: {
                    //    m_var[varnam] = new Var<double>(type);
                    //    break;
                    //}
                    //case Type::C: {
                    //    m_var[varnam] = new Var<string>(type);
                    //    break;
                    //}
                    //}

                    int length = element->IntAttribute("length");
                    int offset = element->IntAttribute("offset");
                    unsigned int repeat = element->IntAttribute("repeat");
                    std::string sep("none");
                    if (element->Attribute("separator")) {
                        sep = element->Attribute("separator");
                        if (sep == "ws")
                            sep = ' ';
                    }
                    if ((sep == "none") && (p->m_format.separator != "none"))
                        sep = p->m_format.separator;

                    unsigned int offrepeat;
                    if (element->Attribute("offsetrepeat"))
                        offrepeat = element->IntAttribute("offsetrepeat");
                    else {
                        if (length != 0)
                            offrepeat = 0;
                        else
                            offrepeat = 1;
                    }
                    std::string default("");
                    bool hasDefault = false;
                    if (element->Attribute("default")) {
                        default = element->Attribute("default");
                        hasDefault = true;
                    }
                    m_paramparse[varnam] = ParseParam(type, offset,
                        length, sep, repeat, offrepeat, default, hasDefault);
                    //
                    element = element->NextSiblingElement("parse");
                }
                // now compute catchparameter for this line parse rules
                generateCatchParam();
                return true;
            }

            void parseRule::generateCatchParam() {
                for (auto it = m_paramparse.begin(); it != m_paramparse.end(); ++it) {
                    unsigned int n = 0;
                    std::stringstream os;
                    while (n < it->second.m_repeat) {
                        int start;
                        if (it->second.m_length != 0)
                            start = it->second.m_offset + n * (it->second.m_length + it->second.m_offrepeat);
                        else
                            start = it->second.m_offset + n * it->second.m_offrepeat;
                        catchParam cur = catchParam(it->first, start, it->second.m_length);
                        catchParamCont::const_iterator itt = std::lower_bound(m_catchparam.begin(), m_catchparam.end(),
                            start, OrdercatchParamCont());
                        if (itt != m_catchparam.end() && itt->start == start)
                        {
                            std::stringstream str;
                            str << "Variables: Conflict between parse parameter for " << itt->varname << " and " << it->first << std::endl;
                            throw std::runtime_error(str.str().c_str());
                            return;
                        }
                        else m_catchparam.insert(itt, cur);
                        n++;
                    }
                }
            }

            Type parseRule::getTypefromStr(const string& typestr) {
                if (typestr == "UIpos")
                    return Type::UIpos;
                if (typestr == "UI")
                    return Type::UI;
                if (typestr == "F")
                    return Type::F;
                if (typestr == "C")
                    return Type::C;
                return Type::UNDEF;
            }

   //         bool parse::parseXml(tinyxml2::XMLElement* element, ParserContext* p) {
			//	m_type = getTypefromStr(element->Attribute("format"));
			//	param.m_length = element->IntAttribute("length");
			//	param.m_offset = element->IntAttribute("offset");
			//	param.m_repeat = element->IntAttribute("repeat");
			//	if (element->Attribute("separator")) {
			//		param.m_sep = element->Attribute("separator");
			//		if (param.m_sep=="ws") {
			//			param.m_sep =' ';
			//		}
			//	}
			//	else
			//		param.m_sep="none";				
			//	if (element->Attribute("offsetrepeat"))
			//		param.m_offrepeat = element->IntAttribute("offsetrepeat");
			//	else {
			//		if (param.m_length!=0)
			//			param.m_offrepeat = 0;
			//		else
			//			param.m_offrepeat=1;
			//	}
   //             param.m_default.clear();
   //             if (element->Attribute("default")) {
   //                 param.m_default = element->Attribute("default");
   //                 param.hasDefault = true;
   //             }
			//	m_var = element->FirstChildElement("variableAssign")-> Attribute("name");
			//	//
			//	if ((param.m_sep =="none") && (p->m_format.separator != "none"))
			//		param.m_sep = p->m_format.separator;
   //             param.compute_token_off();
			//	return true;
			//}


			//void parse::eval(  ParserContext* p) {
			//	// parse action
			//	if (param.m_sep==" ") {
			//		// replace tabulation by white space in cur string to parse
			//		replace( p->strtoparse.begin(), p->strtoparse.end(), '\t', ' ');
			//	}
			//	//stringstream ss(p->strtoparse);

			//	if (p->isUpdating()) {
			//		if ((p->updatecontext.updatelinekw.size()>0) && (*(p->updatecontext.updatelinekw.rbegin()) !=  p->strtoparse)) {
			//			p->updatecontext.updatelinekw.push_back( p->strtoparse);
			//			p->updatecontext.isupdateline.push_back( true);
			//			p->updatecontext.count++;
			//		}
			//		else if (p->updatecontext.updatelinekw.size()==0) {
			//			p->updatecontext.updatelinekw.push_back( p->strtoparse);
			//			p->updatecontext.isupdateline.push_back( true);
			//			p->updatecontext.count++;
			//		}
			//		p->updatecontext.map_count_var[p->updatecontext.count].insert( m_var);
			//	}

   //             try {
   //                 switch (m_type) {
   //                 case Type::UIpos: {
   //                     Var<unsigned int>* curvar = new Var<unsigned int>(m_type);
   //                     catchValue(p->strtoparse, curvar, param, m_var);
   //                     //keep only value > 0
   //                     std::vector<unsigned int>& tmp = curvar->get();
   //                     tmp.erase(std::remove_if(tmp.begin(), tmp.end(),
   //                         [](int i) { return i == 0; }), tmp.end());
   //                     if (p->isUpdating())
   //                         curvar->setParam(param);
   //                     p->localvar.setVar(m_var, curvar);
   //                     break;
   //                 }
   //                 case Type::UI: {
   //                     Var<unsigned int>* curvar = new Var<unsigned int>(m_type);
   //                     catchValue(p->strtoparse, curvar, param, m_var);
   //                     if (p->isUpdating())
   //                         curvar->setParam(param);
   //                     p->localvar.setVar(m_var, curvar);
   //                     break;
   //                 }
   //                 case Type::F: {
   //                     Var<double>* curvar = new Var<double>(m_type);
   //                     catchValue(p->strtoparse, curvar, param, m_var);
   //                     if (p->isUpdating())
   //                         curvar->setParam(param);
   //                     p->localvar.setVar(m_var, curvar);
   //                     break;
   //                 }
   //                 case Type::C: {
   //                     Var<string>* curvar = new Var<string>(m_type);
   //                     catchValue(p->strtoparse, curvar, param, m_var);
   //                     if (p->isUpdating())
   //                         curvar->setParam(param);
   //                     p->localvar.setVar(m_var, curvar);
   //                     break;
   //                 }
   //                 }
   //             }
   //             catch (std::exception e) {
   //                 std::stringstream str;
   //                 str << e.what() << endl;
   //                 boost::filesystem::path curfilePath(p->getCurrentfile());
   //                 str << "file :" << curfilePath.filename() << " at line number " << p->getCountLine() << endl;
   //                 throw std::runtime_error(str.str().c_str());
   //                 return;
   //             }
   //         }

			//Type parse::getTypefromStr( const string& typestr) {
			//	if (typestr=="UIpos")
			//		return Type::UIpos;
			//	if (typestr=="UI")
			//		return Type::UI;
			//	if (typestr=="F")
			//		return Type::F;
			//	if (typestr=="C")
			//		return Type::C;
			//	return Type::UNDEF;
			//}

			bool variableAssign::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				return true;
			}

			void variableAssign::eval( ParserContext* p) {}


			bool variable::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				m_var = element->Attribute("name");
				return true;
			}

			void variable::eval( ParserContext* p) {
				vector<VarBase*> loc=p->localvar.getVar( m_var);
				p->strtoparse = loc[loc.size()-1]->get<string>(0); ;
			}


			bool generateId::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				m_start=element->FirstChildElement("start")->FirstChildElement("variable")->Attribute("name");
				m_end=element->FirstChildElement("end")->FirstChildElement("variable")->Attribute("name");
				m_var=element->FirstChildElement("variableAssign")->Attribute("name");
				return true;
			}

			void generateId::eval( ParserContext* p) {
				vector<VarBase*> start = p->localvar.getVar(m_start);
				vector<VarBase*> end = p->localvar.getVar(m_end);
				Id idstart= start[start.size()-1]->get<Id>(0);
				Id idend= end[end.size()-1]->get<Id>(0);
				Var<Id>* curvar = new Var<Id>( Type::UIpos);
				for(Id n=idstart; n<=idend; n++) {
					curvar->setValue( n);
				}
				p->localvar.setVar( m_var, curvar);
			}

			bool append::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				m_value=element->Attribute("value");
				m_var=element->FirstChildElement("variable")->Attribute("name");
				if (element->FirstChildElement("variableAssign"))
					m_varassign=element->FirstChildElement("variableAssign")->Attribute("name");
				else
					m_varassign=m_var;
				return true;
			}

			void append::eval( ParserContext* p) {
				string tmp=p->localvar.getVar(m_var).back()->get<string>(0) + m_value;
				Var<string>* curvar = new Var<string>( Type::C);
				curvar->setValue( tmp);
				p->localvar.setVar( m_varassign, curvar);
			}

			bool clearVar::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				element=element->FirstChildElement("variable");
				while(element!=nullptr) {
					string curvar = element->Attribute("name");
					m_var.push_back( curvar);
					element=element->NextSiblingElement("variable");
				}
				return true;
			}

			void clearVar::eval( ParserContext* p) {
				for(vector<string>::const_iterator it=m_var.begin(); it!=m_var.end(); ++it) {
					p->localvar.delVar( *it);
				}
			}


			bool assign::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				if (element->FirstChildElement("variable"))
					m_var=element->FirstChildElement("variable")->Attribute("name");
				else
					m_var="none";
				if (element->FirstChildElement("value"))
					m_value=element->FirstChildElement("value")->GetText();
				else
					m_value="none";
				m_varassign=element->FirstChildElement("variableAssign")->Attribute("name");
				return true;
			}

			void assign::eval( ParserContext* p) {
				if (m_var!="none")
					p->localvar.setVar( m_varassign, p->localvar.getVar(m_var).back()->clone());
				else if (m_value!="none") {
					Var<string>* curvar = new Var<string>(Type::C);
					curvar->setValue( m_value);
					p->localvar.setVar( m_varassign, curvar);
				}
			}


			void object::eval( ParserContext* p) {
				p->curobjtype = m_type;
				Term::eval( p);
			}

			bool object::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				p->curobjtype = m_type;
				Term::parseXml( element, p); 
				return true;
			}

			bool objectGroup::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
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
                else 
                    m_type = "ObjectGroup";
                object::parseXml(element, p);
				return true;
			}


			bool Method::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				m_methodname = element->Name();
				if (element->FirstChildElement("variable")) {
					m_input.push_back( element->FirstChildElement("variable")->Attribute("name"));
					m_inputType.push_back( methodContext::MethodInputType::Parsed);
				}
				else {
					m_input.push_back( element->GetText());
					m_inputType.push_back( methodContext::MethodInputType::User);
				}
				return true;
			}



			void Method::eval( ParserContext* p) {
				p->methodcontext.clear();
				if (p->isParsing()) {
					p->methodcontext.method_name = m_methodname;
					p->methodcontext.method_input = m_input;
					p->methodcontext.input_type = m_inputType;
					applyObjectMethod( p);
				}
				else if ((p->isUpdating()) && ((p->curobjtype=="Node")||(p->curobjtype=="Parameter"))) {
					p->methodcontext.clear();
					p->methodcontext.method_name = m_methodname;
					p->methodcontext.method_input =  m_input;
					p->methodcontext.input_type = m_inputType;
					applyUpdateObjectMethod( p);
					p->methodcontext.clear();
				}
				p->vsourceId.clear();
			}


            
            void setFile::eval(ParserContext* p) {
				vector<VarBase*> loc = p->localvar.getVar( m_input[0]);
				for (vector<VarBase*>::const_iterator itv=loc.begin(); itv!=loc.end(); ++itv)
					p->getIncfiles().push_back( (*itv)->get<string>(0));
				if (p->isUpdating()) {
					copyline( *(p->outstream), p->updatecontext.updatelinekw);
					p->updatecontext.reset();
				}
			}

            void setId::eval(ParserContext* p) {
                Term::eval(p);
                Method::eval(p);
            }
            
            bool setId::parseXml(tinyxml2::XMLElement* element, ParserContext* p) {
				m_methodname = element->Name();
				m_input.push_back( element->FirstChildElement("variable")->Attribute("name"));
				m_inputType.push_back( methodContext::MethodInputType::Parsed);
                if (element->FirstChildElement("sourceId")) {
                    Term* newterm = p->facTerm.Create("sourceId");
                    newterm->parseXml(element->FirstChildElement("sourceId"), p);
                    addTerm(newterm);
                }
				return true;
			}

				
			bool addInGroup::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				m_methodname = element->Name();
				m_input.push_back( element->FirstChildElement("variable")->Attribute("name"));
				m_inputType.push_back( methodContext::MethodInputType::Parsed);
				if (element->FirstChildElement("sourceId")) {
					Term* newterm = p->facTerm.Create("sourceId");
					newterm->parseXml( element->FirstChildElement("sourceId"), p);
					addTerm( newterm);
				}
				return true;
			}

			void addInGroup::eval( ParserContext* p) {
				Term::eval( p);
				Method::eval(p);
			}

			bool sourceId::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				parseNames( m_source, element);
				return true;
			}

			void sourceId::eval( ParserContext* p) {
				p->vsourceId = m_source;
			}

			bool setOrigin::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				m_methodname = element->Name();
				m_input.push_back( element->FirstChildElement("variable")->Attribute("name"));
				m_inputType.push_back( methodContext::MethodInputType::Parsed);
				m_input.push_back( element->Attribute("type"));
				m_inputType.push_back( methodContext::MethodInputType::User);
				return true;
			}

			bool setFirstAxis::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				m_methodname = element->Name();
				m_input.push_back( element->FirstChildElement("variable")->Attribute("name"));
				m_inputType.push_back( methodContext::MethodInputType::Parsed);
				m_input.push_back( element->Attribute("type"));
				m_inputType.push_back( methodContext::MethodInputType::User);
				return true;
			}

			bool setPlane::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				m_methodname = element->Name();
				m_input.push_back( element->FirstChildElement("variable")->Attribute("name"));
				m_inputType.push_back( methodContext::MethodInputType::Parsed);
				m_input.push_back( element->Attribute("type"));
				m_inputType.push_back( methodContext::MethodInputType::User);
				return true;
			}

			bool setDof::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				m_methodname = element->Name();
				m_input.push_back( element->GetText());
				m_inputType.push_back( methodContext::MethodInputType::User);
				return true;
			}
			
			bool setValue::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				m_methodname = element->Name();
				if (element->FirstChildElement("value")->FirstChildElement("variable")) {
					m_input.push_back( element->FirstChildElement("value")->FirstChildElement("variable")->Attribute("name"));
					m_inputType.push_back( methodContext::MethodInputType::Parsed);
				}
				else {
					m_input.push_back( element->FirstChildElement("value")->GetText());
					m_inputType.push_back( methodContext::MethodInputType::User);
				}			
				m_input.push_back( element->FirstChildElement("type")->GetText());
				m_inputType.push_back( methodContext::MethodInputType::User);
				//
				return true;
			}



		}
	}
}