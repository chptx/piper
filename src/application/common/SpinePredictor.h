#include <QObject>
#include <QString>
#include <QStringList>

#include "common/OctaveProcess.h"

namespace piper {

/** This class integrates the WP2 spine predictor into the Piper application.
 *
 * \author Thomas Lemaire \date 2016
 */
class SpinePredictor : public QObject {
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
     * \param sourcePosture index of source posture, starting at 0
     * \param targetPosture index of target posture, starting at 0
     * \param postureValue value in [0,1] to specify a posture in sourcePosture->targetPosture
     *
     * \see OctaveProcess
     */
    Q_INVOKABLE void compute(OctaveProcess &op, QString inputCSFile, int sourcePosture, int targetPosture, double postureValue, QString outputDir);

};

}
