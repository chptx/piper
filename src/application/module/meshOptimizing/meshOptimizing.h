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
    TableQualityItem(hbm::Id artid, QString partname, int critbefore, int critafter) :
        m_partid(artid), m_partname(partname), m_critbefore(critbefore), m_critafter(critafter){}
    TableQualityItem(hbm::Id artid, QString partname, int critbefore) :
        m_partid(artid), m_partname(partname), m_critbefore(critbefore), m_critafter(-1){}
    qint32 m_partid;
    QString m_partname;
    qint32 m_critbefore;
    qint32 m_critafter;
};

class TableQualityModel : public QAbstractListModel 
{
    Q_OBJECT
public:
	TableQualityModel( QObject *parent = 0): QAbstractListModel (parent) {}
	//implement abstract method of QAbstractTableModel
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;
    int rowCount(const QModelIndex &parent) const;
    int columnCount(const QModelIndex &parent) const;
	QHash<int, QByteArray> roleNames() const;
	enum Roles {
        PartId = Qt::UserRole + 1,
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


	//void construct( const std::set<std::string>& listnames);
	void construct( hbm::VId& vid, std::vector<std::string>& vname, std::vector<int>& vnum);
	void clear();
	//private:
    QList<TableQualityItem*> items;

    public slots:
    void resetData() {
        this->beginResetModel();
        this->endResetModel();
    }
};



class MeshOptimizing : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString optimMessage READ optimMessage NOTIFY optimMessageChanged)
    Q_PROPERTY(bool isBusy READ isBusy NOTIFY isBusyChanged)
    Q_PROPERTY(TableQualityModel* m_tablemodel READ getModel)
public:
    MeshOptimizing();
	Q_INVOKABLE TableQualityModel* getModel( ) ;

    QString infooptim() const;
    bool isBusy() const;
    void setBusy(bool busy);
    void init(hbm::HumanBodyModel* fem);

    void doMeshOptim(hbm::HumanBodyModel* fem);
    QString const& optimMessage() const { return m_outMessage; }

public slots:
    void reset();
    void onOptimStarted();
    void onOptimFinished();
    void doingMeshOptim();

signals:
    void optimMessageChanged();
    void modelChanged();
    void isBusyChanged();

private:
    bool m_busy; //true=busy
	//std::set<std::string> m_listparamnames;
	TableQualityModel* m_tablemodel;
    meshoptimizer::meshOptimizerInterface myoptimizer;
	//void applyscaling( piper::hbm::HumanBodyModel& hbm, std::string& name, piper::hbm::SId& sid, double scalefactor);
    hbm::VId m_vid, m_vidafter; //id of group elem3E with poor quality
    std::vector<int> m_vnum, m_vnumafter; //number of element in each group with poor quality
    std::vector<hbm::Id> m_vpartid;
    std::vector<std::string> m_vpartname;
    std::vector<std::string> m_vpartkeywords;
    double m_threshold;


    QFutureWatcher<void> m_optimWatcher;
    QString m_outMessage;
    QTextStream m_outStream;
    QTextStream& LogStream() { return m_outStream; }
    void clearLog();

};

}
}

Q_DECLARE_METATYPE(piper::meshoptimizing::TableQualityModel*)
Q_DECLARE_METATYPE(piper::meshoptimizing::MeshOptimizing*)
