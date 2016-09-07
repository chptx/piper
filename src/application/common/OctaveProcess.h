#ifndef PIPER_OCTAVEPROCESS_H
#define PIPER_OCTAVEPROCESS_H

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
class PIPERCOMMON_EXPORT OctaveProcess : public QProcess
{
public:
        /**
        *    OctaveProcess constructor with no parameters
        */
        OctaveProcess();

        bool matlabCompatibleMode() const {return m_matlabCompatibleMode;}
        void setMatlabCompatibleMode(bool matlabCompatibleMode=true) {m_matlabCompatibleMode = matlabCompatibleMode;}

        bool persist() const {return m_persist;}
        void setPersist(bool persist=true) {m_persist = persist;}

        QString const& scriptPath() const {return m_scriptPath;}
        /// set the path to the \a script to be executed
        void setScriptPath(QString scriptPath);

        QStringList const& scriptArguments() const {return m_scriptArguments;}
        /// set the \a arguments to pass to the script
        void setScriptArguments(QStringList scriptArguments);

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
        bool m_persist;
        QString m_scriptPath;
        QStringList m_scriptArguments;

        /// internal method to setup octave process arguments
        void prepareOctaveProcess();

    };
}

Q_DECLARE_METATYPE(piper::OctaveProcess*)

#endif // PIPER_OCTAVEPROCESS_H
