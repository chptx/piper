#include "ModuleParameter.h"

namespace piper {

ModuleParameter::ModuleParameter()
{
    // Physics based interactive positioning module
    add("PhysPosiInter","affineDensity", 0);
    add("PhysPosiInter","voxelSize", 5e-3);

    // Physics based positioning module deformation
    add("PhysPosiDefo","affineDensity", 1000);
    add("PhysPosiDefo","voxelSize", 5e-3);
//    add("PhysPosiDefo","hexahedronSize", 30e-3);
}

unsigned int ModuleParameter::getUInt(std::string const& moduleName, std::string const& parameterName)
{
    QVariant value = m_parameter.value(checkKey(moduleName, parameterName));
    if (!value.canConvert(QMetaType::UInt))
        throw std::runtime_error("ModuleParameter: cannot get parameter as unsigned int module: "+moduleName+" parameter: "+parameterName);
    return value.toUInt();
}

float ModuleParameter::getFloat(std::string const& moduleName, std::string const& parameterName)
{
    QVariant value = m_parameter.value(checkKey(moduleName, parameterName));
    if (!value.canConvert(QMetaType::Float))
        throw std::runtime_error("ModuleParameter: cannot get parameter as float module: "+moduleName+" parameter: "+parameterName);
    return value.toFloat();
}

QString ModuleParameter::key(std::string const& moduleName, std::string const& parameterName)
{
    return QString::fromStdString(moduleName)+"_"+QString::fromStdString(parameterName);
}

QString ModuleParameter::checkKey(std::string const& moduleName, std::string const& parameterName)
{
    QString k = key(moduleName, parameterName);
    if (!m_parameter.contains(k))
        throw std::runtime_error("ModuleParameter: unknown parameter module: "+moduleName+" parameter: "+parameterName);
    return k;
}

void ModuleParameter::add(std::string const& moduleName, std::string const& parameterName, QVariant value)
{
    m_parameter.insert(key(moduleName, parameterName), value);
}

}
