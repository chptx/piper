#include "common/Context.h"

#include "hbm/Metadata.h"
#include "hbm/Plane.h"
//#include "hbm/PlanePoint.h"
#include "hbm/Node.h"
//#include "hbm/NodeCoord.h"

#include <QObject>
#include <QString>
#include <QUrl>
#include <QtCore>
#include <QtWidgets>
#define PI 3.1415926535897932384626433832795


#define FEATURE_DISPLAY_CONTOUR

namespace piper {
	namespace Contour {


#ifdef FEATURE_DISPLAY_CONTOUR


struct ModelParameterItem {
    ModelParameterItem(int contourID, QString contourOriginID): m_contourID(contourID), m_contourOriginID(contourOriginID) {}
    int m_contourID;
    QString m_contourOriginID;
};

class TableContourDisplayModel : public QAbstractListModel 
{
    Q_OBJECT
public:
	TableContourDisplayModel( QObject *parent = 0): QAbstractListModel (parent) {}
    TableContourDisplayModel( std::set<int> listnames, QObject *parent = 0);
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


	void construct( const std::set<int>& listnames);
	void construct( std::map<int, double> mapvalues);
	void clear();
	//private:
    QList<ModelParameterItem*> items;
};

#endif


class ContourDisplay : public QObject
{
    Q_OBJECT
	Q_PROPERTY(QString info READ info NOTIFY infoChanged)
	Q_PROPERTY(TableContourDisplayModel* m_tablemodel READ getModel)

public:
    ContourDisplay();
	Q_INVOKABLE TableContourDisplayModel* getModel() ;
	Q_INVOKABLE void setBodyRegion(int bodyRegion);
    QString info() const;

	//CONTOUR
	piper::hbm::Plane* m_plane;

	int body_region;
   
    
public slots:
 void ContourDisplayContours(void);

signals:
   void infoChanged();
   void modelChanged();
   void datachanged();

private:
	QString m_info;
	std::set<int> m_listparamnames;
	TableContourDisplayModel* m_tablemodel;
};

//CONTOUR POINTS ===============================================================

class TableContourPointsDisplayModel : public QAbstractListModel
{
	Q_OBJECT
public:
	TableContourPointsDisplayModel(QObject *parent = 0) : QAbstractListModel(parent) {}
	TableContourPointsDisplayModel(std::set<int> listnames, QObject *parent = 0);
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
		return setData(index(row, 0), value, role);
	}
	Qt::ItemFlags flags(const QModelIndex &index) const;


	void construct(const std::set<int>& listnames);
	void construct(std::map<int, double> mapvalues);
	void clear();
	//private:
	QList<ModelParameterItem*> items;
};


class ContourPointsDisplay : public QObject
{
	Q_OBJECT
		Q_PROPERTY(QString info READ info NOTIFY infoChanged)
		Q_PROPERTY(TableContourPointsDisplayModel* m_tablemodel READ getModel)

public:
	ContourPointsDisplay();
	Q_INVOKABLE TableContourPointsDisplayModel* getModel();
	Q_INVOKABLE void listContourPoints(int bodyRegion, int contour_no);
	QString info() const;

	//CONTOUR
	piper::hbm::Plane* m_plane;

	int body_region, contour_no;


	public slots:
	void ContourDisplayContourPoints(void);

signals:
	void infoChanged();
	void modelChanged();
	void datachanged();

private:
	QString m_info;
	std::set<int> m_listparamnames;
	TableContourPointsDisplayModel* m_tablemodel;
};


	} //namespace Web
} // namespace piper

Q_DECLARE_METATYPE(piper::Contour::TableContourPointsDisplayModel*)
