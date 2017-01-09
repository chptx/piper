#include <QAbstractItemModel>
#include <QModelIndex>
#include <QVariant>

namespace piper {
    namespace anthropometricmodel {
        class AnthropoModel;
    }
    namespace anthropoPersonalizing {
        class AnthropoTreeItem
        {
        public:
            explicit AnthropoTreeItem(const QList<QVariant> &data, anthropometricmodel::AnthropoModel const& anthropopmodel, AnthropoTreeItem *parentItem = 0);
            ~AnthropoTreeItem();

            void appendChild(AnthropoTreeItem *child);

            AnthropoTreeItem *child(int row);
            int childCount() const;
            int columnCount() const;
            QVariant data(int column) const;
            int row() const;
            AnthropoTreeItem *parentItem();

        private:
            QList<AnthropoTreeItem*> m_childItems;
            QList<QVariant> m_itemData;
            AnthropoTreeItem *m_parentItem;
        };

    }
}

