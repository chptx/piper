#include "Group.h"

#include "FEModel.h"

#include <iostream>

using namespace std;
namespace piper { 
	namespace hbm {

		GroupNode::GroupNode(): Group() {}

		GroupNode::GroupNode(tinyxml2::XMLElement* element): Group( element) {}

		GroupNode::GroupNode(const Id& nid): Group( nid) {};

		GroupElements1D::GroupElements1D(): Group() {}

		GroupElements1D::GroupElements1D(tinyxml2::XMLElement* element): Group( element) {}

		GroupElements1D::GroupElements1D(const Id& nid): Group( nid) {};

		GroupElements2D::GroupElements2D(): Group() {}

		GroupElements2D::GroupElements2D(tinyxml2::XMLElement* element): Group( element) {}

		GroupElements2D::GroupElements2D(const Id& nid): Group( nid) {};	
		
		GroupElements3D::GroupElements3D(): Group() {}

		GroupElements3D::GroupElements3D(tinyxml2::XMLElement* element): Group( element) {}

		GroupElements3D::GroupElements3D(const Id& nid): Group( nid) {};	

        GroupGroups::GroupGroups() : Group() {}

        GroupGroups::GroupGroups(tinyxml2::XMLElement* element) : Group(element) {}

        GroupGroups::GroupGroups(const Id& nid) : Group(nid) {};



	}
}
