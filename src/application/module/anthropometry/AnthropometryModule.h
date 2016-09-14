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
    /// \returns return a list containing reference codes of an anthropometric database
    QList<QVariant> getDataBaseMemberList(int index);
    void checkSelection(QList<QString> liste);
    QList<QString> getSelectedDataBaseMemberInAList(QList<QVariant> selectedElementsArray);
    void generateCsvInputFileFromUserInput(QList<QVariant> userInputArray);


    
    

signals:
    void testOctaveComputeResultChanged(int result);

private:
    int m_testOctaveComputeResult;

};

}
