#include <QObject>
#include <QString>
#include <QUrl>
#include <QtCore>
#include <QtWidgets>

#include "common/Context.h"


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
	TableParameterModel(std::map<std::string, double>& listnames, QObject *parent = 0);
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


	//void construct( const std::set<std::string>& listnames);
	void construct( std::map<std::string, double> mapvalues);
	void clear();
	//private:
    QList<ModelParameterItem*> items;
};



class ScalingParameter : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString info READ info NOTIFY infoChanged)
	Q_PROPERTY(TableParameterModel* m_tablemodel READ getModel)
public:
    ScalingParameter();
	Q_INVOKABLE TableParameterModel* getModel( ) ;

    QString info() const;
    
    Q_INVOKABLE void doScaling();
    Q_INVOKABLE void loadScaling( QUrl filename);

public slots:
    void scaling();

signals:
    void infoChanged();
    void modelChanged();
	//void datachanged();

private:
    QString m_info;
	std::map<std::string, double> m_scalefactor;
	//std::set<std::string> m_listparamnames;
	TableParameterModel* m_tablemodel;

	//void applyscaling( piper::hbm::HumanBodyModel& hbm, std::string& name, piper::hbm::SId& sid, double scalefactor);

};

}
}

Q_DECLARE_METATYPE(piper::scalingparameter::TableParameterModel*)
