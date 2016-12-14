#ifndef PIPER_ANTHROPOOCTAVE_H
#define PIPER_ANTHROPOOCTAVE_H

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
#include <QStringList>
#include <QProcess>

namespace piper {

class OctaveProcess;

/** This class integrates the WP2 anthropometry octave scripts into the Piper application.
 *
 * \author Matthieu MEAR \date 2016
 */
class PIPERCOMMON_EXPORT AnthropoOctave : public QObject {
    Q_OBJECT

public:

    /// @returns posture names as understood by the octave script
    //Q_INVOKABLE QStringList postureNames() const;
    Q_INVOKABLE void compute(piper::OctaveProcess* op, QString inputCSFile, QString inputGravityFile, int sourcePosture, int targetPosture, double postureValue, QString outputDir, bool alignOnGravity);

    /** Non blocking version of compute()
     * \sa compute()
     */
    //Q_INVOKABLE void startCompute(QString inputCSFile, QString inputGravityFile, int sourcePosture, int targetPosture, double postureValue, QString outputDir, bool alignOnGravity);

signals:
    /// This signal is emitted when a startCompute() finishes successfully
    //void computeFinished();

private:
    //void setupOctaveProcess(piper::OctaveProcess* op, QString inputCSFile, QString inputGravityFile, int sourcePosture, int targetPosture, double postureValue, QString outputDir, bool alignOnGravity);

private slots:
    //void onScriptFinished(int exitCode, QProcess::ExitStatus exitStatus);


};

}

#endif // PIPER_SPINEPREDICTOR_H
