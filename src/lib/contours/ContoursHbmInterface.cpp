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

		
		SId ContoursHbmInterface::getLandmarkNodeids(FEModel& c_femodel, Metadata& c_meta, string c_name){
			SId nid_content;
			if (c_meta.hasLandmark(c_name))
			{
				VId idgroupe = c_meta.landmark(c_name).get_groupNode();
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(c_femodel.getGroupNode(*it).get().begin(), c_femodel.getGroupNode(*it).get().end());
			}
			return nid_content;
		}

		SId ContoursHbmInterface::getGenericMetadataNodeids(FEModel& c_femodel, Metadata& c_meta, string c_name){
			SId nid_content;
			if (c_meta.hasGenericmetadata(c_name))
			{
				VId idgroupe = c_meta.genericmetadata(c_name).get_groupNode();
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(c_femodel.getGroupNode(*it).get().begin(), c_femodel.getGroupNode(*it).get().end());
			}
			return nid_content;
		}

		SId ContoursHbmInterface::getEntityNodeids(FEModel& c_femodel, Metadata& c_meta, string c_name) {

			SId sidnodes;
			if (c_meta.hasEntity(c_name)){
				for (auto it = c_meta.entity(c_name).get_groupElement2D().begin(); it != c_meta.entity(c_name).get_groupElement2D().end(); ++it) {
					VId sid = c_femodel.getGroupElements2D(*it).get();
					for (auto it = sid.begin(); it != sid.end(); ++it) {
						Element2D const& elem = c_femodel.getElement2D(*it);
						vector<Id>node_elem = c_femodel.getElement2D(*it).get();
						for (auto itt = node_elem.begin(); itt != node_elem.end(); ++itt){
							sidnodes.insert(*itt);
						}
					}
				}

				for (auto it = c_meta.entity(c_name).get_groupElement3D().begin(); it != c_meta.entity(c_name).get_groupElement3D().end(); ++it) {
					VId sid = c_femodel.getGroupElements3D(*it).get();
					for (auto it = sid.begin(); it != sid.end(); ++it) {
						Element3D const& elem = c_femodel.getElement3D(*it);
						vector<Id>node_elem = c_femodel.getElement3D(*it).get();
						for (auto itt = node_elem.begin(); itt != node_elem.end(); ++itt){
							sidnodes.insert(*itt);
						}
					}

				}

			}
			return sidnodes;
		}




	}
}