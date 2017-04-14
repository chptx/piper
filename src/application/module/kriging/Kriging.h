#ifndef _PIPER_KRIGING_H
#define _PIPER_KRIGING_H

#include "hbm/HumanBodyModel.h"
#include "common/KrigingDisplay.h"
#include "kriging/IntermediateTargetsInterface.h"

#include <QtCore>

namespace piper {
namespace kriging {

    struct ModeItem {
        ModeItem(QString const& name, int const& n) : m_name(name), m_nb(n){}
        QString m_name;
        int m_nb;
    };

    class ModelTableSimple : public QAbstractListModel
    {
        Q_OBJECT
    public:
        ModelTableSimple(QObject *parent = 0) : QAbstractListModel(parent) {}
        ModelTableSimple(std::map<std::string, int> const& listnames, QObject *parent = 0);
        //implement abstract method of QAbstractTableModel
        QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;
        Q_INVOKABLE QString const get(int index) const { return items.at(index)->m_name; }
        Q_INVOKABLE QVariant const get(QString const& value) const;
        int rowCount(const QModelIndex &parent) const;
        int columnCount(const QModelIndex &parent) const;
        QHash<int, QByteArray> roleNames() const;
        enum Roles {
            NameRole = Qt::UserRole + 1,
            NbRole,
        };
        bool setData(const QModelIndex &index, const QVariant &value, int role);
        Q_INVOKABLE bool setData(int row, int column, const QVariant value)
        {
            int role = Qt::UserRole + 1 + column;
            return setData(index(row, 0), value, role);
        }
        Qt::ItemFlags flags(const QModelIndex &index) const;


        void construct(std::map<std::string, int> const& listnames);

        void clear();
        //private:
        QList<ModeItem*> items;
    };

    struct ModeItemTarget {
        ModeItemTarget(QString const& name, int const& n) : m_name(name), m_nb(n) {}
        ModeItemTarget(QString const& name, int const& n, QString const& nameassoc) : m_name(name), m_nb(n), m_assoc(nameassoc) {}
        QString m_name;
        int m_nb;
        QString m_assoc;
    };

    class ModelTableTarget : public QAbstractListModel
    {
        Q_OBJECT
    public:
        ModelTableTarget(QObject *parent = 0) : QAbstractListModel(parent) {}
        ModelTableTarget(std::map<std::string, int> const& listnames, std::map<std::string, std::string> const& list_assoc, QObject *parent = 0);
        //implement abstract method of QAbstractTableModel
        QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;
        Q_INVOKABLE QString const get(int index) const { return items.at(index)->m_name; }
        Q_INVOKABLE QVariant const get(QString const& value) const;
        Q_INVOKABLE QString const getSource(int index) const;
        int rowCount(const QModelIndex &parent) const;
        int columnCount(const QModelIndex &parent) const;
        QHash<int, QByteArray> roleNames() const;
        enum Roles {
            NameRole = Qt::UserRole + 1,
            NbRole,
            AssocRole,
        };
        bool setData(const QModelIndex &index, const QVariant &value, int role);
        Q_INVOKABLE bool setData(int row, int column, const QVariant value)
        {
            int role = Qt::UserRole + 1 + column;
            return setData(index(row, 0), value, role);
        }
        Qt::ItemFlags flags(const QModelIndex &index) const;


        void construct(std::map<std::string, int> const& listnames, std::map<std::string, std::string> const& list_assoc);

        void clear();
        //private:
        QList<ModeItemTarget*> items;
    };

    /// <summary>
    /// GUI interface for transformation by kriging
    /// </summary>
    /// <author>
    /// Thomas Dupeux, Tomas Janak
    /// </author>
    /// <seealso cref="QObject" />
    class Kriging : public QObject
    {
        Q_OBJECT
            Q_PROPERTY(QString currentControlPoints READ currentControlPoints NOTIFY currentControlPointsSourceChanged)
            Q_PROPERTY(QStringList availableControlPoints READ availableControlPoints NOTIFY availableControlPointsChanged)
            Q_PROPERTY(ModelTableSimple* controlPointsSource READ controlPointsSource NOTIFY controlPointsSourceChanged)

            Q_PROPERTY(QStringList currentListSourcePoints READ currentListSourcePoints NOTIFY currentListSourcePointsChanged)

            Q_PROPERTY(QString currentTargetPoints READ currentTargetPoints NOTIFY currentTargetPointsChanged)
            Q_PROPERTY(QStringList availableTargetPoints READ availableTargetPoints NOTIFY availableTargetPointsChanged)
            Q_PROPERTY(ModelTableTarget* targetPoints READ targetPoints NOTIFY targetPointsChanged)


