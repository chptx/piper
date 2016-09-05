#include <QObject>
#include <QString>
#include <QStringList>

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
     * \see OctaveProcess
     */
    Q_INVOKABLE void compute(QString sourcePosture, QString targetPosture, double postureValue);

};

}
