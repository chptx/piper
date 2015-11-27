#ifndef PIPER_MODULESETTING_H
#define PIPER_MODULESETTING_H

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
class PIPERCOMMON_EXPORT ModuleSetting
{
public:

    typedef QQmlPropertyMap ModuleSettingType;

    /** Constructor, set default values.
     */
    ModuleSetting();

    ModuleSettingType const& setting() const { return m_setting; }
    ModuleSettingType & setting() { return m_setting; }

    unsigned int getUInt(std::string const& moduleName, std::string const& settingName);

private:
    ModuleSettingType m_setting; ///< modules settings stored as m_setting["MyModule_myParameter"]
    QString key(std::string const& moduleName, std::string const& settingName);
    QString checkKey(std::string const& moduleName, std::string const& settingName);
    void add(std::string const& moduleName, std::string const& settingName, QVariant value);

};

} // namespace piper

#endif // PIPER_MODULESETTING_H
