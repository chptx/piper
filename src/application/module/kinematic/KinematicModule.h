#include <QObject>

namespace piper {

class KinematicModule : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int testOctaveComputeResult READ testOctaveComputeResult NOTIFY testOctaveComputeResultChanged)

public:
	KinematicModule();
    int testOctaveComputeResult() const { return m_testOctaveComputeResult; }

public slots:
void InverseKinematicOctaveCompute();
void DirectKinematicOctaveCompute();
void OctaveCompute(QString octaveScriptFileText, QUrl inputScriptPath);

signals:
    void testOctaveComputeResultChanged(int result);

private:
    int m_testOctaveComputeResult;

};

}
