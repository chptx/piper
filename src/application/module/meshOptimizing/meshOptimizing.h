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
        m_partid(artid), m_partname(partname), m_critbefore(critbefore){}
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
	TableQualityModel(std::map<std::string, double>& listnames, QObject *parent = 0);
	//implement abstract method of QAbstractTableModel
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;
    int rowCount(const QModelIndex &parent) const;
    int columnCount(const QModelIndex &parent) const;
	QHash<int, QByteArray> roleNames() const;
	enum Roles {
        PartId = Qt::UserRole + 1,
        PartName,
        NumBefore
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
};



class MeshOptimizing : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString info READ info NOTIFY infoChanged)
	Q_PROPERTY(TableQualityModel* m_tablemodel READ getModel)
public:
    MeshOptimizing();
	Q_INVOKABLE TableQualityModel* getModel( ) ;

    QString info() const;
    
    Q_INVOKABLE void doMeshOptim();

public slots:
    void init();

signals:
    void infoChanged();
    void modelChanged();
	//void datachanged();

private:
    QString m_info;
	std::map<std::string, double> m_scalefactor;
	//std::set<std::string> m_listparamnames;
	TableQualityModel* m_tablemodel;

	//void applyscaling( piper::hbm::HumanBodyModel& hbm, std::string& name, piper::hbm::SId& sid, double scalefactor);
    hbm::VId m_vid; //id of group elem3E with poor quality
    std::vector<int> m_vnum; //number of element in each group with poor quality
    std::vector<hbm::Id> m_vpartid;
    std::vector<std::string> m_vpartname;
    std::vector<std::string> m_vpartkeywords;

};

}
}

Q_DECLARE_METATYPE(piper::meshoptimizing::TableQualityModel*)
