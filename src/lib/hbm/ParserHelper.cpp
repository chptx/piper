#include "ParserHelper.h"

#include "ParserContext.h"
#include "FEModel.h"
#include "Metadata.h"


using namespace std;
namespace piper {
	namespace hbm {
		namespace parser {

            //void substrString(char* ret, const char *str, const size_t& lengthstr, const std::size_t& start, const std::size_t& length) {
            //    (start + length) - lengthstr
            //    if ((start + length) < lengthstr)
            //        strncpy(ret, str + start, length);
            //}

            int stringToUnsignedInt(const char *str) {
                int c = 0, sign = 0, x = 0;
                const char *p = str;

                for (c = *(p++); (c < 48 || c > 57); c = *(p++));
                //{
                    //int a = 1;
                //    if (c == 45) {
                //        sign = 1;
                //        c = *(p++);
                //        break;
                    //}
                //}; // eat whitespaces and check sign
                for (; c > 47 && c < 58; c = *(p++)) x = (x << 1) + (x << 3) + c - 48;

                //return sign ? -x : x;
                return x;
            }

            //specialisation for unsigned int for fast string to int conversion
            template<>
            void catchValue(std::string& ss, Var<unsigned int>* var, const ParseParam& pp, const std::string& varname) {
                if (pp.m_length > 0) { // fixed format
                    const std::vector<std::size_t>& vstart = pp.getStartPos();
                    for (auto& start : vstart) {
                        int tmp = (start + pp.m_length) - ss.length();
                        if (tmp < pp.m_length) {
                            /*if (tmp < 0)
                                tmp = 0;*/
                            int lengthchar = std::min(pp.m_length - tmp, pp.m_length);
                            //int lengthchar = pp.m_length - tmp;
                            char* ret = new char[lengthchar + 1];
                            strncpy(ret, &ss[start], lengthchar);
                            ret[lengthchar] = '\0';
                            var->setValue(stringToUnsignedInt(ret));
                            delete[] ret;
                        }

                        //if ((start) < ss.length()) { 
                        //    //substrString(&ss[0], ss.size(), start, pp.m_length)
                        //    ////var->setValue(stringToUnsignedInt(ss.substr(start, pp.m_length).c_str()));
                        //}
                    }
                }
                //catchParameterValueinLineFixeFormat(ss, var, pp);
                else {
                    std::vector<std::string> tokens;
                    if (pp.m_sep == " ")
                        boost::split(tokens, ss, boost::is_any_of(pp.m_sep), boost::token_compress_on);
                    else
                        boost::split(tokens, ss, boost::is_any_of(pp.m_sep));
                    //catch  just after the offset sperator
                    unsigned int n = 0;
                    unsigned int curoff = pp.m_offset;
                    while ((curoff < tokens.size()) && (n < pp.m_repeat)) {
                        var->setValue(stringToUnsignedInt(tokens[curoff].c_str()));
                        n++;
                        curoff = pp.m_offset + n*pp.m_offrepeat;
                    }
                }
                //catchParameterValueinLineSeparatorFormat(ss, var, pp);
                if (var->size() == 0) {
                    if (pp.hasDefault) {
                        for (int n = 0; n < pp.m_repeat; n++) {
                            std::stringstream os(pp.m_default);
                            os >> var;
                        }
                    }
                    else {
                        std::stringstream str;
                        str << "Variable: " << varname << ": exptected size (" << pp.m_repeat << ") is not respected - current size(" << var->size() << ")" << std::endl;
                        throw std::runtime_error(str.str().c_str());
                        return;
                    }
                }

            }

