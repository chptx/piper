#ifndef PIPER_TARGET_H
#define PIPER_TARGET_H

#ifdef WIN32
#	ifdef pipercommon_EXPORTS
#		define PIPERCOMMON_EXPORT __declspec( dllexport )
#	else
#		define PIPERCOMMON_EXPORT __declspec( dllimport )
#	endif
#else
#	define PIPERCOMMON_EXPORT
#endif

#include <string>
#include <map>

#include <tinyxml/tinyxml2.h>

#include <Eigen/Geometry>

#include "hbm/types.h"

namespace piper {

class AbstractTarget {
public:

    AbstractTarget() {}
    AbstractTarget(std::string const& name);

    std::string const& name() const {return m_name;}

    virtual void parseXml(tinyxml2::XMLElement* element) = 0;
//    virtual void serializeXml(tinyxml2::XMLElement* element) const = 0;

    /// The norm of the current error
//    virtual double errorNorm() const = 0;

    /// factory method to create targets from their type
    static AbstractTarget* createTarget(std::string const& type);

protected:
    std::string m_name;

};

/** Orientation of frameB in frameA represented by a quaternion.
 */
class PIPERCOMMON_EXPORT FrameOrientationTarget : public AbstractTarget {
public:
    hbm::Id frameA, frameB;

    FrameOrientationTarget() {}
    FrameOrientationTarget(std::string const& name) : AbstractTarget(name) {}

    Eigen::Quaterniond const& value() const {return m_value;}
    void setValue(Eigen::Quaterniond const& value) {m_value = value;}

    void parseXml(tinyxml2::XMLElement* element);
//    void serializeXml(tinyxml2::XMLElement* element) const;

protected:
    Eigen::Quaterniond m_value;
};

/** A list of targets.
 */
class PIPERCOMMON_EXPORT TargetList {
public:
    TargetList() {}

    bool empty() const;

    /// clear all targets
    void clear();

    std::map<std::string, FrameOrientationTarget> frameOrientation;
    FrameOrientationTarget& addFrameOrientation(std::string const& name);

    AbstractTarget& addTarget(std::string const& type, const std::string &name);

    void read(std::string const& filename);
//    void write(std::string filename);
};

} // namespace piper

#endif // PIPER_TARGET_H
