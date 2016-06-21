#include "LandmarksTable.h"
#include "common/message.h"
using namespace piper::hbm;

using namespace std;
using namespace piper::hbm;

namespace piper {
	namespace iit {

		TableLandmarkDisplayModel::TableLandmarkDisplayModel(std::set<std::string> listnames, QObject *parent) : QAbstractListModel(parent) {
			construct(listnames);
		}


		int TableLandmarkDisplayModel::columnCount(const QModelIndex &parent) const {
			Q_UNUSED(parent);
			return 2;
		}


		int TableLandmarkDisplayModel::rowCount(const QModelIndex &parent) const {
			Q_UNUSED(parent);
			return items.count();
		}


		QVariant TableLandmarkDisplayModel::data(const QModelIndex &index, int role) const {
			switch (role) {
			case NameRole: return items[index.row()]->m_frameID;
			case ValueRole: 
            default:
                return items[index.row()]->m_frameOriginID;
			}
		}


		QHash<int, QByteArray> TableLandmarkDisplayModel::roleNames() const {
			QHash<int, QByteArray> roles;
			roles[NameRole] = "NameRole";
			roles[ValueRole] = "ValueRole";

			return roles;
		}

		bool TableLandmarkDisplayModel::setData(const QModelIndex &index, const QVariant &value, int role) {
			switch (role) {
			case NameRole: items[index.row()]->m_frameID = value.toInt(); break;
			case ValueRole: items[index.row()]->m_frameOriginID = value.toInt(); break;
			}
			emit dataChanged(index, index);
			return true;
		}

		void TableLandmarkDisplayModel::construct(const std::set<std::string>& listnames) {
			items.clear();
			int i = 0;
			for (auto it = listnames.begin(); it != listnames.end(); ++it) {
				items.append(new ModelParameterItem(i++, QString::fromStdString(*it)));
			}
			this->beginResetModel();
			this->endResetModel();
		}


		void TableLandmarkDisplayModel::construct(std::map<std::string, double> mapvalues) {
			for (auto it = mapvalues.begin(); it != mapvalues.end(); ++it) {
				QString frmnam = QString::fromStdString(it->first);
				// change value for this name
				for (auto itt = this->items.begin(); itt != this->items.end(); ++itt) {
					(*itt)->m_frameOriginID = it->second;
				}
			}
			this->beginResetModel();
			this->endResetModel();
		}

		Qt::ItemFlags TableLandmarkDisplayModel::flags(const QModelIndex &index) const {
			Qt::ItemFlags flags = QAbstractItemModel::flags(index);
			if (index.column() > 0)
				flags |= Qt::ItemIsEditable;
			return flags;
		}

		void TableLandmarkDisplayModel::clear() {
			items.clear();
			this->beginResetModel();
			this->endResetModel();
		}


		LandmarksTable::LandmarksTable() : m_tablemodel(new TableLandmarkDisplayModel())
		{
			connect(&Context::instance(), &Context::modelChanged, this, &LandmarksTable::LandmarksTableEntities);
			LandmarksTableEntities();
		}


		QString LandmarksTable::info() const
		{
			return m_info;
		}

		void LandmarksTable::LandmarksTableEntities(void){
			m_info.clear();
			m_tablemodel->clear();
			QTextStream out(&m_info, QIODevice::WriteOnly);

            if (!Context::instance().project().model().empty()) {
                hbm::HumanBodyModel& m_humanBodyModel = Context::instance().project().model();
				piper::hbm::FEModel& m_fem = m_humanBodyModel.fem();
				m_listparamnames.clear();

                Metadata::LandmarkCont const& landmarks = Context::instance().project().model().metadata().landmarks();
				for (Metadata::LandmarkCont::const_iterator it = landmarks.begin(); it != landmarks.end(); ++it) {
					std::string frameoriginstr = it->second.name();
					m_listparamnames.insert(frameoriginstr);
					Eigen::Vector3d cordi =  it->second.position(m_fem);
					Landmark::Type type;
					std::string val;
					type = it->second.type();
					VCoord allCoord;
					VId IDs = it->second.node;
					VId groupNode = it->second.get_groupNode();
					switch (type)
					{
						case Landmark::Type::POINT:
						{
							val = "POINT";
							break;
						}
						case Landmark::Type::BARYCENTER:
						{
							val = "BARYCENTER";
							break;
						}
						case Landmark::Type::SPHERE:
						{
							val = "SPHERE";
							break;
						}
					}
					std::cout << IDs.size() << " :: " << groupNode.size() << " :: " << val << " x :: " << cordi[0] << " y :: " << cordi[1] << " z :: " << cordi[2] << "\n";
					
					for (auto itt = IDs.begin(); itt != IDs.end(); ++itt)
					{
						std::cout << *itt << " :: ";
					}
					Node node;
					for (auto it1 = groupNode.begin(); it1 != groupNode.end(); ++it1) {
						VId currentGroupNode = m_fem.getGroupNode(*it1).get();
						for (VId::const_iterator it2 = currentGroupNode.begin(); it2 != currentGroupNode.end(); ++it2){
							node = m_fem.getNode(*it2);
							std::cout << node.getId() << " :: " << node.getCoordX() << " :: " << node.getCoordY() << " :: " << node.getCoordZ() << "\n";
						}
					}
				}


			}

			m_tablemodel->construct(m_listparamnames);
			emit infoChanged();
		}



		TableLandmarkDisplayModel* LandmarksTable::getModel()  {
			return m_tablemodel;
		}
	}

}
