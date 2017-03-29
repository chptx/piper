#ifndef PIPER_MODULEPARAMETER_H
#define PIPER_MODULEPARAMETER_H

#ifdef WIN32
#	ifdef pipercommon_EXPORTS
#		define PIPERCOMMON_EXPORT __declspec( dllexport )
#	else
#		define PIPERCOMMON_EXPORT __declspec( dllimport )
#	endif
#else
#	define PIPERCOMMON_EXPORT
#endif

#include <list>

#include <QObject>
#include <QString>
#include <QQmlPropertyMap>

#include <tinyxml/tinyxml2.h>


namespace piper {

    const std::string PARAM_MODULE_KRIG = "Kriging";
    const std::string PARAM_KRIG_NUGGET_DEFAULT = "defaultNugget"; // nugget to apply when no nugget is chosen
    const std::string PARAM_KRIG_NUGGET_BONETOSKINWEIGHT = "nuggetBoneWeight"; // defines how nugget is distributed among skin and nodes - 0 - 1, 0.5 = equal treatment

    // kriging in a box parameters - see KrigingPiperInterface::applyDeformationInABox
    const std::string PARAM_KRIG_SPLIT_THRESHOLD_CP = "splitThresholdCP";
    const std::string PARAM_KRIG_SPLIT_THRESHOLD_AP = "splitThresholdAP";
    const std::string PARAM_KRIG_SPLIT_OVERLAP = "splitBoxOverlap";
    // parameters for decimation by comparison of average displacement of neighboring points within a given radius 
    const std::string PARAM_KRIG_DEC_RADIUS = "decimationRadius";
    const std::string PARAM_KRIG_DEC_DEVIATION = "decimationDeviation";

/** Parameters for the piper modules.
 *
 * \todo: serialization to project xml file
 * \todo: add help text for each parameter to be displayed in the GUI
 *
 * @author Thomas Lemaire @date 2015
 */
class PIPERCOMMON_EXPORT ModuleParameter
{
public:

    typedef QQmlPropertyMap ModuleParameterType;

    /** Constructor, set default values.
     */
    ModuleParameter();

    /// set parameters default values
    void setDefault();

    ModuleParameterType const& parameter() const { return m_parameter; }
    ModuleParameterType & parameter() { return m_parameter; }

    bool getBool(std::string const& moduleName, std::string const& parameterName);
    unsigned int getUInt(std::string const& moduleName, std::string const& parameterName);
    std::list<unsigned int> getListUInt(std::string const& moduleName, std::string const& parameterName);
    double getDouble(std::string const& moduleName, std::string const& parameterName);


    template<typename T>
    void set(std::string const& moduleName, std::string const& parameterName, T value)
    {
        QVariant valueVariant(value);
        QString key = checkKey(moduleName, parameterName);
        if (!valueVariant.convert(m_parameter[key].type()))
            throw std::runtime_error("ModuleParameter: invalid parameter type module: "+moduleName+" parameter: "+parameterName);
        m_parameter.insert(key, valueVariant);
    }

    /** Parse moduleParameters from \a xmlDocument
     */
    void parseXml(const tinyxml2::XMLElement* parentElement);
    /** Serialize targetList to \a xmlElement
     */
    void serializeXml(tinyxml2::XMLElement* parentElement) const;

private:
    ModuleParameterType m_parameter; ///< modules parameters stored as m_parameter["MyModule_myParameter"]
    QString key(std::string const& moduleName, std::string const& parameterName);
    QString checkKey(std::string const& moduleName, std::string const& parameterName);
    void init(std::string const& moduleName, std::string const& parameterName, QVariant value);


};

} // namespace piper

#endif // PIPER_MODULEPARAMETER_H
