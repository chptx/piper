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
 * @brief The OctaveProcessAndScriptLauncher class configure a QProcess ready to launch the Octave application
 * and that is able to lauch a .m script with the setInput() function. THe output result is writen in the file specified in setOutput() function.
 * @author Thomas Lemaire @date 2015
 */
    class PIPERCOMMON_EXPORT OctaveProcessAndScriptLauncher : public QProcess
{
public:
    OctaveProcessAndScriptLauncher();
    /// @return the name of the validation program, in case one day we want to choose it from the application
    QString validationProgram() const {return "octave.exe";}
    void setInput(QString const& path, QString const& fileDTD);
    void setOutput(QString const& path, QString const& fileName);
    bool canBeStarted();
    bool isValid();
};

}
