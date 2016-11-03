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
    /// \returns return a list containing reference codes of an anthropometric database
    QList<QVariant> getDataBaseMemberList(QString dbName);
    //void checkSelection(QList<QString> liste);
    QList<QString> getSelectedDataBaseMemberInAList(QList<QVariant> selectedElementsArray);
    void CreateTargets(QStringList userInputArray);
    void checkIfResultFolderExists(QString folderPath);
    void extractPredictorsFromRegressionFile(QUrl pathToRegressionFile);
    QList<QVariant> getPredictorListFromCSV();
    QString getAbsoluteRegressionPath();
    QString getAbsoluteSamplePath();

signals:
    void testOctaveComputeResultChanged(int result);

private:
    void doCreateTargets(QStringList userInputArray);
    void generateTargetFileFromCsvFile();
    int m_testOctaveComputeResult;

};

}
