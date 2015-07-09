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

namespace piper {
	namespace hbm {
		namespace parser {


			class Association;

			class ParserContext {
			private:
				struct formatinfo {
					formatinfo() : format("undefined"), inckw("none"), separator("none") {}
					std::string format;
					std::vector<std::string> commcar;
					std::string inckw;
					std::string separator;
				};

			// update context
			struct updateContext {
				bool inkw;
				int count;
				std::vector<bool> isupdateline;
				std::vector<std::string> updatelinekw;
				std::map<int,std::set<std::string>> map_count_var;
				void reset() {count=-1;isupdateline.clear(); updatelinekw.clear();map_count_var.clear();}
			};
			
			enum ActionType {PARSE, UPDATE};

				enum OPTION{MESH_ONLY, UPDATE_FILES, DECLA_ONLY};


				typedef std::map<std::string, MESHCOMP> Map_Comp_String;
				typedef std::map<std::string, Term*> KeywordParserCont;
				typedef std::set<std::string> keywordcont;
				typedef std::map<MESHCOMP, keywordcont> MeshCompCont;
				
				static Map_Comp_String m_mapCompstr;
				static Map_Comp_String create_mapCompstr(); 
			public:
				ParserContext();
				~ParserContext();

				typedef std::string Kw;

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
				/// container of keyword registered for each piper component				
				MeshCompCont meshcomp;
				///container of keyword parsing rule for each registered keyword
				KeywordParserCont keywordrules;
				/// container for association
				std::vector< Association*> association;




				
				/// current parser status: result of condition evaluation
				bool resultcondition;
				/// current parser status: curfile
				std::string curfile;
				/// current parser status: rcurrent keyword
				Kw curkw;
				/// current parser status: rcurrent line fo file
				std::string curline;

				/// current parser status: current string to be parsed
				std::string strtoparse;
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
				/// vector of include file path
				std::vector<std::string> incfiles;
				/// current parser status: current object Id(s)
				std::vector<Id> curobjidpiper;



				
				/// init with registration of all terms
				void init();
				// get MeshComp from string
				MESHCOMP getMeshCompfromString( const std::string& str);
				/// utilities function: go to next line (skip comment lines)
				void nextlineSkip();
				/// reset context of the parser
				void contextReset();
				/// go to next line with registered keywords in keywrds list
				bool getnextkeyword();
				/// go to next line with registered keywords in keywrds list nd copy non parser keywrods to ouputstream file
				bool copykeyword( );
				/// set parsing mode: parse only keyword related to nodes and elements
				void setParsgingMode_Mesh() {
					m_actionType = ActionType::PARSE;
					m_option=OPTION::MESH_ONLY;
					checkKwList();
					defineKwList();
				}
				/// set parsing mode: parse all keywords not parse in setParsgingMode_Mesh
				void setParsgingMode_Association() {
					m_actionType = ActionType::PARSE;
					m_option=OPTION::DECLA_ONLY;
					checkKwList();
					defineKwList();
				}
				/// set updating mode
				void setUpdatingMode() {
					m_actionType = ActionType::UPDATE;
					m_option=OPTION::UPDATE_FILES;				
					checkKwList();
					defineKwList();
				}
				/// retun true if parsing
				bool isParsing() const{ return m_actionType == ActionType::PARSE;}
				/// return true if updating
				bool isUpdating() const{ return m_actionType == ActionType::UPDATE;	}
				/// return current line counter
				unsigned int getCountLine() const { return m_countline;};
				
			private:				
				ActionType m_actionType;
				OPTION m_option;
				///line counter
				unsigned int m_countline;
				/// container of registered keyword
				keywordcont m_keywordlist;

				/// utilities function: return true if a required keyword is in testline
				bool isRequestedkeyword( std::string& testline);
				/// utilities function: defines keywords list depending on parser option
				void defineKwList( );
				/// check if all required rules are defined
				void checkKwList();
			};

		}
	}
}

#endif