#ifndef PIPER_HBM_PARAMETER_H
#define PIPER_HBM_PARAMETER_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include "BaseMetadata.h"
#include "types.h"

namespace piper {
	namespace hbm {

		/**
		* @brief HBM parameter.
		*
		* @author Erwan Jolivet @date 2015
		*/
        class HBM_EXPORT HbmParameter : public BaseMetadata {
		public:

			HbmParameter();
			HbmParameter(std::string const& name);
			HbmParameter(tinyxml2::XMLElement* element);

			void serializeXml(tinyxml2::XMLElement* element) const;

			void setName(const std::string& name);
			std::string const& name() const;

			void setSource(const std::string& source);
			std::string const& source() const;

            double scaleFactor() const { return m_scalefactor; }
            void setScaleFactor(const double& value) { m_scalefactor = value; }

			VId FEparameters;

		private:
			void parseXml(tinyxml2::XMLElement* element);

			double m_scalefactor;
			std::string m_name;
			std::string m_source;

		};

	}
}

#endif
