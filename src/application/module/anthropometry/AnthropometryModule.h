#include <QObject>

namespace piper {

class AnthropometryModule : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int testOctaveComputeResult READ testOctaveComputeResult NOTIFY testOctaveComputeResultChanged)

public:
    AnthropometryModule();
    int testOctaveComputeResult() const { return m_testOctaveComputeResult; }

public slots:
    void testOctaveCompute(QString a, QString b);

signals:
    void testOctaveComputeResultChanged(int result);

private:
    int m_testOctaveComputeResult;

};

}
