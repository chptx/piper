#include "common/Context.h"
#include <QObject>
#include <QString>
#include <QUrl>
#include <QtCore>
#include <QtWidgets>


#define FEATURE_DISPLAY_FRAME

namespace piper {
	namespace iit {


#ifdef FEATURE_DISPLAY_FRAME


		struct ModelParameterItem {
			ModelParameterItem(int frameID, QString frameOriginID) : m_frameID(frameID), m_frameOriginID(frameOriginID) {}
			int m_frameID;
			QString m_frameOriginID;
		};

		class TableLandmarkDisplayModel : public QAbstractListModel
		{
			Q_OBJECT
		public:
			TableLandmarkDisplayModel(QObject *parent = 0) : QAbstractListModel(parent) {}
			TableLandmarkDisplayModel(std::set<std::string> listnames, QObject *parent = 0);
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


			void construct(const std::set<std::string>& listnames);
			void construct(std::map<std::string, double> mapvalues);
			void clear();
			//private:
			QList<ModelParameterItem*> items;
		};

#endif


		class LandmarksTable : public QObject
		{
			Q_OBJECT
				Q_PROPERTY(QString info READ info NOTIFY infoChanged)
				Q_PROPERTY(TableLandmarkDisplayModel* m_tablemodel READ getModel)

		public:
			LandmarksTable();
			Q_INVOKABLE TableLandmarkDisplayModel* getModel();
			QString info() const;


			public slots:
			void LandmarksTableEntities(void);

		signals:
			void infoChanged();
			void modelChanged();
			void datachanged();

		private:
			QString m_info;
			std::set<std::string> m_listparamnames;
			TableLandmarkDisplayModel* m_tablemodel;
		};




	} //namespace iit
} // namespace piper

Q_DECLARE_METATYPE(piper::iit::TableLandmarkDisplayModel*)