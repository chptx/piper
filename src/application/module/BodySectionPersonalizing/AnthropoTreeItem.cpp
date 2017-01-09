#include "AnthropoTreeItem.h"

#include "BodySectionPersonalizer/AnthropoModel.h"

using namespace piper::anthropometricmodel;

namespace piper {

    namespace anthropoPersonalizing {

#include <QStringList>

        AnthropoTreeItem::AnthropoTreeItem(const QList<QVariant> &data, anthropometricmodel::AnthropoModel const& anthropopmodel, AnthropoTreeItem *parent)
        {
            std::cout << "AnthropoTreeItem 0 " << std::endl;
            m_parentItem = parent;
            m_itemData = data;
            std::cout << "AnthropoTreeItem 1 " << std::endl;
            if (anthropopmodel.hasAnthropoComponent(data.at(0).toString().toStdString())) {
                std::set<AbstractAnthropoComponentNode*> const& children = anthropopmodel.getAnthropoComponent(data.at(0).toString().toStdString())->getChildren();
                std::cout << "AnthropoTreeItem 3 " << std::endl;
                for (auto const& child : children) {
                    std::cout << "AnthropoTreeItem 4 " << std::endl;
                    QList<QVariant> curdata;
                    curdata << QString::fromStdString(child->name());
                    curdata << QString::fromStdString(AnthropoComponentType_str[(unsigned int)child->type()]);
                    std::cout << "AnthropoTreeItem 5 " << std::endl;
                    appendChild(new AnthropoTreeItem(curdata, anthropopmodel, this));
                    std::cout << "AnthropoTreeItem 6 " << std::endl;
                }
            }
            std::cout << "AnthropoTreeItem 7 " << std::endl;
        }

        AnthropoTreeItem::~AnthropoTreeItem()
        {
            qDeleteAll(m_childItems);
        }

        void AnthropoTreeItem::appendChild(AnthropoTreeItem *item)
        {
            m_childItems.append(item);
        }

        AnthropoTreeItem *AnthropoTreeItem::child(int row)
        {
            return m_childItems.value(row);
        }

        int AnthropoTreeItem::childCount() const
        {
            return m_childItems.count();
        }

        int AnthropoTreeItem::columnCount() const
        {
            return m_itemData.count();
        }

        QVariant AnthropoTreeItem::data(int column) const
        {
            return m_itemData.value(column);
        }

        AnthropoTreeItem *AnthropoTreeItem::parentItem()
        {
            return m_parentItem;
        }

        int AnthropoTreeItem::row() const
        {
            if (m_parentItem)
                return m_parentItem->m_childItems.indexOf(const_cast<AnthropoTreeItem*>(this));

            return 0;
        }

    }
}