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

#include <QObject>
#include <QString>
#include <QQmlPropertyMap>

namespace piper {

/** Settings for the piper modules.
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

    ModuleParameterType const& parameter() const { return m_parameter; }
    ModuleParameterType & parameter() { return m_parameter; }

    unsigned int getUInt(std::string const& moduleName, std::string const& settingName);

private:
    ModuleParameterType m_parameter; ///< modules parameters stored as m_setting["MyModule_myParameter"]
    QString key(std::string const& moduleName, std::string const& settingName);
    QString checkKey(std::string const& moduleName, std::string const& settingName);
    void add(std::string const& moduleName, std::string const& settingName, QVariant value);

};

} // namespace piper

#endif // PIPER_MODULEPARAMETER_H
