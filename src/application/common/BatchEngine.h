#include <QObject>
#include <QtConcurrent/QtConcurrent>
#include <QFutureWatcher>

#include <SofaQtQuickGUI/Scene.h>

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

/** Utility class to run the piper application in batch mode.
 * This class follows the singleton design pattern
 *
 * @todo check script existance
 * @author Thomas Lemaire @date 2015
 */
class PIPERCOMMON_EXPORT BatchEngine : public QObject
{
    Q_OBJECT

public:

    /// @return the unique batch engine
    static BatchEngine& instance();

    /// Is the application in batch mode ?
    bool isBatchMode() const {return m_isBatchMode;}

    sofa::qtquick::Scene& sofaScene() {return m_sofaScene;}

    /// run the script given in input
    void run(QString script);

private:
    BatchEngine();
    BatchEngine(BatchEngine const&) : QObject() { }
    // BatchEngine& operator=(BatchEngine const&) {} //must return a value

    void pyRun(QString script);

    QFutureWatcher<void> m_batchFutureWatcher;
    bool m_isBatchMode;
    sofa::qtquick::Scene m_sofaScene;

private slots:
    void end();

};
}
