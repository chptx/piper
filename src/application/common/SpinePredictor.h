#ifndef PIPER_SPINEPREDICTOR_H
#define PIPER_SPINEPREDICTOR_H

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

/** This class integrates the WP2 spine predictor into the Piper application.
 *
 * \author Thomas Lemaire \date 2016
 */
class PIPERCOMMON_EXPORT SpinePredictor : public QObject {
    Q_OBJECT

public:

    /// @returns posture names as understood by the octave script
    Q_INVOKABLE QStringList postureNames() const;

    /** Call the octave script.
     *
     * 1. produce the input files
     * 2. call the script with its required parameters
     * 3. read the targets and add them the current project
     *
     * \param op to be used to run the scripts
     * \param inputCSFile input vertebra coordinate system file
     * \param inputGravityFile input gravity vector file
     * \param sourcePosture index of source posture, starting at 0
     * \param targetPosture index of target posture, starting at 0
     * \param postureValue value in [0,1] to specify a posture in sourcePosture->targetPosture
     * \param latFlexTL lateral flexion of thoraco-lumbar segment
     * \param latFlexC lateral flexion of cervical segment
     * \param alignOnGravity if true, the gravity is the output posture vectical
     *
     * \see OctaveProcess
     * \todo better interface without duplicated parameters gravityVector / alignOnGravity
     */
    void compute(piper::OctaveProcess* op, QString inputCSFile, QString inputGravityFile, int sourcePosture, int targetPosture, double postureValue, double latFlexTL, double latFlexC, QString outputDir, bool alignOnGravity);

    /** Non blocking version of compute()
     * \sa compute()
     */
    Q_INVOKABLE void startCompute(QString inputCSFile, QString inputGravityFile, int sourcePosture, int targetPosture, double postureValue, double latFlexTL, double latFlexC, QString outputDir, bool alignOnGravity);

signals:
    /// This signal is emitted when a startCompute() finishes successfully
    void computeFinished();

private:
    void setupOctaveProcess(piper::OctaveProcess* op, QString inputCSFile, QString inputGravityFile, int sourcePosture, int targetPosture, double postureValue, double latFlexTL, double latFlexC, QString outputDir, bool alignOnGravity);

private slots:
    void onScriptFinished(int exitCode, QProcess::ExitStatus exitStatus);


};

}

#endif // PIPER_SPINEPREDICTOR_H
