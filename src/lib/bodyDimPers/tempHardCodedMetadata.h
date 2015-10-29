#ifndef TEMP_HARDCODED_METADATA
#define TEMP_HARDCODED_METADATA

#include <map>
#include <vector>
#include <string>

namespace piper {
namespace BodyDimPers {

    class tempHardCodedMetadata {

    public:
        void mapPtIdsToLandmarks(std::map<std::string, unsigned int>& m_landmarkNameIds);
        void mapPtIdsToEntities(std::map<std::string, std::vector<unsigned int > >& m_entitiesCtrlPtIds);

        std::pair<const std::string, std::vector<unsigned int > >* HEAD;
        std::pair<const std::string, std::vector<unsigned int > >* HEAD_HEIGHT;
        std::pair<const std::string, std::vector<unsigned int > >* TRUNK ;
        std::pair<const std::string, std::vector<unsigned int > >* SPINE ;
        std::pair<const std::string, std::vector<unsigned int > >* NECK ;
        std::pair<const std::string, std::vector<unsigned int > >* THORAX;
        std::pair<const std::string, std::vector<unsigned int > >* WAIST ;
        std::pair<const std::string, std::vector<unsigned int > >* PELVIS ;
        std::pair<const std::string, std::vector<unsigned int > >* SHOULDER_HEIGHT ;
        std::pair<const std::string, std::vector<unsigned int > >* SHOULDER ;
        std::pair<const std::string, std::vector<unsigned int > >* RIGHT_UPPER_LEG ;
        std::pair<const std::string, std::vector<unsigned int > >* LEFT_UPPER_LEG ;
        std::pair<const std::string, std::vector<unsigned int > >* RIGHT_THIGH;
        std::pair<const std::string, std::vector<unsigned int > >* LEFT_THIGH ;
        std::pair<const std::string, std::vector<unsigned int > >* RIGHT_THIGH_CIRCUMFERENCE;
        std::pair<const std::string, std::vector<unsigned int > >* LEFT_THIGH_CIRCUMFERENCE ;
        std::pair<const std::string, std::vector<unsigned int > >* RIGHT_KNEE;
        std::pair<const std::string, std::vector<unsigned int > >* LEFT_KNEE ;
        std::pair<const std::string, std::vector<unsigned int > >* RIGHT_KNEE_HEIGHT ;
        std::pair<const std::string, std::vector<unsigned int > >* LEFT_KNEE_HEIGHT ;
        std::pair<const std::string, std::vector<unsigned int > >* RIGHT_UPPER_LEG_CIRCUMFERENCE ;
        std::pair<const std::string, std::vector<unsigned int > >* LEFT_UPPER_LEG_CIRCUMFERENCE ;
        std::pair<const std::string, std::vector<unsigned int > >* RIGHT_CALF ;
        std::pair<const std::string, std::vector<unsigned int > >* LEFT_CALF ;
        std::pair<const std::string, std::vector<unsigned int > >* RIGHT_ANKLE;
        std::pair<const std::string, std::vector<unsigned int > >* LEFT_ANKLE ;
        std::pair<const std::string, std::vector<unsigned int > >* RIGHT_FOOT ;
        std::pair<const std::string, std::vector<unsigned int > >* LEFT_FOOT ;
        std::pair<const std::string, std::vector<unsigned int > >* RIGHT_ARM ;
        std::pair<const std::string, std::vector<unsigned int > >* LEFT_ARM ;
        std::pair<const std::string, std::vector<unsigned int > >* RIGHT_BICEPS ;
        std::pair<const std::string, std::vector<unsigned int > >* LEFT_BICEPS ;
        std::pair<const std::string, std::vector<unsigned int > >* RIGHT_ELBOW ;
        std::pair<const std::string, std::vector<unsigned int > >* LEFT_ELBOW ;
        std::pair<const std::string, std::vector<unsigned int > >* RIGHT_ARMPIT ;
        std::pair<const std::string, std::vector<unsigned int > >* LEFT_ARMPIT ;
        std::pair<const std::string, std::vector<unsigned int > >* RIGHT_FOREARM ;
        std::pair<const std::string, std::vector<unsigned int > >* LEFT_FOREARM ;
        std::pair<const std::string, std::vector<unsigned int > >* RIGHT_FOREARM_CIRCUMFERENCE ;
        std::pair<const std::string, std::vector<unsigned int > >* LEFT_FOREARM_CIRCUMFERENCE ;
        std::pair<const std::string, std::vector<unsigned int > >* RIGHT_HAND;
        std::pair<const std::string, std::vector<unsigned int > >* LEFT_HAND;
        std::pair<const std::string, std::vector<unsigned int > >* RIGHT_WRIST;
        std::pair<const std::string, std::vector<unsigned int > >* LEFT_WRIST;
        std::pair<const std::string, std::vector<unsigned int > >* SPINE_CENTROIDS;
    };
}
}

#endif