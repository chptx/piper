#ifndef PARSERCONTEXT__H
#define PARSERCONTEXT__H


#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include "ParserHelper.h"

#include <set>
#include <sstream>
#include <fstream>
#include <algorithm>

namespace piper {
    namespace hbm {
        namespace parser {
            //class fileReader {
            //public:
            //    void init(ifstream &file, std::vector<std::string> const& comments);
            //    std::string& readLine();
            //    bool eof() const {return test_eof; }

            //private:
            //    /// stream for input file
            //    std::ifstream* stream;
            //    //
            //    std::string m_str;

            //    int bufLength;
            //    int strEnd;
            //    int strStart;
            //    __int64 bufPosInFile;
            //    __int64 fileSize;
            //    char* buf;

            //    void lineHandler(char*buf, int l, __int64 pos);
            //    void bufferScroll();

            //    std::vector<std::string> comment;
            //    bool test_eof;
            //};

            class Association;
            class rule;
            class ParserContext {
            private:
                //fileReader m_reader;



                struct formatinfo {
                    formatinfo() : format("undefined"), separator("none") {}
                    std::string format;
                    std::vector<std::string> commcar;
                    std::set<std::string> inckw;
                    std::string separator;
                };

                // update context
                struct updateContext {
                    int count;
                    std::vector<bool> isupdateline;
                    std::vector<std::string> updatelinekw;
                    std::map<int, std::set<std::string>> map_count_var;
                    void reset() { count = -1; isupdateline.clear(); updatelinekw.clear(); map_count_var.clear(); }
                };

                enum ActionType { PARSE, UPDATE };

                enum OPTION{ EVAL, EVALSECOND, UPDATE_FILES };


                typedef std::map<std::string, MESHCOMP> Map_Comp_String;
                typedef std::map<std::string, rule*> KeywordParserCont;

                static Map_Comp_String m_mapCompstr;
                static Map_Comp_String create_mapCompstr();
            public:
                ParserContext();
                ~ParserContext();

                typedef std::string Kw;
                typedef std::set<std::string> keywordcont;
                typedef std::map<MESHCOMP, keywordcont> MeshCompCont;


                //void initreader(ifstream &file) { m_reader.init(file, m_format.commcar); }
                /// stream for input file
                std::ifstream* stream;
                /// stream for updated file
                std::ofstream* outstream;
                /// pointer to femodel
                FEModel* femodel;
                ///factory for term of rules
                Factory<Term> facTerm;
                ///factory for term of rules
                Factory<TermDescription> facTermDescription;
                /// container of format information
                formatinfo m_format;

                ///container of keyword parsing rule for each registered keyword
                KeywordParserCont keywordrules;
                /// container for association
                std::vector< Association*> association;





                /// current parser status: result of condition evaluation
                bool resultcondition;

                /// current parser status: rcurrent line fo file
                std::string curline;

                /// current parser status: current string to be parsed
                std::string strconditiontest;
                /// current parser status: container of local variables
                vectorVar localvar;
                /// current parser status: curent object ype
                std::string curobjtype;


                /// update context
                updateContext updatecontext;
                std::vector<std::string> updateline;


                /// method context
                methodContext methodcontext;
                // sourceId context
                std::set<std::string> vsourceId;

                /// current parser status: current object Id(s)
                VId curobjidpiper;
                bool isSetId;
                bool isEvalSecond;

                // get MeshComp from string
                MESHCOMP getMeshCompfromString(const std::string& str);
                /// utilities function: go to next line (skip comment lines)
                void nextlineSkip();
                /// reset context of the parser when start to parse a new keyword
                void contextReset();
                void resetCounterLine() { m_countline = 0; };
                void ClearIncfiles();
                std::vector<std::string>& getIncfiles() { return incfiles; };
                /// go to next line with registered keywords in keywrds list
                bool getnextkeyword()  {
                    while (!stream->eof()) {
                        if (!isRequestedkeyword(curline)) {
                            nextlineSkip();
                            if (stream->eof() && isRequestedkeyword(curline)) {
                                return true;
                            }
                        }
                        else {
                            return true;//here a card to read
                        }
                    }
                    return false;
                }
                /// go to next line with registered keywords in keywrds list nd copy non parser keywrods to ouputstream file
                bool copykeyword();
                /// set parsing mode: parse only keyword related to nodes and elements
                void setParsgingMode_EVAL() {
                    m_actionType = ActionType::PARSE;
                    m_option = OPTION::EVAL;
                    defineKwList();
                }
                /// set parsing mode: parse all keywords not parse in setParsgingMode_Mesh
                void setParsgingMode_EVALSECOND() {
                    m_actionType = ActionType::PARSE;
                    m_option = OPTION::EVALSECOND;
                    defineKwList();
                }
                /// set updating mode
                void setUpdatingMode() {
                    m_actionType = ActionType::UPDATE;
                    m_option = OPTION::UPDATE_FILES;
                    checkKwList();
                    defineKwList();
                }
                /// retun true if parsing
                bool isParsing() const{ return m_actionType == ActionType::PARSE; }
                /// return true if updating
                bool isUpdating() const{ return m_actionType == ActionType::UPDATE; }
                ///// return true if parse environement model
                //bool isParsingEnv() const { return (m_option == OPTION::MESH_ONLY && m_trame.length() > 0);}
                //std::string getTrame() const {return m_trame;};
                /// return current line counter
                unsigned int getCountLine() const { return m_countline; }
                /// return current kw
                const Kw& getCurKw() const { return curkw; }
                /// return set of kw associated with a component
                keywordcont getKeywords(MESHCOMP meshcomponent) const;
                /// return current parsed keyword
                /// set of kw associated with a component
                void setKeywords(std::string const& str, ParserContext::keywordcont const setkw);
                // return list of keywords
                const keywordcont& getListKeywords() const { return m_keywordlist; };
                //set current parsed file
                void setCurrentfile(const std::string& filename) { curfile = filename; }
                //get current parsed file
                const std::string& getCurrentfile() const { return curfile; }
                /// check if all required rules are defined
                void checkKwList();
            private:
                ActionType m_actionType;
                OPTION m_option;
                /// vector of include file path
                std::vector<std::string> incfiles;
                ///line counter
                unsigned int m_countline;
                /// container of registered keyword
                keywordcont m_keywordlist;
                /// current parser status: rcurrent keyword
                Kw curkw;
                /// container of keyword registered for each piper component				
                MeshCompCont meshcomp;
                /// current parsed file
                std::string curfile;

                /// init with registration of all terms
                void initFactory();


                /// utilities function: return true if a required keyword is in testline
                bool isRequestedkeyword(std::string& testline)  {
                    if (testline.size() == 0 || testline.at(0) == ' ')
                        return false;
                    //get first words
                    std::stringstream  streamline(testline);
                    std::string firstw;
                    streamline >> firstw;
                    keywordcont::const_iterator itk;
                    itk = m_keywordlist.find(firstw);
                    if (itk != m_keywordlist.end()) {
                        curkw = *itk;
                        return true;
                    }
                    else {
                        return false;
                    }
                }
                /// utilities function: defines keywords list depending on parser option
                void defineKwList();

            };

        }
    }
}

#endif
