#ifndef PIPER_QTARGETTABLEMODEL_H
#define PIPER_QTARGETTABLEMODEL_H

#include <string>
#include <map>

#include <QAbstractTableModel>

#include "hbm/target.h"

namespace piper {

class QTargetTableModel : public QAbstractTableModel {
    Q_OBJECT
public:
    typedef std::map<std::string, hbm::TargetList> TargetsCont;

    QTargetTableModel();

    void setTargets(TargetsCont & targets);

    int rowCount(const QModelIndex &parent = QModelIndex()) const;
    int columnCount(const QModelIndex &parent = QModelIndex()) const;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;

    void updateDataIndex();

private:
    TargetsCont * m_targets;
    std::vector<TargetsCont::value_type> m_dataIndex;
};

}

#endif // PIPER_QTARGETTABLEMODEL_H
