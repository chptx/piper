#ifndef PIPER_KRIGINGTARGET_H
#define PIPER_KRIGINGTARGET_H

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

namespace piper {

    class OctaveProcess;

    /** This class used to apply Octave script to a set of control point defined in a file.
    *
    * \author Erwan Jolivet \date 2016
    */
    class PIPERCOMMON_EXPORT KrigingTargetGenerator : public QObject {
        Q_OBJECT

    public:

        /** Call the octave script.
        *
        * 1. produce the input files
        * 2. call the script with its required parameters
        * 3. Load target point txt file and associated target control points with 
        *
        * \param op to be used to run the scripts
        * \param ScriptPath input scripth path
        * \param ControlPointSet input name of control point source set defined in metadata
        * \param age input age of the current HBM defined in metadata
        * \param ageTarget target age
        * \param ageUnit unit for age defined in metadata
        * \param inputCPFile input file with coordinates of control point source
        * \param outputCPFile outpuput file with coordinates of control point target
        *
        * \see OctaveProcess
        * \todo better interface without duplicated parameters gravityVector / alignOnGravity
        */
        Q_INVOKABLE void compute(piper::OctaveProcess* op, QString ScriptPath, QString ControlPointSet, double age, double ageTarget, QString ageUnit, QString inputCPFile, QString outputCPFile);

        Q_INVOKABLE void compute(QString ScriptPath, QString ControlPointSet, double age, double ageTarget, QString ageUnit, QString inputCPFile, QString outputCPFile);
    };

}

#endif // PIPER_SPINEPREDICTOR_H
