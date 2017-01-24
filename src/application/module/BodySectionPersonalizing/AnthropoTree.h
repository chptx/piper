#ifndef PIPER_ANTHROPOTREE_H
#define PIPER_ANTHROPOTREE_H


#include <QAbstractItemModel>
#include <QModelIndex>
#include <QVariant>

namespace piper {
    namespace anthropometricmodel {
        class AnthropoModel;
    }
    namespace anthropoPersonalizing {

        class AnthropoTreeItem;

        class AnthropoTree : public QAbstractItemModel
        {
            Q_OBJECT

        public:
            explicit AnthropoTree( QObject *parent = 0);
            ~AnthropoTree();

            Q_INVOKABLE QVariantMap get(const QModelIndex &index) const;
            Q_INVOKABLE QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const Q_DECL_OVERRIDE;
            Qt::ItemFlags flags(const QModelIndex &index) const Q_DECL_OVERRIDE;
            QVariant headerData(int section, Qt::Orientation orientation,
                int role = Qt::DisplayRole) const Q_DECL_OVERRIDE;
            QModelIndex index(int row, int column,
                const QModelIndex &parent = QModelIndex()) const Q_DECL_OVERRIDE;
            QModelIndex parent(const QModelIndex &index) const Q_DECL_OVERRIDE;
            int rowCount(const QModelIndex &parent = QModelIndex()) const Q_DECL_OVERRIDE;
            int columnCount(const QModelIndex &parent = QModelIndex()) const Q_DECL_OVERRIDE;

            enum DisplayRoles {
                NameRole = Qt::UserRole + 1,
                TypeRole
            };

            QHash<int, QByteArray> AnthropoTree::roleNames() const {
                QHash<int, QByteArray> roles;
                roles[NameRole] = "name";
                roles[TypeRole] = "type";
                return roles;
            }

             void update();

        private:
            void setupModelData(anthropometricmodel::AnthropoModel const& anthropopmodel, AnthropoTreeItem *parent);

            AnthropoTreeItem *rootItem;

        };

    }
}

Q_DECLARE_METATYPE(piper::anthropoPersonalizing::AnthropoTree*)

#endif
