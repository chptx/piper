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
				typedef std::map<std::string, MESHCOMP> Map_Comp_String;
				typedef std::map<std::string, Term*> KeywordParserCont;
				typedef std::set<std::string> keywordcont;
				typedef std::map<MESHCOMP, keywordcont> MeshCompCont;

				static Map_Comp_String create_mapCompstr(); 
			public:
				ParserContext();
				~ParserContext();

				typedef std::string Kw;
				// stream for nput file
				std::ifstream* stream;
				// stream for updated file
				std::ofstream* outstream;
				//factory term
				FactoryTerm facTerm;
				// init with registration
				void init();
				// store format in formation
				formatinfo m_format;
				// store keyword for each piper component
				static Map_Comp_String m_mapCompstr;
				MeshCompCont meshcomp;
				//store keyword parsing rule for each registered keyword
				KeywordParserCont keywordrules;
				// store registered keyword
				keywordcont keywordlist;
				// 
				ActionType actionType;
				OPTION option;
				//result of condition evaluation
				bool resultcondition;
				// curfile
				std::string curfile;
				// current keyword
				std::string curkw;
				// current line fo file
				std::string curline;
				// line counter
				unsigned int countline;
				// current string to be parsed
				std::string strtoparse;
				// store local variable
				vectorVar localvar;
				// curent object ype
				std::string curobjtype;
				// update context
				updateContext updatecontext;
				std::vector<std::string> updateline;
				// method context
				methodContext methodcontext;
				// sourceId context
				std::set<std::string> vsourceId;
				// vector of include file path
				std::vector<std::string> incfiles;
				// current object Id(s)
				std::vector<Id> curobjidpiper;
				// femodel
				FEModel* femodel;
				//association
				std::vector< Association*> association;;
				// struture to store parameter context
				typedef std::map<std::string, std::vector<IdFormat>> parameterContextCont;
				parameterContextCont parametercontext; // restriction of parameter to keep in FEmodel based on kw

				// utilities
				void nextlineSkip();
				void nextlineSkip( ActionType action);
				void defineKwList( );
				void checkKwList();
				void contextReset();
				bool getnextkeyword();
				bool copykeyword( );

			private:				
				bool isRequestedkeyword( std::string& testline);

			};

		}
	}
}

#endif