            //specialisation for string, no converision is required
            template<>
            void catchValue(std::string& ss, Var<std::string>* var, const ParseParam& pp, const std::string& varname) {
                if (pp.m_length > 0) { // fixed format
                    const std::vector<std::size_t>& vstart = pp.getStartPos();
                    for (auto& start : vstart) {
                        if ((start) < ss.length()) {
                            //int tmp = ss.length() - (start + pp.m_length);
                            //if (tmp > 0)
                            //    tmp = 0;
                            //char* ret = new char[pp.m_length - tmp + 1];
                            //strncpy(ret, &ss[start], pp.m_length - tmp);
                            //ret[pp.m_length - tmp] = '\0';
                            //std::stringstream ss;
                            //std::string target;
                            //ss << ret;
                            //ss >> target;
                            //var->setValue(target);
                            //delete[] ret;


                            //var->setValue(ss.substr(start, pp.m_length));

                            std::stringstream os(ss.substr(start, pp.m_length));
                            os >> var;
                        }
                    }
                }
                //catchParameterValueinLineFixeFormat(ss, var, pp);
                else {
                    std::vector<std::string> tokens;
                    if (pp.m_sep == " ")
                        boost::split(tokens, ss, boost::is_any_of(pp.m_sep), boost::token_compress_on);
                    else
                        boost::split(tokens, ss, boost::is_any_of(pp.m_sep));
                    //catch  just after the offset sperator
                    unsigned int n = 0;
                    unsigned int curoff = pp.m_offset;
                    while ((curoff < tokens.size()) && (n < pp.m_repeat)) {
                        var->setValue(tokens[curoff]);
                        n++;
                        curoff = pp.m_offset + n*pp.m_offrepeat;
                    }
                }
                //catchParameterValueinLineSeparatorFormat(ss, var, pp);
                if (var->size() == 0) {
                    if (pp.hasDefault) {
                        for (int n = 0; n < pp.m_repeat; n++) {
                            std::stringstream os(pp.m_default);
                            os >> var;
                        }
                    }
                    else {
                        std::stringstream str;
                        str << "Variable: " << varname << ": exptected size (" << pp.m_repeat << ") is not respected - current size(" << var->size() << ")" << std::endl;
                        throw std::runtime_error(str.str().c_str());
                        return;
                    }
                }

            }

			template< typename T>
			map<string,T*> Factory<T>::m_map = map<string,T*>();

			void Term::clear() {
				vector<Term*>::iterator it;
				for(it=children.begin(); it!=children.end(); ++it) {
					(*it)->clear( );
					delete (*it);
				}
			}


			bool Term::parseXml( tinyxml2::XMLElement* element, ParserContext* p) {
				if (element!=nullptr) {
					element=element->FirstChildElement();
					while(element!=nullptr) {
						Term* newterm = p->facTerm.Create( element->Name());
						if (newterm==nullptr) {
							cerr << "[FAILED] Definition of parsing rules: " << endl;
							cerr<< "Unkonw command: " << element->Name() << endl;
						}
						bool spyadd = newterm->parseXml( element, p);
						if (spyadd)
							addTerm( newterm);
						element = element->NextSiblingElement();
					}
				}
				return true;
			}

			void Term::addTerm( Term* t) {
				children.push_back( t);
			}

			void Term::eval( ParserContext* p) {
				vector<Term*>::iterator it;
				for(it=children.begin(); it!=children.end(); ++it) {
					(*it)->eval( p);
				}
			}
            
            void Term::evalSecond(ParserContext* p) {
                vector<Term*>::iterator it;
                for (it = children.begin(); it != children.end(); ++it) {
                    (*it)->evalSecond(p);
                }
            }


			void TermDescription::clear() {
				vector<TermDescription*>::iterator it;
				for(it=children.begin(); it!=children.end(); ++it) {
					(*it)->clear( );
					delete (*it);
				}
			}

			bool TermDescription::parseXml( tinyxml2::XMLElement* element) {
				if (element!=nullptr) {
					element=element->FirstChildElement();
					while(element!=nullptr) {
						//cout << element->Name() << endl;
						TermDescription* newterm = this->facTermDescription.Create( element->Name());
						if (newterm==nullptr) {
							cerr << "[FAILED] Definition of description: " << endl;
							cerr<< "Unkonw command: " << element->Name() << endl;
                            return false;
						}
						bool spyadd = newterm->parseXml( element);
						if (spyadd)
							addTerm( newterm);
						element = element->NextSiblingElement();
					}
				}
				return true;
			}

			void TermDescription::addTerm( TermDescription* t) {
				children.push_back( t);
			}

			void TermDescription::fillmetadata( FEModel* femodel, Metadata& metadata) {
				vector<TermDescription*>::iterator it;
				for(it=children.begin(); it!=children.end(); ++it) {
					(*it)->fillmetadata( femodel, metadata);
				}
			}


			vectorVar::~vectorVar() {
				clear();
			}

			vectorVar::vectorVar(const vectorVar &other) {
				map_var=other.map_var;
				for (varCont::const_iterator it = other.map_var.begin(); it != other.map_var.end(); ++it) {
					map_var[it->first] = deepCopyVptr(it->second);
				}
			}

			vectorVar& vectorVar::operator= (const vectorVar &other) {
				if (this != &other) {
					map_var=other.map_var;
					for (varCont::const_iterator it = other.map_var.begin(); it != other.map_var.end(); ++it) {
						map_var[it->first] = deepCopyVptr(it->second);
					}
				}
				return *this;
			}

