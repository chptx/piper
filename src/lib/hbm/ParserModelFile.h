#ifndef PARSERMODELFILE__H
#define PARSERMODELFILE__H


#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include "ParserFormatRule.h"
#include "ParserModelDescription.h"
#include "ParserContext.h"
#include "Metadata.h"

#include <string>
#include <vector>

namespace piper {
	namespace hbm {
		class FEModel;
		namespace parser {
			
			

			/**
			* @brief The ParserModelFile class encapsulates parsing/updating of the FE model files.
			*
			*
			* @author Erwan Jolivet @date 2015
			* \ingroup libhbm
			*/
			class HBM_EXPORT ParserModelFile {
			public:
				/*!
				*  \brief Construct ParserModelFile with formatrules file (xml file) and model description file (xml)
				*
				*  \param formatrulesFile: xml file with general format information and rules to parse keyword FE format
				*
				*/
				ParserModelFile(std::string const& formatrulesFile);
				/*!
				*  \brief Construct ParserModelFile with formatrules file (xml file) and model description file (xml)
				*
				*  \param formatrulesFile: xml file with general format information and rules to parse keyword FE format
				*  \param modelrulesFile:  xml file with association to generate hbm metadata
				*
				*/
				ParserModelFile(std::string const& formatrulesFile, std::string const& modelrulesFile);

				/*!
				*  \brief do the parsing of FE model files
				*
				*  \param femodel: pointer to FEModel instance
				*  \param modelfile:  file path to FE model file
				*  \param whole:  true: parse all keywords defined in format rules; false: parse only nodes and element (for environment model)
				*  \param trame:  trame: string to append to keyword, to avoid conflict between FE hbm model and environment model.
				*
				*/
				void doParsing( FEModel* femodel, std::string const& modelfile, bool whole=true, std::string trame="");


				/*!
				*  \brief do the update of FE model files
				*
				*  \param femodel: pointer to FEModel instance
				*  \param filename:  file path to the original FE model file
				*  \param targetdirectory: directory where updated model files are written
				*  \param msg:  message to write as comment at the beginning of updated file
				*
				*/
				void doUpdating( FEModel* femodel, const std::string& filename, const std::string& targetdirectory, std::vector<std::string> const& msg);

				void fillMetadata( FEModel* femodel, Metadata& metadata);

			private:

				ParserFormatRule m_formatrules;
				ParserModelDescription m_modeldescription;
				ParserContext m_context;

				std::vector<std::string> parsefile(  FEModel* femodel, const std::string filename);
				std::vector<std::string> updatefile( FEModel* femodel, const std::string& source, const std::string& target, std::vector<std::string> const& msg);

				//void cleanParameter(  FEModel* femodel);


			};


		}
	}
}


#endif