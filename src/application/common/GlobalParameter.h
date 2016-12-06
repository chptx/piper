#ifndef PIPER_GLOBALPARAMETER_H
#define PIPER_GLOBALPARAMETER_H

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

#include <tinyxml/tinyxml2.h>

namespace piper 
{
    class PIPERCOMMON_EXPORT GlobalParameter : public QObject
{
    Q_OBJECT
public:

    /** Constructor, set default values.
     */
    GlobalParameter();
    Q_INVOKABLE void init();
    /// set parameters default values
    //void init();
public slots:


    /*
    GlobalParameterType const& parameter() const { return m_parameter; }
    GlobalParameterType & parameter() { return m_parameter; }

    bool getBool(std::string const& moduleName, std::string const& parameterName);
    unsigned int getUInt(std::string const& moduleName, std::string const& parameterName);
    double getDouble(std::string const& moduleName, std::string const& parameterName);

    template<typename T>
    void set(std::string const& moduleName, std::string const& parameterName, T value)
    {
        QVariant valueVariant(value);
        QString key = checkKey(moduleName, parameterName);
        if (!valueVariant.convert(m_parameter[key].type()))
            throw std::runtime_error("GlobalParameter: invalid parameter type module: "+moduleName+" parameter: "+parameterName);
        m_parameter.insert(key, valueVariant);
    }


    void parseXml(const tinyxml2::XMLElement* parentElement);

    void serializeXml(tinyxml2::XMLElement* parentElement) const;

private:
    
    GlobalParameterType m_parameter; ///< modules parameters stored as m_parameter["MyModule_myParameter"]
    QString key(std::string const& moduleName, std::string const& parameterName);
    QString checkKey(std::string const& moduleName, std::string const& parameterName);
    void init(std::string const& moduleName, std::string const& parameterName, QVariant value);
   

    */
};

} // namespace piper

#endif // PIPER_GLOBALPARAMETER_H
