#ifndef PIPER_CHILDSCALING_H
#define PIPER_CHILDSCALING_H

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

    /** This class used to apply Octave script to define target control point
    *
    * \author Erwan Jolivet \date 2016
    */
    class PIPERCOMMON_EXPORT ChildScaling : public QObject {
        Q_OBJECT

    public:

        /** Call the octave script.
        *
        * 1. produce the input files
        * 2. call the script with its required parameters
        * 3. Load target point txt file and associated target control points with source control points
        *
        * \param op to be used to run the scripts
        * \param age input age of the current HBM defined in metadata
        * \param targetfile target file
        * \param inputCPFile input file with coordinates of control point source
        * \param outputCPFile outpuput file with coordinates of control point target
        *
        * \returns False if the script did not finish succesfully, true otherwise
        * \see OctaveProcess
        * \todo better interface without duplicated parameters gravityVector / alignOnGravity
        */
        Q_INVOKABLE bool compute(piper::OctaveProcess* op, double age, double targetAge, QString targetfile, QString inputCPFile, QString outputCPFile);

        Q_INVOKABLE bool compute(double age, double targetAge, QString targetfile, QString inputCPFile, QString outputCPFile);
    };

}

#endif // PIPER_SPINEPREDICTOR_H