			vector<VarBase*> vectorVar::getVar( const string& varname) const {
				vector<VarBase*> v;
				if (map_var.find( varname) != map_var.end()) 
					v= map_var.at(varname);
				else {
					stringstream str;
                    str << "using undefined variable: " << varname<< endl;
					throw std::runtime_error(str.str().c_str());
				}
				return v;
			}


			void vectorVar::setVar( const string& varname, VarBase* value) {
				map_var[varname].push_back( value);				
			}

			void vectorVar::delVar( const string& varname) {
				varCont::iterator it = map_var.find(varname);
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
				for (varCont::iterator it = map_var.begin(); it != map_var.end(); ++it)
					parser::clear(it->second); 
				map_var.clear();
			}

			vector<VarBase*> deepCopyVptr( const vector<VarBase*>& v) {
				vector<VarBase*> copy;
				for(vector<VarBase*>::const_iterator it=v.begin(); it!=v.end(); ++it)
					copy.push_back( (*it)->clone() );
				return copy;
			}


			void clear( vector<VarBase*> vbase) {
				for (vector<VarBase*>::iterator it=vbase.begin(); it!=vbase.end(); ++it)
					delete *it;
				vbase.clear();
			}

			void applyObjectMethod(  ParserContext* p) {
                if (p->curobjtype == "ObjectGroup") {
                    if (p->methodcontext.method_name == "setId") {
                        // the group exist already
                        VId id;
                        std::set<std::string> kwsource = p->vsourceId;
                        p->methodcontext.sourcekeywords = kwsource;
                        //if (apply_getId<GroupNode>(id, p->methodcontext, p->localvar, p->femodel, kwsource))
                        //    p->curobjidpiper = id;
                        //else if (apply_getId<GroupElements1D>(id, p->methodcontext, p->localvar, p->femodel, kwsource))
                        //    p->curobjidpiper = id;
                        //else if (apply_getId<GroupElements2D>(id, p->methodcontext, p->localvar, p->femodel, kwsource))
                        //    p->curobjidpiper = id;
                        //else if (apply_getId<GroupElements3D>(id, p->methodcontext, p->localvar, p->femodel, kwsource))
                        //    p->curobjidpiper = id;
                        //else if (apply_getId<GroupGroups>(id, p->methodcontext, p->localvar, p->femodel, kwsource))
                        //    p->curobjidpiper = id;
                    }
                    else if (p->methodcontext.method_name == "setName") {
                        //if (p->femodel->get<GroupNode>(p->curobjidpiper[0]) != nullptr)
                        //    applyMethod< apply_setName<GroupNode>>(p->curobjidpiper, p->methodcontext, p->localvar, p->femodel);
                        //else if (p->femodel->get<GroupElements1D>(p->curobjidpiper[0]) != nullptr)
                        //    applyMethod< apply_setName<GroupElements1D>>(p->curobjidpiper, p->methodcontext, p->localvar, p->femodel);
                        //else if (p->femodel->get<GroupElements2D>(p->curobjidpiper[0]) != nullptr)
                        //    applyMethod< apply_setName<GroupElements2D>>(p->curobjidpiper, p->methodcontext, p->localvar, p->femodel);
                        //else if (p->femodel->get<GroupElements3D>(p->curobjidpiper[0]) != nullptr)
                        //    applyMethod< apply_setName<GroupElements3D>>(p->curobjidpiper, p->methodcontext, p->localvar, p->femodel);
                        //else if (p->femodel->get<GroupGroups>(p->curobjidpiper[0]) != nullptr)
                        //    applyMethod< apply_setName<GroupGroups>>(p->curobjidpiper, p->methodcontext, p->localvar, p->femodel);
                    }
                    else if (p->methodcontext.method_name == "setPart") {
                        //if (p->femodel->get<GroupElements1D>(p->curobjidpiper[0]) != nullptr)
                        //    applyMethod< apply_setPartFlag<GroupElements1D>>(p->curobjidpiper, p->methodcontext, p->localvar, p->femodel);
                        //else if (p->femodel->get<GroupElements2D>(p->curobjidpiper[0]) != nullptr)
                        //    applyMethod< apply_setPartFlag<GroupElements2D>>(p->curobjidpiper, p->methodcontext, p->localvar, p->femodel);
                        //else if (p->femodel->get<GroupElements3D>(p->curobjidpiper[0]) != nullptr)
                        //    applyMethod< apply_setPartFlag<GroupElements3D>>(p->curobjidpiper, p->methodcontext, p->localvar, p->femodel);
                    }
                }
				else if (p->curobjtype == "Parameter") {	
					if (p->methodcontext.method_name == "setId") {
						p->curobjidpiper = apply_setId<FEModelParameter>(p->methodcontext, p->localvar, p->femodel, p->getCurKw());
					}
					else if (p->methodcontext.method_name == "setValue") {
						applyMethod< apply_setValue< FEModelParameter>>(p->curobjidpiper, p->methodcontext, p->localvar, p->femodel);
					}
				}

				else if (p->curobjtype == "Node") {	
					if (p->methodcontext.method_name == "setId") {
						p->curobjidpiper = apply_setId<Node>(p->methodcontext, p->localvar, p->femodel, p->getCurKw());
					}
					else if (p->methodcontext.method_name == "setCoord") {
						applyMethod< apply_setCoord< Node>>(p->curobjidpiper, p->methodcontext, p->localvar, p->femodel);
					}
				}


				//else if (p->curobjtype == "Joint") {					
				//	if (p->methodcontext.method_name == "setId") {
				//		p->curobjidpiper = apply_setId<FEJoint>(p->methodcontext, p->localvar, p->femodel, p->curkw);
				//	}
				//	if (p->methodcontext.method_name == "setType") {
				//		applyMethod< apply_setType<FEJoint>>(p->curobjidpiper, p->methodcontext, p->localvar, p->femodel);
				//	}
				//	else if (p->methodcontext.method_name == "setCenter") {
				//		set<string> kwsource = p->meshcomp[MESHCOMP::componentNode];
				//		applyMethod< apply_setCenter<FEJoint>>(p->curobjidpiper, p->methodcontext, p->localvar, kwsource, p->femodel);
				//	}
				//	else if (p->methodcontext.method_name == "setAxis") {
				//		set<string> kwsource = p->meshcomp[MESHCOMP::componentNode];
				//		applyMethod< apply_setAxis<FEJoint>>(p->curobjidpiper, p->methodcontext, p->localvar, kwsource, p->femodel);
				//	}
				//	else if (p->methodcontext.method_name == "setDof") {
				//		set<string> kwsource = p->meshcomp[MESHCOMP::componentNode];
				//		applyMethod< apply_setDof<FEJoint>>(p->curobjidpiper, p->methodcontext, p->localvar, kwsource, p->femodel);
				//	}
				//}



					



				else if (p->curobjtype == "GroupNode") {					
					if (p->methodcontext.method_name == "setId") {
						p->curobjidpiper = apply_setId<GroupNode>(p->methodcontext, p->localvar, p->femodel, p->getCurKw());
					}
					else if (p->methodcontext.method_name == "setName") {
						applyMethod< apply_setName<GroupNode>>(p->curobjidpiper, p->methodcontext, p->localvar,  p->femodel);
					}
                    else if (p->methodcontext.method_name == "addInGroup") {
						ParserContext::keywordcont kwsource = p->getKeywords(MESHCOMP::componentNode);
                        p->methodcontext.sourcekeywords = kwsource;
                        //applyMethod< apply_addInGroup<GroupNode, Node>>(p->curobjidpiper, p->methodcontext, p->localvar, kwsource, p->femodel);
					}
				}


				else if (p->curobjtype == "Element3D") {
					if (p->methodcontext.method_name == "setId") {
						p->curobjidpiper = apply_setId<Element3D>(p->methodcontext, p->localvar, p->femodel, p->getCurKw());
					}
					else if (p->methodcontext.method_name == "setElemDef") {
						ParserContext::keywordcont kwsource = p->getKeywords(MESHCOMP::componentNode);
						applyMethod< apply_setElemDef<Element3D>>(p->curobjidpiper, p->methodcontext, p->localvar, kwsource, p->femodel);
					}

				}

				else if (p->curobjtype == "Element2D") {
					if (p->methodcontext.method_name == "setId") {
						p->curobjidpiper = apply_setId<Element2D>(p->methodcontext, p->localvar, p->femodel, p->getCurKw());
					}
					else if (p->methodcontext.method_name == "setElemDef") {
						ParserContext::keywordcont kwsource = p->getKeywords(MESHCOMP::componentNode);
						applyMethod< apply_setElemDef<Element2D>>(p->curobjidpiper, p->methodcontext, p->localvar, kwsource, p->femodel);
					}
				}

				else if (p->curobjtype == "Element1D") {
					if (p->methodcontext.method_name == "setId") {
						p->curobjidpiper = apply_setId<Element1D>(p->methodcontext, p->localvar, p->femodel, p->getCurKw());
					}
					else if (p->methodcontext.method_name == "setElemDef") {
						ParserContext::keywordcont kwsource = p->getKeywords(MESHCOMP::componentNode);
						applyMethod< apply_setElemDef<Element1D>>(p->curobjidpiper, p->methodcontext, p->localvar, kwsource, p->femodel);
					}
				}

				else if (p->curobjtype == "GroupElements1D") {					
					if (p->methodcontext.method_name == "setId") {
						p->curobjidpiper = apply_setId<GroupElements1D>(p->methodcontext, p->localvar, p->femodel, p->getCurKw());
					}
					else if (p->methodcontext.method_name == "setName") {
						applyMethod< apply_setName<GroupElements1D>>(p->curobjidpiper, p->methodcontext, p->localvar,  p->femodel);
					}
                    else if (p->methodcontext.method_name == "addInGroup") {
						ParserContext::keywordcont kwsource;
						if (p->vsourceId.size()==0)
							kwsource = p->getKeywords(MESHCOMP::componentElement1D);
						else
							kwsource = p->vsourceId;
                        p->methodcontext.sourcekeywords = kwsource;
                        //applyMethod< apply_addInGroup<GroupElements1D, Element1D>>(p->curobjidpiper, p->methodcontext, p->localvar, kwsource, p->femodel);
					}
				}

				else if (p->curobjtype == "GroupElements2D") {
					if (p->methodcontext.method_name == "setId") {
						p->curobjidpiper = apply_setId<GroupElements2D>(p->methodcontext, p->localvar, p->femodel, p->getCurKw());
					}
					else if (p->methodcontext.method_name == "setName") {
						applyMethod< apply_setName<GroupElements2D>>(p->curobjidpiper, p->methodcontext, p->localvar,  p->femodel);
					}
                    else if (p->methodcontext.method_name == "addInGroup") {
						ParserContext::keywordcont kwsource;
						if (p->vsourceId.size()==0)
							 kwsource = p->getKeywords(MESHCOMP::componentElement2D);
						else
							kwsource = p->vsourceId;
                        p->methodcontext.sourcekeywords = kwsource;
                        //applyMethod< apply_addInGroup<GroupElements2D, Element2D>>(p->curobjidpiper, p->methodcontext, p->localvar, kwsource, p->femodel);
					}
				}

				else if (p->curobjtype == "GroupElements3D") {
					if (p->methodcontext.method_name == "setId") {
						p->curobjidpiper = apply_setId<GroupElements3D>(p->methodcontext, p->localvar, p->femodel, p->getCurKw());
					}
					else if (p->methodcontext.method_name == "setName") {
						applyMethod< apply_setName<GroupElements3D>>(p->curobjidpiper, p->methodcontext, p->localvar,  p->femodel);
					}
                    else if (p->methodcontext.method_name == "addInGroup") {
						ParserContext::keywordcont kwsource;
						if (p->vsourceId.size()==0)
							 kwsource = p->getKeywords(MESHCOMP::componentElement3D);
						else
							kwsource = p->vsourceId;
                        p->methodcontext.sourcekeywords = kwsource;
                        //applyMethod< apply_addInGroup<GroupElements3D, Element3D>>(p->curobjidpiper, p->methodcontext, p->localvar, kwsource, p->femodel);
					}
				}

				else if (p->curobjtype == "GroupGroups") {
					if (p->methodcontext.method_name == "setId") {
						p->curobjidpiper = apply_setId<GroupGroups>(p->methodcontext, p->localvar, p->femodel, p->getCurKw());
					}
					else if (p->methodcontext.method_name == "setName") {
						applyMethod< apply_setName<GroupGroups>>(p->curobjidpiper, p->methodcontext, p->localvar,  p->femodel);
					}
					else if (p->methodcontext.method_name == "addInGroup") {
						ParserContext::keywordcont kwsource;
						if (p->vsourceId.size()==0) {
							kwsource = p->getKeywords(MESHCOMP::componentGElement1D);
							ParserContext::keywordcont kwsourcetmp = p->getKeywords(MESHCOMP::componentGElement2D);
							kwsource.insert( kwsourcetmp.begin(), kwsourcetmp.end());
							kwsourcetmp = p->getKeywords(MESHCOMP::componentGElement3D);
							kwsource.insert( kwsourcetmp.begin(), kwsourcetmp.end());
							kwsourcetmp = p->getKeywords(MESHCOMP::componentGNode);
							kwsource.insert( kwsourcetmp.begin(), kwsourcetmp.end());
						}
						else
							kwsource = p->vsourceId;
                        p->methodcontext.sourcekeywords = kwsource;
                        //applyMethod< apply_addInGroup<GroupGroups, Group>>(p->curobjidpiper, p->methodcontext, p->localvar, kwsource, p->femodel);
					}
				}

				else if (p->curobjtype == "Frame") {
					if (p->methodcontext.method_name == "setId") {
						p->curobjidpiper = apply_setId<Frame>(p->methodcontext, p->localvar, p->femodel, p->getCurKw());
					}
					else if (p->methodcontext.method_name == "setName") {
						applyMethod< apply_setName<Frame>>(p->curobjidpiper, p->methodcontext, p->localvar, p->femodel);
					}
					else if (p->methodcontext.method_name == "setOrigin") {
						ParserContext::keywordcont kwsource = p->getKeywords(MESHCOMP::componentNode);
                        p->methodcontext.sourcekeywords = kwsource;
                        //applyMethod< apply_setOrigin<Frame>>(p->curobjidpiper, p->methodcontext, p->localvar, kwsource, p->femodel);
					}
					else if (p->methodcontext.method_name == "setFirstAxis") {
						ParserContext::keywordcont kwsource = p->getKeywords(MESHCOMP::componentNode);
                        p->methodcontext.sourcekeywords = kwsource;
                        //applyMethod< apply_setFirstAxis<Frame>>(p->curobjidpiper, p->methodcontext, p->localvar, kwsource, p->femodel);
					}
					else if (p->methodcontext.method_name == "setPlane") {
						ParserContext::keywordcont kwsource = p->getKeywords(MESHCOMP::componentNode);
                        p->methodcontext.sourcekeywords = kwsource;
                        //applyMethod< apply_setPlane<Frame>>(p->curobjidpiper, p->methodcontext, p->localvar, kwsource, p->femodel);
					}
					else if (p->methodcontext.method_name == "setFirstDirection") {
						applyMethod< apply_setFirstDirection<Frame>>(p->curobjidpiper, p->methodcontext, p->localvar, p->femodel);
					}
					else if (p->methodcontext.method_name == "setSecondDirection") {
						applyMethod< apply_setSecondDirection<Frame>>(p->curobjidpiper, p->methodcontext, p->localvar, p->femodel);
					}
				}

			}


