#ifndef ANATOMYDB_FRAMEFACTORY_H
#define ANATOMYDB_FRAMEFACTORY_H

#ifdef WIN32
#	ifdef anatomyDB_EXPORTS
#		define ANATOMYDB_EXPORT __declspec( dllexport )
#	else
#		define ANATOMYDB_EXPORT __declspec( dllimport )
#	endif
#else
#	define ANATOMYDB_EXPORT
#endif

#include <string>
#include <map>
#include <functional>

#include "anatomyDB/types.h"

namespace anatomydb {

/**
 * The FrameFactory handles anatomical frames computation. It uses the singleton and factory design pattern.
 *
 * \todo template over LandmarkCont ? make it possible to use externally defined LandmarkCont ? to decide with usage...
 * \todo add a "namespace" for compute methods name (for instance bibliography source) to prevent name clashes.
 * \author Thomas Lemaire
 * \date 2016
 * \addtogroup anatomyDB
 */
class ANATOMYDB_EXPORT FrameFactory {

public:

    typedef std::map<std::string, Vector3> LandmarkCont;

    /// function signature a ComputeFrame function must follow
    typedef std::function<void (Frame&, LandmarkCont const&)> ComputeFrame;
//    typedef void (*ComputeFrame)(Frame&);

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

    FrameFactory();
    FrameFactory(FrameFactory const&) { }

    ComputeFrameCont m_computeFrame;
    LandmarkCont m_landmark;

};

#define REGISTER_FRAME(name, function) bool register_##name = FrameFactory::instance().registerFrame(#name, function)

}

#endif // ANATOMYDB_FRAMEFACTORY_H
