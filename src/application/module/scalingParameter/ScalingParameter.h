#include "common/Context.h"

#include <QObject>
#include <QString>
#include <QUrl>
#include <QtCore>
#include <QtWidgets>


namespace piper {
namespace scalingparameter {

struct ModelParameterItem {
    ModelParameterItem(QString name, double scalefactor): m_name(name), m_scalefactor(scalefactor) {}
    QString m_name;
    double m_scalefactor;
};

class TableParameterModel : public QAbstractListModel 
{
    Q_OBJECT
public:
	TableParameterModel( QObject *parent = 0): QAbstractListModel (parent) {}
    TableParameterModel(std::map<std::string, std::vector<double>>& listnames, QObject *parent = 0);
	//implement abstract method of QAbstractTableModel
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;
    int rowCount(const QModelIndex &parent) const;
    int columnCount(const QModelIndex &parent) const;
	QHash<int, QByteArray> roleNames() const;
	enum Roles {
        NameRole = Qt::UserRole + 1,
        ValueRole
	};
	bool setData(const QModelIndex &index, const QVariant &value, int role);
	Q_INVOKABLE bool setData(int row, int column, const QVariant value)
	{
		int role = Qt::UserRole + 1 + column;
		return setData(index(row,0), value, role);
	}
	Qt::ItemFlags flags(const QModelIndex &index) const;


	void construct( std::map<std::string, std::vector<double>> mapvalues);
	void clear();
	//private:
    QList<ModelParameterItem*> items;
    std::map<std::string, std::vector<double>> m_mapvalues;
};



class ScalingParameter : public QObject
{
    Q_OBJECT
        Q_PROPERTY(TableParameterModel* m_tablemodel READ getModel NOTIFY modelChanged)
public:
    ScalingParameter();
	Q_INVOKABLE TableParameterModel* getModel( ) ;
    
    //Q_INVOKABLE void applyScaling();
    Q_INVOKABLE void loadTargetfromFile(QUrl const& filename);
    Q_INVOKABLE void loadTargetfromContext();
    Q_INVOKABLE void saveTargettoContext() const;
    Q_INVOKABLE void resetTarget();
    Q_INVOKABLE void setResultinHistory(QString const& historyName);
    void doLoadTargetfromFile(std::string const&  filename);

public slots:
void doInitscaling();

signals:
    void modelChanged();
private:
    std::map<std::string, std::vector<double>> m_scalefactor;
    TableParameterModel* m_tablemodel;

    //void setOperationSignals(bool modelScaled);
    void doApplyScaling();
    void doSetResultinHistory(std::string const& historyname);

};

}
}

Q_DECLARE_METATYPE(piper::scalingparameter::TableParameterModel*)
