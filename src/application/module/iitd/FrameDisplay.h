#ifndef _FRAMEDISPLAY_H_
#define _FRAMEDISPLAY_H_

#include "common/Context.h"
#include "iitd.h"
//#include "ModelDisplayGLWidget.h"

#include <QObject>
#include <QString>
#include <QUrl>
#include <QtCore>
#include <QtWidgets>

#define FEATURE_DISPLAY_FRAME

namespace piper {
	namespace Webbed {

#ifdef FEATURE_DISPLAY_FRAME


struct FrameParameterItem {
    FrameParameterItem(int frameID, QString frameOriginID): m_frameID(frameID), m_frameOriginID(frameOriginID) {}
    int m_frameID;
    QString m_frameOriginID;
};

class TableFrameDisplayModel : public QAbstractListModel 
{
    Q_OBJECT
public:
	TableFrameDisplayModel( QObject *parent = 0): QAbstractListModel (parent) {}
    TableFrameDisplayModel( std::set<std::string> listnames, QObject *parent = 0);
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


	void construct( const std::set<std::string>& listnames);
	void construct( std::map<std::string, double> mapvalues);
	void clear();
	//private:
    QList<FrameParameterItem*> items;
};

#endif


class FrameDisplay : public QObject
{
    Q_OBJECT
	Q_PROPERTY(QString info READ info NOTIFY infoChanged)
	Q_PROPERTY(TableFrameDisplayModel* m_tablemodel READ getModel)


public:
    FrameDisplay();
	Q_INVOKABLE TableFrameDisplayModel* getModel( ) ;
	Q_INVOKABLE void LoadFrames(void);
    QString info() const;
   
    
public slots:
 void FrameDisplayFrames(void);

signals:
   void infoChanged();
   void modelChanged();
   void datachanged();

private:
	QString m_info;
	piper::iit::ModelDisplayGLWidget* modelDisplayGLWidget;
	std::set<std::string> m_listparamnames;
	TableFrameDisplayModel* m_tablemodel;
};




	} //namespace Webbed
} // namespace piper

Q_DECLARE_METATYPE(piper::Webbed::TableFrameDisplayModel*)

#endif