            Q_PROPERTY(bool useGeodesicSkin READ useGeodesicSkin WRITE setUseGeodesicSkin NOTIFY useGeodesicSkinChanged)
            Q_PROPERTY(double nuggetBoneWeight READ nuggetBoneWeight WRITE setNuggetBoneWeight NOTIFY nuggetBoneWeightChanged)
            Q_PROPERTY(double nuggetScale READ nuggetScale WRITE setNuggetScale NOTIFY nuggetScaleChanged)
            Q_PROPERTY(bool useDefaultNugget READ useDefaultNugget WRITE setUseDefaultNugget NOTIFY useDefaultNuggetChanged)
            Q_PROPERTY(double decimationRadius READ decimationRadius WRITE setDecimationRadius NOTIFY decimationRadiusChanged)
            Q_PROPERTY(double decimationDeviation READ decimationDeviation WRITE setDecimationDeviation NOTIFY decimationDeviationChanged)

    public:
        Kriging();
        ~Kriging();

        // just for testing - remove if I forgot about it
        Q_INVOKABLE void computeGeodesicSelectedPoint();
        Q_INVOKABLE void computeAllGeodesicShowSelected();
        std::map<std::string, std::shared_ptr<Eigen::MatrixXd>> computedGeodesics;

        Q_INVOKABLE void generatePreview();
        /// <summary>
        /// Performs kriging transformation of the HBM.
        /// </summary>
        /// <param name="useKrigingWIntermediates">If set to <c>true</c>, intermediate targets (bones and skin) will be used for kriging,
        /// i.e. first skin and bones will be transformed separately and then used as a target to do transform the entire mesh.</param>
        Q_INVOKABLE void krige(bool useKrigingWIntermediates);
        Q_INVOKABLE void loadCtrlPtSrc(QUrl filename, QString const& name);
        Q_INVOKABLE void loadTargetPoint(QUrl filename, QString const& name);
        Q_INVOKABLE void loadCtrlPtNugget(QUrl filename);
        Q_INVOKABLE void setResultinHistory(QString const& historyName);

        Q_INVOKABLE QString currentControlPoints() const;
        Q_INVOKABLE QStringList availableControlPoints() const;
        Q_INVOKABLE ModelTableSimple* controlPointsSource() const;
        Q_INVOKABLE void addControlPointsSource(QString const& name);
        Q_INVOKABLE void removeControlPointsSource(QString const& name);
        Q_INVOKABLE void setCurrentControlPointSource(QString const& name);

        Q_INVOKABLE QStringList currentListSourcePoints() const;

        Q_INVOKABLE QString currentTargetPoints() const;
        Q_INVOKABLE QStringList availableTargetPoints() const;
        Q_INVOKABLE ModelTableTarget* targetPoints() const;
        Q_INVOKABLE void addTargetPoints(QString const& name);
        Q_INVOKABLE void removeTargetPoints(QString const& name);
        Q_INVOKABLE void setCurrentTargetPoints(QString const& name);

        Q_INVOKABLE QString getValidControlPointSetName() const;
        Q_INVOKABLE QString getValidTargetPointName() const;

        Q_INVOKABLE void setAssoSourceTarget(QString const& target, QString const& source);
        Q_INVOKABLE void removeAssoSourceTarget(QString const& target);

        //Q_INVOKABLE void InitModuleDisplayWithEmptyModel();
        Q_INVOKABLE void InitModuleData(QString const& initdata = "none");
        Q_INVOKABLE void generateTargetPoints(QUrl  scriptpath);
        void doGenerateTargetPoints(std::string const& scriptpath);

        /// <summary>
        /// Sets whether bones or skin or both should be used as itermediate targets. Relevant only when "kriging with intermediate targets" is used.
        /// </summary>
        /// <param name="useSkin">If set to <c>true</c>, skin will be used as an intermediate target. If set to <c>false</c> and
        /// useBones is also set to <c>false</c>, both will be used as a target, i.e. the option will be ignored, 
        /// since at least something has to be used as a target. If useKrigingWIntermediates is <c>false</c>, this option is ignored.</param>
        /// <param name="useBones">If set to <c>true</c>, bones will be used as a target for smart kriging. If set to <c>false</c> and
        /// useSkin is also set to <c>false</c>, both will be used as a target, i.e. the option will be ignored, 
        /// since at least something has to be used as a target. If useKrigingWIntermediates is <c>false</c>, this option is ignored.</param>
        Q_INVOKABLE void setIntermediateKrigingTarget(bool useSkin, bool useBones);
        // visualizes nuggets on the preview meshes. the meshes must be created before calling this, otherwise it will have no effect
        Q_INVOKABLE void visualizeNuggetsInterm(bool skin, bool bones);
        Q_INVOKABLE void visualizeNuggetsOffInterm(bool skin, bool bones);
        Q_INVOKABLE void visualizeCtrlPointsInterm(bool skin, bool bones);
        Q_INVOKABLE void visualizeCtrlPointsOffInterm(bool skin, bool bones);
        Q_INVOKABLE void toggleSkinPreview(bool visible);
        Q_INVOKABLE void toggleBonePreview(bool visible);
        Q_INVOKABLE void setUseGeodesicSkin(bool geoSkin);
        Q_INVOKABLE void setDecimationRadius(double radius);
        Q_INVOKABLE void setDecimationDeviation(double deviation);
        Q_INVOKABLE void setNuggetScale(double scale);
        Q_INVOKABLE void setUseDefaultNugget(bool useDefault);
        Q_INVOKABLE void computeIntermNuggets();
        Q_INVOKABLE void decimateCtrlPoints();
        Q_INVOKABLE void setNuggetBoneWeight(const double &weight);

