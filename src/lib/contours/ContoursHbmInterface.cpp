#include "ContoursHbmInterface.h"

using namespace std;
using namespace piper::hbm;
namespace piper {
	namespace contours {

		ContoursHbmInterface::ContoursHbmInterface() {
		}

		ContoursHbmInterface::~ContoursHbmInterface()
		{
		}

		
		SId ContoursHbmInterface::getLandmarkids(FEModel& c_femodel, Metadata& c_meta, string c_name){
			SId nid_content;
			if (c_meta.hasLandmark(c_name))
			{
				VId idgroupe = c_meta.landmark(c_name).get_groupNode();
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(c_femodel.getGroupNode(*it).get().begin(), c_femodel.getGroupNode(*it).get().end());
			}
			return nid_content;
		}

		SId ContoursHbmInterface::getGenericMetadataids(FEModel& c_femodel, Metadata& c_meta, string c_name){
			SId nid_content;
			if (c_meta.hasGenericmetadata(c_name))
			{
				VId idgroupe = c_meta.genericmetadata(c_name).get_groupNode();
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(c_femodel.getGroupNode(*it).get().begin(), c_femodel.getGroupNode(*it).get().end());
			}
			return nid_content;
		}


	}
}