            void restoreContext(MethodData& methodata, ParserContext* p, bool truefalse) {
                p->curobjtype = methodata.objet_type;
                p->methodcontext = methodata.methodcontext;
                if (truefalse)
                    p->curobjidpiper = methodata.curobjidpiper;
                p->localvar = methodata.var;
            }
            
            
            void applyObjectMethodSecond(ParserContext* p) {
                if (p->curobjtype == "ObjectGroup") {
                    if (p->methodcontext.method_name == "setId") {
                        // the group exist already
                        VId id;
                        std::set<std::string> kwsource = p->methodcontext.sourcekeywords;
                        if (apply_getId<GroupNode>(id, p->methodcontext, p->localvar, p->femodel, kwsource))
                            p->curobjidpiper = id;
                        else if (apply_getId<GroupElements1D>(id, p->methodcontext, p->localvar, p->femodel, kwsource))
                            p->curobjidpiper = id;
                        else if (apply_getId<GroupElements2D>(id, p->methodcontext, p->localvar, p->femodel, kwsource))
                            p->curobjidpiper = id;
                        else if (apply_getId<GroupElements3D>(id, p->methodcontext, p->localvar, p->femodel, kwsource))
                            p->curobjidpiper = id;
                        else if (apply_getId<GroupGroups>(id, p->methodcontext, p->localvar, p->femodel, kwsource))
                            p->curobjidpiper = id;
                    }
                    else if (p->methodcontext.method_name == "setName") {
                        if (p->femodel->get<GroupNode>(p->curobjidpiper[0]) != nullptr)
                            applyMethod< apply_setName<GroupNode>>(p->curobjidpiper, p->methodcontext, p->localvar, p->femodel);
                        else if (p->femodel->get<GroupElements1D>(p->curobjidpiper[0]) != nullptr)
                            applyMethod< apply_setName<GroupElements1D>>(p->curobjidpiper, p->methodcontext, p->localvar, p->femodel);
                        else if (p->femodel->get<GroupElements2D>(p->curobjidpiper[0]) != nullptr)
                            applyMethod< apply_setName<GroupElements2D>>(p->curobjidpiper, p->methodcontext, p->localvar, p->femodel);
                        else if (p->femodel->get<GroupElements3D>(p->curobjidpiper[0]) != nullptr)
                            applyMethod< apply_setName<GroupElements3D>>(p->curobjidpiper, p->methodcontext, p->localvar, p->femodel);
                        else if (p->femodel->get<GroupGroups>(p->curobjidpiper[0]) != nullptr)
                            applyMethod< apply_setName<GroupGroups>>(p->curobjidpiper, p->methodcontext, p->localvar, p->femodel);
                    }
                    else if (p->methodcontext.method_name == "setPart") {
                        if (p->femodel->get<GroupElements1D>(p->curobjidpiper[0]) != nullptr)
                            applyMethod< apply_setPartFlag<GroupElements1D>>(p->curobjidpiper, p->methodcontext, p->localvar, p->femodel);
                        else if (p->femodel->get<GroupElements2D>(p->curobjidpiper[0]) != nullptr)
                            applyMethod< apply_setPartFlag<GroupElements2D>>(p->curobjidpiper, p->methodcontext, p->localvar, p->femodel);
                        else if (p->femodel->get<GroupElements3D>(p->curobjidpiper[0]) != nullptr)
                            applyMethod< apply_setPartFlag<GroupElements3D>>(p->curobjidpiper, p->methodcontext, p->localvar, p->femodel);
                    }
                }



                else if (p->curobjtype == "GroupNode") {
                    if (p->methodcontext.method_name == "addInGroup") {
                        ParserContext::keywordcont kwsource = p->methodcontext.sourcekeywords;
                        applyMethod< apply_addInGroup<GroupNode, Node>>(p->curobjidpiper, p->methodcontext, p->localvar, kwsource, p->femodel);
                    }
                }

                else if (p->curobjtype == "GroupElements1D") {
                    if (p->methodcontext.method_name == "addInGroup") {
                        ParserContext::keywordcont kwsource = p->methodcontext.sourcekeywords;
                        applyMethod< apply_addInGroup<GroupElements1D, Element1D>>(p->curobjidpiper, p->methodcontext, p->localvar, kwsource, p->femodel);
                    }
                }

                else if (p->curobjtype == "GroupElements2D") {
                    if (p->methodcontext.method_name == "addInGroup") {
                        ParserContext::keywordcont kwsource = p->methodcontext.sourcekeywords;
                        applyMethod< apply_addInGroup<GroupElements2D, Element2D>>(p->curobjidpiper, p->methodcontext, p->localvar, kwsource, p->femodel);
                    }
                }

                else if (p->curobjtype == "GroupElements3D") {
                    if (p->methodcontext.method_name == "addInGroup") {
                        ParserContext::keywordcont kwsource = p->methodcontext.sourcekeywords;
                        applyMethod< apply_addInGroup<GroupElements3D, Element3D>>(p->curobjidpiper, p->methodcontext, p->localvar, kwsource, p->femodel);
                    }
                }

                else if (p->curobjtype == "GroupGroups") {
                    if (p->methodcontext.method_name == "addInGroup") {
                        ParserContext::keywordcont kwsource = p->methodcontext.sourcekeywords;
                        applyMethod< apply_addInGroup<GroupGroups, Group>>(p->curobjidpiper, p->methodcontext, p->localvar, kwsource, p->femodel);
                    }
                }

                else if (p->curobjtype == "Frame") {
                    if (p->methodcontext.method_name == "setOrigin") {
                        ParserContext::keywordcont kwsource = p->methodcontext.sourcekeywords;
                        applyMethod< apply_setOrigin<Frame>>(p->curobjidpiper, p->methodcontext, p->localvar, kwsource, p->femodel);
                    }
                    else if (p->methodcontext.method_name == "setFirstAxis") {
                        ParserContext::keywordcont kwsource = p->methodcontext.sourcekeywords;
                        applyMethod< apply_setFirstAxis<Frame>>(p->curobjidpiper, p->methodcontext, p->localvar, kwsource, p->femodel);
                    }
                    else if (p->methodcontext.method_name == "setPlane") {
                        ParserContext::keywordcont kwsource = p->methodcontext.sourcekeywords;
                        applyMethod< apply_setPlane<Frame>>(p->curobjidpiper, p->methodcontext, p->localvar, kwsource, p->femodel);
                    }
                }
            }
            
            
            void applyUpdateObjectMethod(ParserContext* p) {
				if (p->curobjtype == "Parameter") {	
					if (p->methodcontext.method_name == "setId") {
						VId id;
						apply_getId<FEModelParameter>( id, p->methodcontext, p->localvar, p->femodel, p->getCurKw());
						p->curobjidpiper.clear();
						p->curobjidpiper= id;

						//p->curobjidpiper = apply_getId<FEModelParameter>(p->methodcontext, p->localvar, p->femodel, p->curkw);
					}
					else if (p->methodcontext.method_name == "setValue") {
						if (p->curobjidpiper.size()>0) {
							VId::const_iterator itvid=p->curobjidpiper.begin();
							vector<string>::iterator itstr=p->updatecontext.updatelinekw.begin();
							vector<bool>::const_iterator itbool;
							//
							vector<vector<VarBase*>> vloc = p->methodcontext.getInput( p->localvar);
							vector<VarBase*> loc=vloc[0];
							ParseParam pp=loc[0]->getParam();
							string paramname = vloc[1].back()->get<std::string>( 0);
							std::transform(paramname.begin(), paramname.end(), paramname.begin(), ::tolower);
							int count=0;
							for (itbool=p->updatecontext.isupdateline.begin(); itbool!=p->updatecontext.isupdateline.end(); ++itbool) {
								if (*itbool) { 
									if (p->updatecontext.map_count_var[count].find(p->methodcontext.method_input[0])!= 
										p->updatecontext.map_count_var[count].end()) {
											set<string> listparam = p->femodel->get<FEModelParameter>(  *itvid)->getListParameterNames();
											//if (listparam.find( paramname) != listparam.end()) {
												stringstream ss;
												vector<double> paramvalue=p->femodel->get<FEModelParameter>(  *itvid)->get( paramname);
												//
												updateValueCoord( *itstr, ss, paramvalue, pp);
												*itstr= std::string(ss.str());
											//}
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
						//copyline( *(p->outstream), p->updatecontext.updatelinekw);
						//p->updatecontext.reset();
					}
				}


				else if (p->curobjtype == "Node") {	
					if (p->methodcontext.method_name == "setId") {
						VId id;
						apply_getId<Node>( id, p->methodcontext, p->localvar, p->femodel, p->getCurKw());
						p->curobjidpiper.clear();
						p->curobjidpiper= id;
					}
					else if (p->methodcontext.method_name == "setCoord") {

						VId::const_iterator itvid=p->curobjidpiper.begin();
						vector<string>::iterator itstr=p->updatecontext.updatelinekw.begin();
						vector<bool>::const_iterator itbool;
						//
						vector<vector<VarBase*>> vloc = p->methodcontext.getInput( p->localvar);
						vector<VarBase*> loc=vloc[0];
						ParseParam pp=loc[0]->getParam();
						//
						for (itbool=p->updatecontext.isupdateline.begin(); itbool!=p->updatecontext.isupdateline.end(); ++itbool) {
							if (*itbool) {
								stringstream ss;
								Coord coord=p->femodel->getNode( *itvid).get();
								vector<double> newcoord;
								newcoord.push_back( coord[0]);
								newcoord.push_back( coord[1]);
								newcoord.push_back( coord[2]);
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
						//copyline( *(p->outstream), p->updatecontext.updatelinekw);
						//p->updatecontext.reset();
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
                    ss << setw(pp.m_length) << coord[n];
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
				for (unsigned int n=0; n<pp.m_offset; n++) {
					ss << tokens[0] << pp.m_sep;
					tokens.erase( tokens.begin());
				}
				unsigned int n=0;
				while (n<pp.m_repeat) {
					ss << coord[n] <<  pp.m_sep;
					tokens.erase( tokens.begin());
					if (pp.m_offrepeat > 1) {
						for (unsigned int n=0; n<pp.m_offrepeat; n++) {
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


            void keywordParseXml(tinyxml2::XMLElement* element, std::vector<std::string>& vkey, std::vector<std::vector<IdKey>>& vidkey) {
				while (element!=nullptr) {
                    vkey.push_back(element->Attribute("kw"));
					if (element->FirstChildElement("id")) {
						VId vid;
						parseIds( vid, element->FirstChildElement("id"));
                        std::vector<IdKey> tmp;
						for (VId::const_iterator it=vid.begin(); it!=vid.end(); ++it) {
                            tmp.push_back( IdKey(*it));
						}
                        vidkey.push_back(tmp);
					}
					else if (element->FirstChildElement("name")) {
						vector<string> vname;
						parseNames( vname, element->FirstChildElement("name"));
                        std::vector<IdKey> tmp;
                        for (vector<string>::const_iterator it = vname.begin(); it != vname.end(); ++it) {
                            tmp.push_back(IdKey(*it));
                        }
                        vidkey.push_back(tmp);
					}
					else {
                        std::vector<IdKey> tmp;
                        vidkey.push_back(tmp);
                    }
					element = element->NextSiblingElement("keyword");
				}
			}




		}
	}
}
