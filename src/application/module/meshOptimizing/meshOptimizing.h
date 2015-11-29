#include <QObject>
#include <QString>
#include <QUrl>
#include <QtCore>
#include <QtWidgets>

#include "common/Context.h"
#include "meshoptimizer/meshOptimizerInterface.h"


namespace piper {
namespace meshoptimizing {


struct TableQualityItem {
    TableQualityItem(int n) {
        m_critafter.resize(n);
        std::fill(m_critafter.begin(), m_critafter.end(), -1);
        m_critbefore.resize(n);
        std::fill(m_critbefore.begin(), m_critbefore.end(), -1);
    }
    TableQualityItem(hbm::Id id, hbm::Id partid, QString partname, std::vector<int> critbefore, int n) :
        m_id(id), m_partid(partid), m_partname(partname), m_critbefore(critbefore) {
        m_critafter.resize(n);
        std::fill(m_critafter.begin(), m_critafter.end(), -1);
    }
    qint32 m_id;
    qint32 m_partid;
    QString m_partname;
    std::vector<qint32> m_critbefore;
    std::vector<qint32> m_critafter;

    void setAfter(std::vector<int> critafter) {
        m_critafter = critafter;
    }
    };

struct TableQualityItemVTK : public TableQualityItem {
    TableQualityItemVTK() : TableQualityItem(1) {}
    TableQualityItemVTK(hbm::Id id, hbm::Id partid, QString partname, std::vector<int> critbefore) :
        TableQualityItem(id, partid, partname, critbefore, 1) {}
};

struct TableQualityItemMES : public TableQualityItem  {
    TableQualityItemMES() : TableQualityItem(2) {}
    TableQualityItemMES(hbm::Id id, hbm::Id partid, QString partname, std::vector<int> critbefore) :
        TableQualityItem(id, partid, partname, critbefore, 2) {}

};

class TableQualityModel : public QAbstractListModel {
    Q_OBJECT
public:
    TableQualityModel(QObject *parent = 0);
    
    void setIsComputed(bool truefalse);
    bool isComputed() const;
    virtual void resetThreshold() = 0;
    virtual void construct(hbm::VId& vid, hbm::VId& vidpart, std::vector<std::string>& vname, std::vector<std::vector<int>>& vnum) = 0;
    virtual void setThreshold(QString& metric, const QVariant &value) = 0;
    virtual double getThreshold(QString& metric) const = 0;
    virtual std::map<meshoptimizer::QualityMetrics, double>& getThreshold() { return m_threshold; };
    QList<TableQualityItem*> items;
    void clear();

protected:
    std::map<meshoptimizer::QualityMetrics, double> m_threshold;
    bool m_iscomputed;

public slots:
virtual void update() {
    this->beginResetModel();
    this->endResetModel();
}
};

class TableQualityModelVTK : public TableQualityModel
{
    Q_OBJECT
public:
    TableQualityModelVTK(QObject *parent = 0);
    ~TableQualityModelVTK() { qDeleteAll(items);}
	//implement abstract method of QAbstractTableModel
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;
    int rowCount(const QModelIndex &parent) const;
    int columnCount(const QModelIndex &parent) const;
	QHash<int, QByteArray> roleNames() const;
	enum Roles {
        PartId = Qt::UserRole+1,
        PartName,
        NumBefore,
        NumAfter
	};
	bool setData(const QModelIndex &index, const QVariant &value, int role);
	bool setData(int row, int column, const QVariant value)
	{
		int role = Qt::UserRole + 1 + column;
		return setData(index(row,0), value, role);
	}
	Qt::ItemFlags flags(const QModelIndex &index) const;
    void construct(hbm::VId& vid, hbm::VId& vidpart, std::vector<std::string>& vname, std::vector<std::vector<int>>& vnum);
    void setThreshold(QString& metric, const QVariant &value);
    double getThreshold(QString& metric) const;
    void resetThreshold();
    //const for default value of threshold
    const double defautScaledJacobian = 0.15;
};

class TableQualityModelMES : public TableQualityModel
{
    Q_OBJECT
public:
    TableQualityModelMES(QObject *parent = 0);
    ~TableQualityModelMES() { qDeleteAll(items); }
    //implement abstract method of QAbstractTableModel
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;
    int rowCount(const QModelIndex &parent) const;
    int columnCount(const QModelIndex &parent) const;
    QHash<int, QByteArray> roleNames() const;
    enum Roles {
        PartId = Qt::UserRole + 1,
        PartName,
        InvBefore,
        MeanrationBefore,
        InvAfter,
        Meanrationafter
    };
    bool setData(const QModelIndex &index, const QVariant &value, int role);
    bool setData(int row, int column, const QVariant value)
    {
        int role = Qt::UserRole + 1 + column;
        return setData(index(row, 0), value, role);
    }
    Qt::ItemFlags flags(const QModelIndex &index) const;
    void construct(hbm::VId& vid, hbm::VId& vidpart, std::vector<std::string>& vname, std::vector<std::vector<int>>& vnum);
    void setThreshold(QString& metric, const QVariant &value);
    double getThreshold(QString& metric) const;
    void resetThreshold();
    //const for default value of threshold
    const double defautMeanRatio = 300;
};



class tableQualityManager {
public:
    tableQualityManager();
    ~tableQualityManager();

