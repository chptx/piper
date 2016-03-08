#include "ModelHistory.h"

#include <QDebug>
#include <QString>
#include <QTextStream>
#include <QFileInfo>
#include <QProcess>
#include <QCoreApplication>
#include <QtQuick>
#include <utility>

namespace piper {
    using namespace hbm;


    ModelHistoryModel::ModelHistoryModel(const std::vector<std::string>& listhistory, QObject *parent) : QAbstractListModel(parent) {
        construct(listhistory);
    }

    int ModelHistoryModel::columnCount(const QModelIndex &parent) const {
        Q_UNUSED(parent);
        return 1;
    }

    int ModelHistoryModel::rowCount(const QModelIndex &parent) const {
        Q_UNUSED(parent);
        return items.count();
    }

    QVariant ModelHistoryModel::data(const QModelIndex &index, int role) const {
        switch (role) {
        case HistoryRole: return items[index.row()]->m_history;
        }
    }

    QHash<int, QByteArray> ModelHistoryModel::roleNames() const {
        QHash<int, QByteArray> roles;
        roles[HistoryRole] = "HistoryRole";
        return roles;
    }

    bool ModelHistoryModel::setData(const QModelIndex &index, const QVariant &value, int role) {
        switch (role) {
        case HistoryRole: items[index.row()]->m_history = value.toString(); break;
        }
        emit dataChanged(index, index);
        return true;
    }

    void ModelHistoryModel::construct(const std::vector<std::string>& listhistory) {
        items.clear();
        for (auto it = listhistory.rbegin(); it != listhistory.rend(); ++it) {
            items.append(new ModelHistoryItem(QString::fromStdString(*it)));
        }
        this->beginResetModel();
        this->endResetModel();
    }

    Qt::ItemFlags ModelHistoryModel::flags(const QModelIndex &index) const {
        Qt::ItemFlags flags = QAbstractItemModel::flags(index);
        if (index.column() > 0)
            flags |= Qt::ItemIsEditable;
        return flags;
    }

    void ModelHistoryModel::clear() {
        items.clear();
        this->beginResetModel();
        this->endResetModel();
    }


    ModelHistory::ModelHistory() : m_historymodel(new ModelHistoryModel())
    {
        connect(&Context::instance(), &Context::modelChanged, this, &ModelHistory::initModelHisory);
        initModelHisory();
    }

    void ModelHistory::initModelHisory()
    {
        m_historymodel->clear();
        m_currentHistory.clear();

        // get list of the modelHistory from context
        std::vector<std::string> listhistory = Context::instance().project().model().fem().getHistoryList();
        // construct listmodel
        m_historymodel->construct(listhistory);

    }


    ModelHistoryModel* ModelHistory::getHistory()  {
        return m_historymodel;
    }

    void ModelHistory::resetHistoryTo(QString const& targethistory){

        return;
    }

    void ModelHistory::backHistory(){
        do_backhistory();
        return;
    }

    void ModelHistory::do_resetHistoryTo(std::string const& targethistory) {
        Context::instance().project().model().fem().resetHistoryTo(targethistory);
        initModelHisory();
        return;
    }

    void ModelHistory::do_backhistory() {
        // get list of the modelHistory from context
        std::vector<std::string> listhistory = Context::instance().project().model().fem().getHistoryList();
        std::string targethistory = listhistory[listhistory.size() - 1];
        Context::instance().project().model().fem().resetHistoryTo(targethistory);
        do_resetHistoryTo(targethistory);
    }

}
