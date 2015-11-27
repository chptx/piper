#include "ModuleParameter.h"

namespace piper {

ModuleParameter::ModuleParameter()
{
    add("PhysPosiInter","affineDensity", 600);
}

unsigned int ModuleParameter::getUInt(std::string const& moduleName, std::string const& settingName)
{
    QVariant value = m_parameter.value(checkKey(moduleName, settingName));
    if (!value.canConvert(QMetaType::UInt))
        throw std::runtime_error("ModuleSetting: cannot get setting as unsigned int module: "+moduleName+" setting: "+settingName);
    return value.toUInt();
}

QString ModuleParameter::key(std::string const& moduleName, std::string const& settingName)
{
    return QString::fromStdString(moduleName)+"_"+QString::fromStdString(settingName);
}

QString ModuleParameter::checkKey(std::string const& moduleName, std::string const& settingName)
{
    QString k = key(moduleName, settingName);
    if (!m_parameter.contains(k))
        throw std::runtime_error("ModuleSetting: unknown setting module: "+moduleName+" setting: "+settingName);
    return k;
}

void ModuleParameter::add(std::string const& moduleName, std::string const& settingName, QVariant value)
{
    m_parameter.insert(key(moduleName, settingName), value);
}

}