        //Q_INVOKABLE void generateChidScalingTargetPoints();
        //void doGenerateChidScalingTargetPoints();

        void updateDisplay();
        
        /// <summary>
        /// Returns the IntermediateTargetsInterface that is responsible of all kriging transformations.
        /// </summary>
        /// <returns>Reference to the interface.</returns>
        std::shared_ptr<IntermediateTargetsInterface> getKrigingInterface() { return m_kriging; }

        void doLoadCtrlPtSrc(std::string const& filename, std::string const& name);
        void doLoadTargetPoint(std::string const& filename, std::string const& name);
        void setOperationSignals(bool initModuleGUI);


    public slots:
        void updateTargets();
        void updateModuleParameters();
        void reset();
        bool useGeodesicSkin();
        double nuggetBoneWeight();
        double decimationRadius();
        double decimationDeviation();
        double nuggetScale();
        bool useDefaultNugget();
        // invalidates the anthropoModel's kriging interface, should be called if target is changed in some way (anthropoModel is not a Qobject so it can't have the slot itself)
        void resetKrigingTargets();
        // resets the kriging interface including the source control points, calls resetKrigingInterface in the end
        void resetKrigingSources();

    signals:
                        
        // this signal must always be emitteded right before any kriging transformation by the interface (getKrigingInterface) is done. 
        // you can use this to hook up functions that update control points etc. from outside of the Kriging class if needed.
        void willPerformKriging();
        void deformed();

        void availableControlPointsChanged();
        void controlPointsSourceChanged();
        void currentControlPointsSourceChanged();

        void currentListSourcePointsChanged();
        
        void availableTargetPointsChanged();
        void targetPointsChanged();
        void currentTargetPointsChanged();

        void useGeodesicSkinChanged();
        void nuggetBoneWeightChanged();
        void decimationRadiusChanged();
        void decimationDeviationChanged();
        void useDefaultNuggetChanged();
        void nuggetScaleChanged();
        void krigingReset();
    private:
        std::shared_ptr<IntermediateTargetsInterface> m_kriging;
        kriging::KrigingDisplay m_krigingdisplay;
        piper::hbm::Nodes m_nodes;
        
        ModelTableSimple* model_controlPointsSource;
        std::map<std::string, int> m_controlPointsSource;
        std::string m_currentControlPointSource;

        ModelTableTarget* model_targetPoints;
        std::map<std::string, int> m_targetPoints;
        std::string m_currentTargetPoints;

        std::map<std::string, std::string> m_assoSourceTargetPoints;
        
        void setUpKrigingSystem();
        void checkControlsourcePoints();
        void checkTargetPoints();

        void collectControlPoints(piper::hbm::VCoord& source, piper::hbm::VCoord& target) const;
        void doKrige(bool useKrigingWIntermediates);
        void initModuleGUI();
        void doInitModuleData(std::string const& initdate="none");
        void doSetResultinHistory(std::string const& historyName);
        void exportControlPointsSource(std::string const& controlPointSource, QString const& filepath);
        
        /// <summary>
        /// Calls the scaleSkin of anthropomodel and adds the result as a preview to the associated anthropo display.
        /// </summary>
        void transformSkin();

        /// <summary>
        /// Calls the scaleBones of anthropomodel and adds the result as a preview to the associated anthropo display.
        /// </summary>
        void transformBones();
        void doComputeSmartNuggets();
        void doDecimateCtrlPoints();
    };


}
} // namespace piper

Q_DECLARE_METATYPE(piper::kriging::ModelTableSimple*)
Q_DECLARE_METATYPE(piper::kriging::ModelTableTarget*)


#endif