    TableQualityModel* getTableQuality(meshoptimizer::METRIC_TYPE metric);
    void set(meshoptimizer::METRIC_TYPE metric, TableQualityModel* table);
    void reset();

private:
    TableQualityModel* m_mes;
    TableQualityModel* m_vtk;
};



class MeshOptimizing : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool isBusy READ isBusy NOTIFY isBusyChanged)
    Q_PROPERTY(TableQualityModel* m_tablemodel READ getModel() NOTIFY modelChanged)

public:
    MeshOptimizing();
    ~MeshOptimizing();
    Q_INVOKABLE TableQualityModel* getModel();
    Q_INVOKABLE void setMetric(QString metric);
    Q_INVOKABLE double getMaxMetricValue(QString const& metric) const;
    Q_INVOKABLE double getMinMetricValue(QString const& metric) const;
    Q_INVOKABLE double getThreshold(QString metric) const; 
    Q_INVOKABLE void setThreshold(QString metric, const QVariant &value);
    Q_INVOKABLE bool isQualityComputed() const;

    QString infooptim() const;
    bool isBusy() const;
    void setBusy(bool busy);
    void setOptimizer();

    void doOptimMesh(hbm::HumanBodyModel* fem);
    bool doComputeQuality(hbm::HumanBodyModel* fem);
    void exportQuality(std::string const& file) const;

public slots:
    void reset();
    void onOptimStarted();
    void onOptimFinished();
    void optimMesh();
    bool computeQuality();
    void setoptionInverted(const QVariant &value);
    void setoptionMeanRatio(const QVariant &value);
    void setoptioncomputeBoneQuality(const QVariant &value);
    void exportQuality(const QUrl& file) const;

signals:
    void optimMessageChanged();
    void modelChanged();
    void isBusyChanged();

private:
    bool m_busy; //true=busy
	//std::set<std::string> m_listparamnames;
    TableQualityModel* m_tablemodel;
    tableQualityManager m_tablemanager;
    meshoptimizer::meshOptimizerInterface myoptimizer;
	//options
    enum class QUALITY_OPT {
        ElementInverted,
        ElementMeaRation,
        evaluatedBone,
    };
    std::map<QUALITY_OPT, bool> m_option;

    meshoptimizer::METRIC_TYPE m_metric;
    //QFutureWatcher<void> m_optimWatcher;


   
;
};

}
}

Q_DECLARE_METATYPE(piper::meshoptimizing::TableQualityModel*)
Q_DECLARE_METATYPE(piper::meshoptimizing::TableQualityModelVTK*)
Q_DECLARE_METATYPE(piper::meshoptimizing::TableQualityModelMES*)
