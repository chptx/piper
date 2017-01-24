#include "AnthropoTree.h"

#include "AnthropoTreeItem.h"
#include "BodySectionPersonalizer/AnthropoModel.h"
#include "common/Context.h"

using namespace piper::anthropometricmodel;

namespace piper {
    namespace anthropoPersonalizing {

#include <QStringList>

        AnthropoTree::AnthropoTree(QObject *parent)
            : QAbstractItemModel(parent)
            , rootItem(nullptr)
        {

        }

        AnthropoTree::~AnthropoTree()
        {
            delete rootItem;
        }

        int AnthropoTree::columnCount(const QModelIndex &parent) const
        {
            if (parent.isValid())
                return static_cast<AnthropoTreeItem*>(parent.internalPointer())->columnCount();
            else
                return rootItem->columnCount();
        }

        QVariant AnthropoTree::data(const QModelIndex &index, int role) const
        {
            if (!index.isValid())
                return QVariant();

            AnthropoTreeItem *item = static_cast<AnthropoTreeItem*>(index.internalPointer());

            if (index.isValid() && role >= NameRole) {
                switch (role) {
                case NameRole:
                    return item->data(0);
                case TypeRole:
                    return item->data(1);
                }
            }
            
            return QVariant();
        }

        Qt::ItemFlags AnthropoTree::flags(const QModelIndex &index) const
        {
            if (!index.isValid())
                return 0;

            return QAbstractItemModel::flags(index);
        }

        QVariant AnthropoTree::headerData(int section, Qt::Orientation orientation,
            int role) const
        {
            if (orientation == Qt::Horizontal && role == Qt::DisplayRole)
                return rootItem->data(section);

            return QVariant();
        }

        QVariantMap AnthropoTree::get(const QModelIndex &index) const {
            QVariantMap map;
            QHash<int, QByteArray> modelroles = roleNames();
            for (QHash<int, QByteArray>::iterator i = modelroles.begin(); i != modelroles.end(); ++i) {
                map[i.value()] = index.data(i.key());
            }
            return map;
        }

        QModelIndex AnthropoTree::index(int row, int column, const QModelIndex &parent)
            const
        {
            if (!hasIndex(row, column, parent))
                return QModelIndex();

            AnthropoTreeItem *parentItem;

            if (!parent.isValid())
                parentItem = rootItem;
            else
                parentItem = static_cast<AnthropoTreeItem*>(parent.internalPointer());

            AnthropoTreeItem *childItem = parentItem->child(row);
            if (childItem)
                return createIndex(row, column, childItem);
            else
                return QModelIndex();
        }

        QModelIndex AnthropoTree::parent(const QModelIndex &index) const
        {
            if (!index.isValid())
                return QModelIndex();

            AnthropoTreeItem *childItem = static_cast<AnthropoTreeItem*>(index.internalPointer());
            AnthropoTreeItem *parentItem = childItem->parentItem();

            if (parentItem == rootItem)
                return QModelIndex();

            return createIndex(parentItem->row(), 0, parentItem);
        }

        int AnthropoTree::rowCount(const QModelIndex &parent) const
        {
            AnthropoTreeItem *parentItem;
            if (parent.column() > 0)
                return 0;

            if (!parent.isValid())
                parentItem = rootItem;
            else
                parentItem = static_cast<AnthropoTreeItem*>(parent.internalPointer());

            return parentItem->childCount();
        }

        void AnthropoTree::update() {
            this->beginResetModel();
            if (rootItem != nullptr)
                delete rootItem;
            QList<QVariant> rootData;
            rootData << "Name" << "Type";
            //std::cout << "update 0" << std::endl;
            rootItem = new AnthropoTreeItem(rootData, Context::instance().project().anthropoModel());
            //std::cout << "update 1" << std::endl;
            setupModelData(Context::instance().project().anthropoModel(), rootItem);
            //std::cout << "update 2" << std::endl;
            this->endResetModel();
        }

        void AnthropoTree::setupModelData(anthropometricmodel::AnthropoModel const& anthropopmodel, AnthropoTreeItem *parent)
        {
            QList<AnthropoTreeItem*> parents;
            parents << parent;

            std::set<std::string> const& rootcomponent = anthropopmodel.getRootComponentName();
            for (auto const& curroot : rootcomponent) {
                AbstractAnthropoComponentNode const* curNode = anthropopmodel.getAnthropoComponent(curroot);
                QList<QVariant> curdata;
                curdata << QString::fromStdString(curNode->name());
                curdata << QString::fromStdString(AnthropoComponentType_str[(unsigned int)curNode->type()]);
                parent->appendChild(new AnthropoTreeItem(curdata, anthropopmodel, parent));
            }
        }

    }
}