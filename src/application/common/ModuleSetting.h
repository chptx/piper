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
        QVariant value = m_setting.value(checkKey(moduleName, settingName));
        if (!value.canConvert(QMetaType::UInt))
            throw std::runtime_error("ModuleSetting: cannot get setting as unsigned int module: "+moduleName+" setting: "+settingName);
        return value.toUInt();
    }

private:
    ModuleSettingType m_setting; ///< modules settings stored as m_setting["myModule_mySetting"]
    QString key(std::string const& moduleName, std::string const& settingName);
    QString checkKey(std::string const& moduleName, std::string const& settingName);
    void add(std::string const& moduleName, std::string const& settingName, QVariant value);

};

} // namespace piper

#endif // PIPER_MODULESETTING_H
