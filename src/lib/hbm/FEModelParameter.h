#ifndef FEMODELPARAMETER_H
#define FEMODELPARAMETER_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include "MeshComponent.h"
#include "MeshComponentContainer.h"
#include "types.h"

#include <string>
#include <set>



namespace piper {
	namespace hbm {
		typedef std::map<std::string, std::vector<double>> map_parameter;
		/**
		* @brief Class to store parameter to scale from FE model.
		*
		* Container for parameter to be scaled 
		*
		* @author Erwan Jolivet @date 2015
		*/
		class HBM_EXPORT FEModelParameter: public MeshComponent< map_parameter, FEModelParameter> {
		public:
			FEModelParameter( const std::string& key, const unsigned int& id): MeshComponent< map_parameter, FEModelParameter>( key, id) {};
			FEModelParameter( const std::string& key, const std::string& idstr): MeshComponent< map_parameter, FEModelParameter>( key, idstr) {};
			FEModelParameter( const std::string& key, const unsigned int& id, const std::string& idstr): MeshComponent< map_parameter, FEModelParameter>( key, id, idstr) {};
			FEModelParameter( const std::string& key, const IdVendor& idv): MeshComponent< map_parameter, FEModelParameter>( key, idv) {};

			//FEModelParameter( const Id& id): MeshComponent< map_parameter, FEModelParameter>( id) {};
			FEModelParameter(tinyxml2::XMLElement* element);


			void setValue( const std::string& valuename, const std::vector<double>& value); 
			std::vector<double> get( const std::string& valuename) const; 
			void deleteParam( const std::string& valuename);
			std::set<std::string> getListParameterNames() const;
			void serializeXml(tinyxml2::XMLElement* element) const; 
			
			// ------------- interface --------------
			virtual void convId( std::map<Id,Id>& map_id) {};

		private:
			void parseXml(tinyxml2::XMLElement* element);
		};

		class HBM_EXPORT FEModelParameters : public MeshComponentContainer< FEModelParameter> {
		public:
			FEModelParameters(): MeshComponentContainer< FEModelParameter>( "FEModelParameter")  {};
			void setEntity( FEModelParameter* param);

			const std::map<std::string, SId>& getListParameters() const {return m_listparam;};
			void setValue( const Id& id, const std::string& valuename, const std::vector<double>& value); 


		private:
			void updateListParameters( const Id& id);
			std::map<std::string, SId> m_listparam;
		};


	}
}
#endif