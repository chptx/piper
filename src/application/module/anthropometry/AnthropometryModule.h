#include <QObject>

#include "kriging/KrigingPiperInterface.h"
#include "common/KrigingDisplay.h"
#include <vtkPolyData.h>

namespace piper {
    namespace anthropoPersonalizing {
        class BodySectionPersonalizing;
    }

    class AnthropometryModule : public QObject
    {
        Q_OBJECT
        Q_PROPERTY(int testOctaveComputeResult READ testOctaveComputeResult NOTIFY testOctaveComputeResultChanged)
        Q_PROPERTY(bool isAnthropoModelLoaded READ isAnthropoModelDefined NOTIFY anthropoModelChanged)

    public:
        AnthropometryModule();
    ~AnthropometryModule();
        int testOctaveComputeResult() const { return m_testOctaveComputeResult; }

        Q_INVOKABLE void loadAnthropoModel(QUrl filename);
        Q_INVOKABLE bool isAnthropoModelDefined() const;
        Q_INVOKABLE void generatePreview();
        Q_INVOKABLE void init();
        Q_INVOKABLE void krige();
        Q_INVOKABLE void setResultinHistory(QString const& historyName);
        // loads the targets from the current piper target list, i.e. converts them to actual target control points positions
        Q_INVOKABLE void loadTargets();
        // returns true if targets from the current target list has been loaded
        bool isTargetLoaded();
        Q_INVOKABLE bool isPreviewDone() { return this->previewDone; }

        public slots:
        /// \returns return a list containing reference codes of an anthropometric database
        QVariantList getDataBaseMemberList(QString dbName);
        //void checkSelection(QList<QString> liste);
        QList<QString> getSelectedDataBaseMemberInAList(QList<QVariant> selectedElementsArray);
        QVariantList getDataBaseMemberListOfList();
        void CreateTargets(QStringList userInputArray);
        void checkIfResultFolderExists();
        void extractPredictorsFromRegressionFile(QUrl pathToRegressionFile);
        QList<QVariant> getPredictorListFromCSV();
        QString getAbsoluteScriptPath();
        QString getAbsoluteDatabasePath();
        QString getAbsolutePathFromFile(QString filePath);
        void getNumberOfSubject();
        QString returnFolderPathFromFilePath(QString filePath);
        QString returnBaseNameWithoutExtension(QString basenameWithExtension);
    signals:
        void testOctaveComputeResultChanged(int result);
        void deformed();
        void anthropoModelChanged();
        void previewModelChanged();
        void targetsUpdated();

    private:
        void doCreateTargets(QStringList userInputArray);
        void updateTarget();
        void generateTargetFileFromCsvFile();
        int m_testOctaveComputeResult;
        bool m_targetsLoaded = false;
        // sets signals to be emitted after the next Context::operationFinished
        void setOperationSignals(bool anthropoModelChanged, bool previewModelChanged, bool targetsUpdated, bool modelDeformed);

    anthropoPersonalizing::BodySectionPersonalizing* m_bodypersonalizer;


        anthropometricmodel::AnthropoModel& m_anthropomodel;
        Nodes hbm_nodes;
        bool previewDone;


        void doInit();
        void doKrige();
        void doLoadAnthropoModel(std::string const& filename);
        void doSetResultinHistory(std::string const& historyName);
        void validateXml(std::string const& file);
        void doGeneratePreview();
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
        Q_INVOKABLE void generatePreview();
        Q_INVOKABLE void init();
        Q_INVOKABLE void krige();
        Q_INVOKABLE void setResultinHistory(QString const& historyName);
        Q_INVOKABLE void displayControlPointsSource(QString const& setname, bool const& truefalse, bool refreshDisplay);
        Q_INVOKABLE void displayControlPointsTarget(QString const& setname, bool const& truefalse, bool refreshDisplay);
        Q_INVOKABLE void displayPreview(bool const& truefalse, bool refreshDisplay);
        Q_INVOKABLE void setTargetAge(double targetage);

    private:
        KrigingPiperInterface m_kriging;
        kriging::KrigingDisplay m_krigingdisplay;
        VCoord coord_source, coord_target;
        VId id_source;
        std::string m_setname;
        std::map<std::string, vtkSmartPointer<vtkPolyData>> m_preview;
        Nodes preview_source, preview_target, hbm_nodes;
        bool previewDone;
        double m_targetage;

        void doInit();
        void doLoadTargetPoint(std::string const& filename, std::string const& name);
        void doKrige();
        void doSetResultinHistory(std::string const& historyName);

    signals:
        void deformed();
        void previewModelChanged();
        void initialized();

    };

}