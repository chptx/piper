#include <QObject>

#include "kriging/KrigingPiperInterface.h"
#include <vtkPolyData.h>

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


class AnthroChildScaling : public QObject
{
    Q_OBJECT


public:
    AnthroChildScaling();
    ~AnthroChildScaling();

    Q_INVOKABLE double getModelAge() const;
    Q_INVOKABLE QStringList getListControlpointset() const;
    Q_INVOKABLE void setListControlpointset(QString const& setname);
    Q_INVOKABLE void generatePreview(double const& targetage);
    Q_INVOKABLE void init();
    Q_INVOKABLE void krige();
    Q_INVOKABLE void setResultinHistory(QString const& historyName);


private:
    KrigingPiperInterface m_kriging;
    VCoord coord_source, coord_target;
    VId id_source;
    std::string m_setname;
    std::map<std::string, vtkSmartPointer<vtkPolyData>> m_preview;
    Nodes preview_source, preview_target, hbm_nodes;
    bool previewDone;
    double m_targetage;

    void doInit();
    void doLoadTargetPoint(std::string const& filename, std::string const& name);
    void initPreview();
    void updatePreview();
    void doKrige();
    void doSetResultinHistory(std::string const& historyName);

signals:
    void deformed();

};

}