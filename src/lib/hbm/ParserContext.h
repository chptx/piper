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
#include "ParserFormatRule.h"
#include "ParserModelDescription.h"

#include <set>
#include <sstream>
#include <algorithm>
#include <string>

namespace piper {
    namespace hbm {
        namespace parser {
            class Association;

            class fileRessource{
            public:
                fileRessource() : m_counter(0) {}
                ~fileRessource();

                virtual void open(std::string const& filename)=0;
                bool isOpen() const;
                void close();

                std::string const& getFilename();

                unsigned int getCounterLine() const;

           protected:
                fstream m_file;
                std::string m_filename;
                unsigned int m_counter;
                std::vector<int> m_commentcar;
            };

            class fileRessourceUpdate : public fileRessource {
            public:
                void open(std::string const& filename);
                void write(std::string const& line);

            };

            class fileRessourceParse : public  fileRessource {
            public:
                void open(std::string const& filename);
                void setSearchInfo(std::vector<int> const& commentcar);
                bool getnextkeyword(ParserFormatRule::keywordcont const& listKw);
                ParserFormatRule::Kw const& getCurrentLineKeyword() const;
                // copy line in target file until a requested keyword is found
                bool copykeyword(fileRessourceUpdate& target, ParserFormatRule::keywordcont const& listKw);
                void nextLine();
                bool nextLineNoSkipComment();


                std::string const& getCurLine() const;
                std::string& getCurLine();

            private:
                ParserFormatRule::Kw m_kw;
                std::string m_line;

                std::istream& safeGetlineAndKeywords(bool& iscomment);
                std::istream& safeGetlineAndKeywordsNoSkip(bool& iscomment);
                std::istream& safeGetline();
                bool isRequestedkeyword(ParserFormatRule::keywordcont const& listKw) const;
            };


           class ParserContext {
            public:
                //ParserContext();
                explicit ParserContext(std::string const& formatrulesFile);
                explicit ParserContext(std::string const& formatrulesFile, std::string const& modelrulesFile);
                ~ParserContext();

                //void initFormatrule(std::string const& formatrulesFile);
                //void initModelDescription(std::string const& modelrulesFile);

                void setFEModel(FEModel* femodelset);

                void parsing();
                void updating();

                void parseOnlyMeshComponent();

                void parseOnlyNonMeshComponent();


                void freeRessources();

                fileRessourceParse& getFileRessourceParse();
                fileRessourceUpdate& getFileRessourceUpdate();

                ParserFormatRule const& getParserFormatRule() const;
                ParserModelDescription const& getModelDescription() const;

                void setParsedKw(ParserFormatRule::Kw const& kw) { curkwparsed = kw; }
                const ParserFormatRule::Kw& getParsedKw() const { return curkwparsed; }

                std::vector<std::string> const& getIncfiles() const;
                void addIncFiles(std::string const& file);
                void incFileReset();

                void applyObjectMethod();

                void applyUpdateObjectMethod();

                /// pointer to femodel
                FEModel* femodel;

            private:
                ParserFormatRule m_formatrules;
                ParserModelDescription m_modeldescription;

                fileRessourceParse m_file;
                fileRessourceUpdate m_fileoutput;
                // current kw parsed
                ParserFormatRule::Kw curkwparsed;

                //
                std::vector<std::string> incfiles;















                // update context
                struct updateContext {
                    int count;
                    std::vector<bool> isupdateline;
                    std::vector<std::string> updatelinekw;
                    std::map<int, std::set<std::string>> map_count_var;
                    void reset() { count = -1; isupdateline.clear(); updatelinekw.clear(); map_count_var.clear();}
                };

                


            public:

                /// container for association
                std::vector< Association*> association;
                /// current parser status: result of condition evaluation
                bool resultcondition;
                /// current parser status: current string to be parsed
                std::string strconditiontest;
                /// current parser status: container of local variables
                localVar localvar;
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
                /// reset context of the parser when start to parse a new keyword
                void contextReset();
                    if (option == PARSER_OPTION::NODES_ONLY) {
                        m_option = OPTION::EVAL_NODES_ONLY;
                    }
                    else {
                    }



            };

        }
    }
}

#endif
