#ifndef ANATOMYDB_FRAMEFACTORY_H
#define ANATOMYDB_FRAMEFACTORY_H

#include <string>
#include <map>

#include "anatomyDB/types.h"

namespace anatomydb {

/**
 * The FrameFactory handles anatomical frames computation. It uses the singleton and factory design pattern.
 * @author Thomas Lemaire
 * @date 2016
 * \addtogroup anatomyDB
 */
class FrameFactory {

public:

    /// function signature a ComputeFrame function must follow
    typedef void (*ComputeFrame)(Frame&);

    static FrameFactory &instance();

    void addLandmark(std::string const& name, Vector3 const& coord);
    Vector3 const& landmark(std::string const& name) const;

    /// register the function \a computeFrame to compute frame \a name
    bool registerFrame(std::string const& name, ComputeFrame computeFrame);
    bool isFrameRegistered(std::string const& name);
    /// compute the frame \a name, store the result in \a frame
    void computeFrame(std::string const& name, Frame& frame);

private:
    typedef std::map<std::string, ComputeFrame> ComputeFrameCont;
    typedef std::map<std::string, Vector3> LandmarkCont;

    FrameFactory();
    FrameFactory(FrameFactory const&) { }

    ComputeFrameCont m_computeFrame;
    LandmarkCont m_landmark;

};

#define REGISTER_FRAME(name) bool register_##name = FrameFactory::instance().registerFrame(#name, name)

}

#endif // ANATOMYDB_FRAMEFACTORY_H
