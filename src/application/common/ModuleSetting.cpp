#include "ModuleSetting.h"

namespace piper {

ModuleSetting::ModuleSetting()
{
    add("PhysPosiInt","affineDensity", 600);
}

unsigned int ModuleSetting::getUInt(std::string const& moduleName, std::string const& settingName)
{
    QVariant value = m_setting.value(checkKey(moduleName, settingName));
    if (!value.canConvert(QMetaType::UInt))
        throw std::runtime_error("ModuleSetting: cannot get setting as unsigned int module: "+moduleName+" setting: "+settingName);
    return value.toUInt();
}

QString ModuleSetting::key(std::string const& moduleName, std::string const& settingName)
{
    return QString::fromStdString(moduleName)+"_"+QString::fromStdString(settingName);
}

QString ModuleSetting::checkKey(std::string const& moduleName, std::string const& settingName)
{
    QString k = key(moduleName, settingName);
    if (!m_setting.contains(k))
        throw std::runtime_error("ModuleSetting: unknown setting module: "+moduleName+" setting: "+settingName);
    return k;
}

void ModuleSetting::add(std::string const& moduleName, std::string const& settingName, QVariant value)
{
    m_setting.insert(key(moduleName, settingName), value);
}

}
