#include "ModuleSetting.h"

namespace piper {

ModuleSetting::ModuleSetting()
{
    m_setting.insert("PhysPosi_affine_density", 600);
}

QString ModuleSetting::getKey(std::string const& moduleName, std::string const& settingName)
{
    QString key = QString::fromStdString(moduleName)+"_"+QString::fromStdString(settingName);
    if (!m_setting.contains(key))
        throw std::runtime_error("ModuleSetting: unknown setting module: "+moduleName+" setting: "+settingName);
    return key;
}

}
