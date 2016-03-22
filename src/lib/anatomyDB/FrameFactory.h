#ifndef ANATOMYDB_FRAMEFACTORY_H
#define ANATOMYDB_FRAMEFACTORY_H

#include <string>
#include <map>

#include "anatomyDB/types.h"

namespace anatomydb {

class FrameFactory {

public:

    typedef void (*ComputeFrame)(Frame&);

    static FrameFactory &instance();

    void addLandmark(std::string const& name, Coord const& coord);
    Coord const& landmark(std::string const& name) const;

    void registerFrame(std::string const& name, ComputeFrame computeFrame);
    bool isFrameRegistered(std::string const& name);
    void computeFrame(std::string const& name, Frame& frame);

private:
    typedef std::map<std::string, ComputeFrame> ComputeFrameCont;
    typedef std::map<std::string, Coord> LandmarkCont;

    FrameFactory();

    ComputeFrameCont m_computeFrame;
    LandmarkCont m_landmark;

};

}

#endif // ANATOMYDB_FRAMEFACTORY_H
