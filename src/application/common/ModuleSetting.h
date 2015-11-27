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


    unsigned int getUInt(std::string const& moduleName, std::string const& settingName)
    {
        QString key = getKey(moduleName, settingName);
        return m_setting.value(key).toUInt();
    }


private:
    ModuleSettingType m_setting; ///< modules settings stored as m_setting["myModule_mySetting"]
    QString getKey(std::string const& moduleName, std::string const& settingName);

};

} // namespace piper

#endif // PIPER_MODULESETTING_H
