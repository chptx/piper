#include "ParserHelper.h"

#include "ParserContext.h"
#include "ParserFormatRule.h"
#include "FEModel.h"
#include "Metadata.h"

#include <stdlib.h>

#include "ParserFormatRule.h"
#include "ParserModelDescription.h"

using namespace std;
namespace piper {
	namespace hbm {
		namespace parser {

            template< typename T>
            map<string, T*> Factory<T>::m_map = map<string, T*>();

            template< >
            map<string, TermDescription*> Factory<TermDescription>::m_map = map<string, TermDescription*>();

            template< >
            map<string, TermParserFormatRule*> Factory<TermParserFormatRule>::m_map = map<string, TermParserFormatRule*>();

            ParseParam::ParseParam()
                : m_type(Type::UNDEF)
                , m_offset(0)
                , m_length(0)
                , m_sep("none")
                , m_repeat(0)
                , m_offrepeat(0)
                , m_default("")
                , hasDefault(true) {}

            ParseParam::ParseParam(Type& type,
                int& offset,
                int& length,
                std::string& sep,
                unsigned int& repeat,
                unsigned int& offrepeat,
                std::string& defaultstr,
                bool& hasDefault)
                : m_type(type)
                , m_offset(offset)
                , m_length(length)
                , m_sep(sep)
                , m_repeat(repeat)
                , m_offrepeat(offrepeat)
                , m_default(defaultstr)
                , hasDefault(hasDefault) {}


            void catchValues(std::string& ss, varCont& var, paramParseCont const& paramparse, catchParamCont const& catchparam) {
                int lengthprevious = 0;
                char* ret = new char[1];
                for (auto it = catchparam.begin(); it != catchparam.end(); ++it) {
                    Type curtype = var[it->varname]->getType();
                    int start = it->start;
                    int length = it->length;
                    if (length > 0) { // fixed format
                        int lengthchar = std::min((int)ss.length() - start, length);
                        if (lengthchar > 0) {
                            if (lengthprevious != lengthchar) {
                                delete[] ret;
                                ret = new char[lengthchar + 1];
                                lengthprevious = lengthchar;
                            }
                            strncpy(ret, &ss[start], lengthchar);
                            ret[lengthchar] = '\0';
                            if (!(curtype == Type::C)) {
                                if (!(curtype == Type::F)) {
                                    unsigned int val = stringToUnsignedInt(ret);
                                    if (curtype == Type::UIpos && val>0)
                                        var[it->varname]->setValue<unsigned int>(val);
                                    else if (curtype == Type::UI)
                                        var[it->varname]->setValue<unsigned int>(val);
                                }
                                else {
                                    // 
                                    //var[it->varname]->setValue<double>(std::strtod(ret, nullptr));
                                    std::stringstream os;
                                    os << ret;
                                    operator>>(os, (Var<double>*)var[it->varname]);
                                    //var[it->varname]->setValue<double>(std::strtod(ret, nullptr));
                                }
                            }
                            else {
                                std::stringstream os(ss.substr(start, length));
                                operator>>(os, (Var<std::string>*)var[it->varname]);
                            }
                        }
                    }
                    else { //separator Format
                        std::vector<std::string> tokens;
                        std::string sepcur = paramparse.at(it->varname).m_sep;
                        if (sepcur == " ") {
                            replace(ss.begin(), ss.end(), '\t', ' ');
                            boost::split(tokens, ss, boost::is_any_of(sepcur), boost::token_compress_on);
                        }
                        else
                            boost::split(tokens, ss, boost::is_any_of(sepcur));
                        //catch  just after the offset sperator
                        if (start < tokens.size()) {
                            if (curtype == Type::C) {
                                var[it->varname]->setValue<std::string>(tokens[start]);
                            }
                            else {
                                if (curtype == Type::F) {
                                    std::stringstream os(tokens[start]);
                                    operator>>(os, (Var<double>*)var[it->varname]);
                                }
                                else {
                                    var[it->varname]->setValue<unsigned int>(stringToUnsignedInt(tokens[start].c_str()));
                                    if (curtype == Type::UIpos && var[it->varname]->get<unsigned int>().back() == 0)
                                        var[it->varname]->get<unsigned int>().pop_back();
                                }
                            }
                        }
                    }
                }
                delete[] ret;
            }

            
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

			vector<VarBase*>const& vectorVar::getVar( const string& varname) const{
				if (map_var.find( varname) != map_var.end()) 
					return map_var.at(varname);
				else {
					stringstream str;
                    str << "using undefined variable: " << varname<< endl;
					throw std::runtime_error(str.str().c_str());
				}
			}


			void vectorVar::setVar( const string& varname, VarBase* value) {
				map_var[varname].push_back( value);				
			}

			void vectorVar::delVar( const string& varname) {
				varCont::iterator it = map_var.find(varname);
				if (it != map_var.end()) {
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
                for (varCont::iterator it = map_var.begin(); it != map_var.end(); ++it) {
                    for (auto itt = it->second.begin(); itt != it->second.end(); ++itt)
                        delete *itt;
                    it->second.clear();
                }
				map_var.clear();
			}

			vector<VarBase*> deepCopyVptr( const vector<VarBase*>& v) {
				vector<VarBase*> copy;
				for(vector<VarBase*>::const_iterator it=v.begin(); it!=v.end(); ++it)
					copy.push_back( (*it)->clone() );
				return copy;
			}


			//void clear( vector<VarBase*>& vbase) {
			//	for (vector<VarBase*>::iterator it=vbase.begin(); it!=vbase.end(); ++it)
			//		delete *it;
			//	vbase.clear();
			//}

            
            
            
            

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
