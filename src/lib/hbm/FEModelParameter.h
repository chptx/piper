#ifndef FEMODELPARAMETER_H
#define FEMODELPARAMETER_H

#include "MeshComponent.h"
#include "MeshComponentContainer.h"
#include "IdGenerator.h"

#include <string>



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
		class FEModelParameter: public MeshComponent< map_parameter>, public IdGenerator<FEModelParameter> {
		public:
			FEModelParameter(): MeshComponent< map_parameter>() {};
			FEModelParameter( const Id& id): MeshComponent< map_parameter>( id) {};
			void setValue( const std::string& valuename, const std::vector<double>& value); 
			std::vector<double> get( const std::string& valuename) const; 
			// ------------- interface --------------
			//virtual void print() const;
			virtual void convId( std::map<Id,Id>& map_id) {};
			void read(IReader* reader, FEModel* mesh) {};
			virtual void add(FEModel* mesh) {};
		};

		class FEModelParameters : public MeshComponentContainer< FEModelParameter> {
		public:
			FEModelParameters(): MeshComponentContainer< FEModelParameter>( "FEModelParameter")  {};
		};


	}
}
#endif