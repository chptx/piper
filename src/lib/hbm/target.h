#ifndef PIPER_TARGET_H
#define PIPER_TARGET_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include <string>
#include <list>

#include <tinyxml/tinyxml2.h>

#include <Eigen/Geometry>

#include "hbm/types.h"

namespace piper {
namespace hbm {

class AbstractTarget {
public:

    AbstractTarget() {}

    void setName(std::string const& name) {m_name=name;}
    std::string const& name() const {return m_name;}

    virtual void parseXml(tinyxml2::XMLElement* element);
    virtual void serializeXml(tinyxml2::XMLElement* element) const;

    /// The norm of the current error
//    virtual double errorNorm(HumanBodyModel) const = 0;

    /// factory method to create targets from their type
    static AbstractTarget* createTarget(std::string const& type);

protected:
    std::string m_name;

};

class HBM_EXPORT AnthropometricLengthTarget : public AbstractTarget {
public:
    std::string landmarkA, landmarkB;

    /// @return a string representation of the target type
    static std::string type() {return "AnthropometricLength";}

    double value() const {return m_value;}
    void setValue(double value);

    void parseXml(tinyxml2::XMLElement* element);
    virtual void serializeXml(tinyxml2::XMLElement* element) const;

protected:
    /// the length
    double m_value;
};


/** A list of targets.
 */
class HBM_EXPORT TargetList {
public:
    TargetList() {}

    bool empty() const;

    /// clear all targets
    void clear();
    AbstractTarget& addTarget(std::string type);

    std::list<AnthropometricLengthTarget> anthropometricLength;

    void read(std::string const& filename);
    void write(std::string const& filename) const;
};

} // namespace hbm
} // namespace piper

#endif // PIPER_TARGET_H
