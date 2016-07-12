#include "QTargetTableModel.h"

#include <QtDebug>
#include <QString>

namespace piper {

QTargetTableModel::QTargetTableModel()
    : m_targets(nullptr)
{
    updateDataIndex();
}

void QTargetTableModel::setTargets(TargetsCont & targets)
{
    m_targets = &targets;
    updateDataIndex();
}

int QTargetTableModel::rowCount(const QModelIndex &parent) const
{
    if (parent!=QModelIndex())
        return 0;
    return int(m_dataIndex.size());
}

int QTargetTableModel::columnCount(const QModelIndex &/*parent*/) const
{
    return 1;
}

QVariant QTargetTableModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();
    if (index.row()>int(m_dataIndex.size()))
        return QVariant();

    return QString::fromStdString(m_dataIndex[std::size_t(index.row())].first);
//    if (role == Qt::DisplayRole)
//        return QString::fromStdString(m_dataIndex[index.row()].first);
//    else
//        return QVariant();
}

void QTargetTableModel::updateDataIndex()
{
    beginResetModel();
    m_dataIndex.clear();
    if (m_targets!=nullptr) {
        for (auto const& name_target: *m_targets) {
            m_dataIndex.push_back(name_target);
        }
    }
    endResetModel();
    dataChanged(index(0,0,QModelIndex()), index(m_dataIndex.size()-1,0,QModelIndex()));
}

}
