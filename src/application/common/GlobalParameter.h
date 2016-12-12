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
    void init();
    /// set parameters default values
public slots:



private:
    
   
   

};

} // namespace piper

#endif // PIPER_GLOBALPARAMETER_H
