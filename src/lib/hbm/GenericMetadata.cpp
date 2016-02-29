#include "GenericMetadata.h"

#include <vector>


#include "xmlTools.h"
#include "FEModel.h"

namespace piper {
namespace hbm {

GenericMetadata::GenericMetadata() : BaseMetadataGroup()
{}

GenericMetadata::GenericMetadata(std::string const& name) : BaseMetadataGroup(name)
{}

GenericMetadata::GenericMetadata(tinyxml2::XMLElement* element)
{
    BaseMetadataGroup::parseXml(element);
}

}
}


