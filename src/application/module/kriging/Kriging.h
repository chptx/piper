#include "hbm/HumanBodyModel.h"
#include "common/VtkDisplay.h"

#include <QObject>
#include <QString>
#include <QUrl>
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


/** @brief Kriging module.
 *
 * @author Thomas Dupeux @date 2015
 */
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

    public:
        Kriging();
        ~Kriging();

        QString info() const;

        // just for testing - remove if I forgot about it
        Q_INVOKABLE void computeGeodesicSelectedPoint();
        Q_INVOKABLE void computeAllGeodesicShowSelected();
        std::map<std::string, std::shared_ptr<Eigen::MatrixXd>> computedGeodesics;

        Q_INVOKABLE void generatePreview();
        Q_INVOKABLE void krige();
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

        //Q_INVOKABLE void generateChidScalingTargetPoints();
        //void doGenerateChidScalingTargetPoints();

        void updateDisplay();


        void doLoadCtrlPtSrc(std::string const& filename, std::string const& name);
        void doLoadTargetPoint(std::string const& filename, std::string const& name);
        void setOperationSignals(bool initModuleGUI);


    public slots:
        void updateDisplayControlPointsSource();
        void updateDisplayCurrentControlPointsSource();
        void updateDisplayTargetPoints();
        void updateDisplayCurrentTargetPoints();
        void updateTargets();

    signals:
        void deformed();

        void availableControlPointsChanged();
        void controlPointsSourceChanged();
        void currentControlPointsSourceChanged();

        void currentListSourcePointsChanged();
        
        void availableTargetPointsChanged();
        void targetPointsChanged();
        void currentTargetPointsChanged();

    private:
        piper::hbm::Nodes m_nodes;
        
        ModelTableSimple* model_controlPointsSource;
        std::map<std::string, int> m_controlPointsSource;
        std::string m_currentControlPointSource;

        ModelTableTarget* model_targetPoints;
        std::map<std::string, int> m_targetPoints;
        std::string m_currentTargetPoints;

        std::map<std::string, std::string> m_assoSourceTargetPoints;
        
        boost::container::map<std::string, vtkSmartPointer<vtkPolyData>> m_previewmodels;

        boost::container::map<std::string, vtkSmartPointer<vtkPolyData>> m_ControlPointsMesh;
        boost::container::map<std::string, vtkSmartPointer<vtkPolyData>> m_TargetPointsMesh;
        boost::container::map<std::string, vtkSmartPointer<vtkUnstructuredGrid>> m_TargetAssoMesh;

        void checkControlsourcePoints();
        void checkTargetPoints();

        void collectControlPoints(piper::hbm::VCoord& source, piper::hbm::VCoord& target) const;
        void doGeneratePreview();
        void doKrige();
        void initModuleGUI();
        void doInitModuleData(std::string const& initdate="none");
        void doSetResultinHistory(std::string const& historyName);
        void exportControlPointsSource(std::string const& controlPointSource, QString const& filepath);
    };


}
} // namespace piper

Q_DECLARE_METATYPE(piper::kriging::ModelTableSimple*)
Q_DECLARE_METATYPE(piper::kriging::ModelTableTarget*)
