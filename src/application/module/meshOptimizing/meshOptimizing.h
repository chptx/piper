#include <QObject>
#include <QString>
#include <QUrl>
#include <QtCore>
#include <QtWidgets>

#include "common/Context.h"
#include "meshoptimizer/meshOptimizerInterface.h"


namespace piper {
namespace meshoptimizing {




struct TableQualityItemVTK {
    TableQualityItemVTK(hbm::Id artid, QString partname, std::vector<int> critbefore, std::vector<int> critafter) :
        m_partid(artid), m_partname(partname), m_critbefore(critbefore[0]), m_critafter(critafter[0]){}
    TableQualityItemVTK(hbm::Id artid, QString partname, std::vector<int> critbefore) :
        m_partid(artid), m_partname(partname), m_critbefore(critbefore[0]), m_critafter(-1){}
    qint32 m_partid;
    QString m_partname;
    qint32 m_critbefore;
    qint32 m_critafter;
};

struct TableQualityItemMES {
    TableQualityItemMES(hbm::Id artid, QString partname, std::vector<int> critbefore, std::vector<int> critafter) :
        m_partid(artid), m_partname(partname), m_invbefore(critbefore[1]), m_meanratiobefore(critbefore[0]),
        m_invafter(critafter[1]), m_meanratioafter(critafter[0]){}
    TableQualityItemMES(hbm::Id artid, QString partname, std::vector<int> critbefore) :
        m_partid(artid), m_partname(partname), m_invbefore(critbefore[1]), m_meanratiobefore(critbefore[0]),
        m_invafter(-1), m_meanratioafter(-1){}   
    //TableQualityItemMES(hbm::Id artid, QString partname, int invbefore) :
    //    m_partid(artid), m_partname(partname), m_invbefore(invbefore), m_meanratiobefore(-1),
    //    m_invafter(-1), m_meanratioafter(-1){}   
    qint32 m_partid;
    QString m_partname;
    qint32 m_invbefore;
    double m_meanratiobefore;
    qint32 m_invafter;
    double m_meanratioafter;
};

class TableQualityModel : public QAbstractListModel {
    Q_OBJECT
public:
    TableQualityModel(QObject *parent = 0);
    
    void setIsComputed(bool truefalse);
    bool isComputed() const;
    virtual void clear() = 0;
    virtual void resetThreshold() = 0;
    virtual void construct(hbm::VId& vid, std::vector<std::string>& vname, std::vector<std::vector<int>>& vnum)=0;
    virtual void setThreshold(QString& metric, const QVariant &value) = 0;
    virtual double getThreshold(QString& metric) const = 0;
    virtual std::map<meshoptimizer::QualityMetrics, double>& getThreshold() { return m_threshold; };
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
    void construct(hbm::VId& vid, std::vector<std::string>& vname, std::vector<std::vector<int>>& vnum);
	void clear();
    void setThreshold(QString& metric, const QVariant &value);
    double getThreshold(QString& metric) const;
    void resetThreshold();
	//private:
    QList<TableQualityItemVTK*> items;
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
    void construct(hbm::VId& vid, std::vector<std::string>& vname, std::vector<std::vector<int>>& vnum);
    void clear();
    void setThreshold(QString& metric, const QVariant &value);
    double getThreshold(QString& metric) const;
    void resetThreshold();
    //private:
    QList<TableQualityItemMES*> items;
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
    Q_PROPERTY(QString optimMessage READ optimMessage NOTIFY optimMessageChanged)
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

    void doMeshOptim(hbm::HumanBodyModel* fem);
    QString const& optimMessage() const { return m_outMessage; }

public slots:
    void reset();
    void onOptimStarted();
    void onOptimFinished();
    void doingMeshOptim();
    bool computeQuality();
    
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
	//void applyscaling( piper::hbm::HumanBodyModel& hbm, std::string& name, piper::hbm::SId& sid, double scalefactor);
    hbm::VId m_vid, m_vidafter; //id of group elem3E with poor quality
    std::vector<std::vector<int>> m_vnum, m_vnumafter; //number of element in each group with poor quality
    std::vector<hbm::Id> m_vpartid;
    std::vector<std::string> m_vpartname;
    std::vector<std::string> m_vpartkeywords;

    meshoptimizer::METRIC_TYPE m_metric;
    QFutureWatcher<void> m_optimWatcher;
    QString m_outMessage;
    QTextStream m_outStream;
    QTextStream& LogStream() { return m_outStream; }
    void clearLog();

    bool doComputeQuality(hbm::HumanBodyModel* fem);

;
};

}
}

Q_DECLARE_METATYPE(piper::meshoptimizing::TableQualityModel*)
Q_DECLARE_METATYPE(piper::meshoptimizing::TableQualityModelVTK*)
Q_DECLARE_METATYPE(piper::meshoptimizing::TableQualityModelMES*)
