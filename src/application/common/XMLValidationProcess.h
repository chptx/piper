#include <QString>
#include <QProcess>

#ifdef WIN32
#	ifdef pipercommon_EXPORTS
#		define PIPERCOMMON_EXPORT __declspec( dllexport )
#	else
#		define PIPERCOMMON_EXPORT __declspec( dllimport )
#	endif
#else
#	define PIPERCOMMON_EXPORT
#endif

namespace piper {

/**
 * @brief The XMLValidationProcess class configure a QProcess ready to check a piper model
 * The validation program aside the piper application is used if found, else the one in the PATH is used.
 * @author Thomas Lemaire @date 2015
 */
class PIPERCOMMON_EXPORT XMLValidationProcess : public QProcess
{
public:
    XMLValidationProcess();
    /// @return the name of the validation program, in case one day we want to choose it from the application
    QString validationProgram() const {return "xmllint";}
    void setInput(QString const& file, QString const& fileDTD);
    bool canBeStarted();
    bool isValid();
};

}
