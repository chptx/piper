#include <QString>
#include <QProcess>
#include <QFile>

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
 * @brief The OctaveProcess class configure a QProcess ready to launch the Octave application
 * and that is able to lauch a .m script with the setInput() function. THe output result is writen in the file specified in setOutput() function.
 * @author Matthieu MEAR @date July 2016
 */
    class PIPERCOMMON_EXPORT OctaveProcess : public QProcess {
    public:

        /**
        *    OctaveProcess constructor with no parameters
        */
        OctaveProcess(bool matlabCompatibleMode=true);

        /**
        *    Set the input command to launch octave, + set the input script file of the OctaveProcess
        * \param inputScriptParams, A String containing the path and name of the file to execute + parmeters separated by spaces
        * \returns return true if the inputScript exists, is not empty and have a ".m" extension.
        */
        bool setInput(QString script, QStringList arguments);

        /// \returns return true if the OctaveProcess can be started.
        bool canBeStarted();

        /// @returns octave --version first line
        QString version();

        /** execute the script
         * \throw a std::runtime_error on failure
         */
        void executeScript();

    private:
        bool m_matlabCompatibleMode;

    };
}
