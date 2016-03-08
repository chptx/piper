#include <QObject>
#include <QString>
#include <QUrl>
#include <QtCore>
#include <QtWidgets>

#include "common/Context.h"


namespace piper {




    struct ModelHistoryItem {
        ModelHistoryItem(QString history) : m_history(history) {}
        QString m_history;
    };

    class ModelHistoryModel : public QAbstractListModel
    {
        Q_OBJECT
    public:
        ModelHistoryModel(QObject *parent = 0) : QAbstractListModel(parent) {}
        ModelHistoryModel(const std::vector<std::string>& listhistory, QObject *parent = 0);
        //implement abstract method of QAbstractTableModel
        QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;
        int rowCount(const QModelIndex &parent) const;
        int columnCount(const QModelIndex &parent) const;
        QHash<int, QByteArray> roleNames() const;
        enum Roles {
            HistoryRole = Qt::UserRole + 1,
        };
        bool setData(const QModelIndex &index, const QVariant &value, int role);
        Q_INVOKABLE bool setData(int row, int column, const QVariant value)
        {
            int role = Qt::UserRole + 1 + column;
            return setData(index(row, 0), value, role);
        }
        Qt::ItemFlags flags(const QModelIndex &index) const;


        void construct(const std::vector<std::string>& listhistory);
        void clear();
        //private:
        QList<ModelHistoryItem*> items;
    };



    class ModelHistory : public QObject
    {
        Q_OBJECT
            Q_PROPERTY(ModelHistoryModel* m_tablemodel READ getHistory)
    public:
        ModelHistory();
        Q_INVOKABLE ModelHistoryModel* getHistory();

        Q_INVOKABLE void resetHistoryTo(QString const& targethistory);
        Q_INVOKABLE void backHistory();

        public slots:
        void do_resetHistoryTo(std::string const& targethistory);
        void do_backhistory();
        void initModelHisory();

    signals:
        void modelChanged();

    private:
        std::string m_currentHistory;
        ModelHistoryModel* m_historymodel;
    };

}

Q_DECLARE_METATYPE(piper::ModelHistoryModel*)
