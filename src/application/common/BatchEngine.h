#include <QObject>
#include <QtConcurrent/QtConcurrent>
#include <QFutureWatcher>

namespace piper {

class BatchEngine : public QObject
{
    Q_OBJECT

public:

    /// @return the unique batch engine
    static BatchEngine& instance();

    void run(QString script);

private:
    BatchEngine();

    void pyRun(QString script);

    QFutureWatcher<void> m_batchFutureWatcher;

private slots:
    void end();

};
}
