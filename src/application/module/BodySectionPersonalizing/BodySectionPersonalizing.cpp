#include "BodySectionPersonalizing.h"


#include <functional>

#include "common/Context.h"
#include "common/XMLValidationProcess.h"

#include "hbm/Helper.h"
#include "hbm/types.h"

#include "anatomyDB/query.h"

#include <vtkPolyDataMapper.h>
#include <vtkProperty.h>
#include <vtkPointData.h>

#include <vtkColorTransferFunction.h>

namespace piper {
    using namespace hbm;
    using namespace anthropometricmodel;

    namespace anthropoPersonalizing {

		ModelTable::ModelTable(std::set<std::string>& listnames, QObject *parent) : QAbstractListModel(parent) {
			construct(listnames);
		}

		int ModelTable::columnCount(const QModelIndex &parent) const {
			Q_UNUSED(parent);
			return 1;
		}

		int ModelTable::rowCount(const QModelIndex &parent) const {
			Q_UNUSED(parent);
			return items.count();
		}

        QVariant const ModelTable::get(QString const& value) const {
            int count = 0;
            for (auto const& cur : items) {
                if (cur->m_name == value)
                    return count;
                else count++;
            }
            return -1;
        }

		QVariant ModelTable::data(const QModelIndex &index, int role) const {
			switch (role) {
			case NameRole: 
            default:
                return items[index.row()]->m_name;
			}
		}

		QHash<int, QByteArray> ModelTable::roleNames() const {
			QHash<int, QByteArray> roles;
			roles[NameRole] = "NameRole";

			return roles;
		}

		bool ModelTable::setData(const QModelIndex &index, const QVariant &value, int role) {
			switch (role) {
			case NameRole: items[index.row()]->m_name = value.toString(); break;
			}
			emit dataChanged(index, index);
			return true;
		}

		void ModelTable::construct(const std::set<std::string>& listnames) {
			items.clear();
            this->beginResetModel();
			for (auto it = listnames.begin(); it != listnames.end(); ++it)
				items.append(new ModeItem(QString::fromStdString(*it)));
			this->endResetModel();
		}

		Qt::ItemFlags ModelTable::flags(const QModelIndex &index) const {
			Qt::ItemFlags flags = QAbstractItemModel::flags(index);
			if (index.column() > 0)
				flags |= Qt::ItemIsEditable;
			return flags;
		}

		void ModelTable::clear() {
			items.clear();
			this->beginResetModel();
			this->endResetModel();
		}

 
        ModelcomboItem::ModelcomboItem(QString const& name, AnthropoDimensionType const& type, QString const& ref)
            : m_name(name)
            , m_type(QString::fromStdString(AnthropoDimensionType_str[(unsigned int)type]))
            , m_ref(ref)
        {}
 
        ModelcomboItem::ModelcomboItem(QString const& name, AnthropoDimensionType const& type)
            : m_name(name)
            , m_type(QString::fromStdString(AnthropoDimensionType_str[(unsigned int)type]))
            , m_ref("Select")
        {}

        int ModelTableCombo::columnCount(const QModelIndex &parent) const {
            Q_UNUSED(parent);
            return noOfColumns;
        }

        int ModelTableCombo::rowCount(const QModelIndex &parent) const {
            Q_UNUSED(parent);
            return items.count();
        }

        QVariant const ModelTableCombo::get(QString const& value) const {
            int count = 0;
            for (auto const& cur : items) {
                if (cur->m_name == value)
                    return count;
                else count++;
            }
            return -1;
        }
        QVariant ModelTableCombo::data(const QModelIndex &index, int role) const {
            switch (role) {
            case NameRole: return items[index.row()]->m_name;
            case TypeRole: 
            default:
                return items[index.row()]->m_type;
            }
        }

        QHash<int, QByteArray> ModelTableCombo::roleNames() const {
            QHash<int, QByteArray> roles;
            roles[NameRole] = "NameRole";
            roles[TypeRole] = "TypeRole";
            return roles;
        }

        bool ModelTableCombo::setData(const QModelIndex &index, const QVariant &value, int role) {
            switch (role) {
            case NameRole: items[index.row()]->m_name = value.toString(); break;
            case TypeRole: items[index.row()]->m_type = value.toString(); break;
            }
            emit dataChanged(index, index);
            return true;
        }

        void ModelTableCombo::construct(const std::vector<std::string>& bodydimname, const std::vector<AnthropoDimensionType>& bodydimtype,
            const std::vector<std::string>& bodydimref) {
            items.clear();
            //this->beginResetModel();
            std::vector<std::string>::const_iterator itdimname;
            std::vector<std::string>::const_iterator itref = bodydimref.begin();
            std::vector<AnthropoDimensionType>::const_iterator ittype = bodydimtype.begin();

            for (itdimname = bodydimname.begin(); itdimname != bodydimname.end(); ++itdimname) {
                if (itref->size() > 0)
                    items.append(new ModelcomboItem(QString::fromStdString(*itdimname), *ittype, QString::fromStdString(*itref)));
                else
                    items.append(new ModelcomboItem(QString::fromStdString(*itdimname), *ittype));
                ++itref;
                ++ittype;
            }
            this->beginResetModel();
            this->endResetModel();
        }

        Qt::ItemFlags ModelTableCombo::flags(const QModelIndex &index) const {
            Qt::ItemFlags flags = QAbstractItemModel::flags(index);
            if (index.column() > 0)
                flags |= Qt::ItemIsEditable;
            return flags;
        }

        void ModelTableCombo::clear() {
            items.clear();
            this->beginResetModel();
            this->endResetModel();
        }




        ModelAssBodySectionItem::ModelAssBodySectionItem(QString const& name, QVariant const& weight)
            : m_name(name)
            , m_weight(weight.toDouble())
        {}

        int ModelAssBodySection::columnCount(const QModelIndex &parent) const {
            Q_UNUSED(parent);
            return noOfColumns;
        }

        int ModelAssBodySection::rowCount(const QModelIndex &parent) const {
            Q_UNUSED(parent);
            return items.count();
        }

        QVariant const ModelAssBodySection::get(QString const& value) const {
            int count = 0;
            for (auto const& cur : items) {
                if (cur->m_name == value)
                    return count;
                else count++;
            }
            return -1;
        }
        QVariant ModelAssBodySection::data(const QModelIndex &index, int role) const {
            switch (role) {
            case NameRole: return items[index.row()]->m_name;
            case WeightRole:
            default:
                return items[index.row()]->m_weight;
            }
        }

        QHash<int, QByteArray> ModelAssBodySection::roleNames() const {
            QHash<int, QByteArray> roles;
            roles[NameRole] = "NameRole";
            roles[WeightRole] = "WeightRole";
            return roles;
        }

        bool ModelAssBodySection::setData(const QModelIndex &index, const QVariant &value, int role) {
            switch (role) {
            case NameRole: items[index.row()]->m_name = value.toString(); break;
            case WeightRole: items[index.row()]->m_weight = value.toDouble(); break;
            }
            emit dataChanged(index, index);
            return true;
        }

        void ModelAssBodySection::construct(const std::map<anthropometricmodel::AbstractAnthropoComponentNode*, double>& assbodysection) {
            items.clear();
            //this->beginResetModel();
            for (auto const& cur : assbodysection) {
                items.append(new ModelAssBodySectionItem(QString::fromStdString(cur.first->name()), cur.second));
            }
            this->beginResetModel();
            this->endResetModel();
        }

        Qt::ItemFlags ModelAssBodySection::flags(const QModelIndex &index) const {
            Qt::ItemFlags flags = QAbstractItemModel::flags(index);
            if (index.column() > 0)
                flags |= Qt::ItemIsEditable;
            return flags;
        }

        void ModelAssBodySection::clear() {
            items.clear();
            this->beginResetModel();
            this->endResetModel();
        }
                
        void ListModel::init(const std::vector<std::string>& values) {
			m_data.clear();
            //m_data.append("Add");
            if (values.size() > 0) {
                for (auto const& cur : values)
                    m_data.append(QString::fromStdString(cur));
            }
            if (m_data.indexOf("Add") == 0) {
                m_data.removeAll("Add");
                m_data.sort();
                m_data.insert(0, "Add");
            }  
			//emit dataChanged();
		}

		int ListModel::getindex(QString const& value) {
			if (m_data.contains(value)) {
				return m_data.indexOf(value);
			}
			else return 0;
		}

        ModelBodySectionSourceTargetItem::ModelBodySectionSourceTargetItem(std::string const& dimName, AnthropoDimensionType const& dimType, std::string const& nameComp, double value)
			: m_nameDimension(QString::fromStdString(dimName))
            , m_typeDimension(QString::fromStdString(AnthropoDimensionType_str[(unsigned int)dimType]))
            , m_nameComp(QString::fromStdString(nameComp))
			, m_valueSource(value)
            , m_valueTarget(value)
		{}

        ModelBodySectionSourceTargetItem::ModelBodySectionSourceTargetItem(std::string const& dimName, AnthropoDimensionType const& dimType, std::string const& nameComp, double value, double valuetarget)
            : m_nameDimension(QString::fromStdString(dimName))
            , m_typeDimension(QString::fromStdString(AnthropoDimensionType_str[(unsigned int)dimType]))
            , m_nameComp(QString::fromStdString(nameComp))
            , m_valueSource(value)
            , m_valueTarget(valuetarget)
        {}
        
        ModelBodyLengthSourceTargetItem::ModelBodyLengthSourceTargetItem(std::string const& dimName, std::string const& nameComp, double value)
            : m_nameDimension(QString::fromStdString(dimName))
            , m_nameComp(QString::fromStdString(nameComp))
            , m_valueSource(value)
            , m_valueTarget(value)
        {}

        ModelBodyLengthSourceTargetItem::ModelBodyLengthSourceTargetItem(std::string const& dimName, std::string const& nameComp, double value, double valuetarget)
            : m_nameDimension(QString::fromStdString(dimName))
            , m_nameComp(QString::fromStdString(nameComp))
            , m_valueSource(value)
            , m_valueTarget(valuetarget)
        {}
        
        int BodyDimensionSourceTargetTable::columnCount(const QModelIndex &parent) const {
			Q_UNUSED(parent);
			return noOfColumns;
		}

		int BodyDimensionSourceTargetTable::rowCount(const QModelIndex &parent) const {
			Q_UNUSED(parent);
			return items.count();
		}

		QVariant BodyDimensionSourceTargetTable::data(const QModelIndex &index, int role) const {
			switch (role) {
			case NameDimRole: return items[index.row()]->m_nameDimension;
			case TypeDimRole: return items[index.row()]->m_typeDimension;
            case NameSectionRole: return items[index.row()]->m_nameComp;
            case ValueSourceRole: return items[index.row()]->m_valueSource;
            case ValueTargetRole: 
            default:
                return items[index.row()]->m_valueTarget;
			}
		}

		QHash<int, QByteArray> BodyDimensionSourceTargetTable::roleNames() const {
			QHash<int, QByteArray> roles;
			roles[NameDimRole] = "NameDimRole";
			roles[TypeDimRole] = "TypeDimRole";
			roles[NameSectionRole] = "NameSectionRole";
            roles[ValueSourceRole] = "ValueSourceRole";
            roles[ValueTargetRole] = "ValueTargetRole";
			return roles;
		}

		bool BodyDimensionSourceTargetTable::setData(const QModelIndex &index, const QVariant &value, int role) {
			switch (role) {
			case NameDimRole: items[index.row()]->m_nameDimension = value.toString(); break;
			case TypeDimRole: items[index.row()]->m_typeDimension = value.toString(); break;
            case NameSectionRole: items[index.row()]->m_nameComp = value.toString(); break;
            case ValueSourceRole: items[index.row()]->m_valueSource = value.toDouble(); break;
            case ValueTargetRole: items[index.row()]->m_valueTarget = value.toDouble(); break;
			}
			emit dataChanged(index, index);
			return true;
		}

        bool BodyDimensionSourceTargetTable::setData(int row, int column, const QVariant value)
        {
            bool spy = false;
            int role = Qt::UserRole + 1 + column;
            if (setData(index(row, 0), value, role)) {
                spy = true;
                QString curDimension = items.at(row)->m_nameDimension;
                for (int n = 0; n < items.size(); n++) {
                    if (items.at(n)->m_nameDimension == curDimension && n != row)
                        spy = setData(index(n, 0), value, role);
                    if (!spy) return spy;
                }
            }
            return spy;
        }


        void BodyDimensionSourceTargetTable::construct(anthropometricmodel::AnthropoModel& personalizer, std::string const& type) {
            items.clear();
            this->beginResetModel();
            std::set<std::string> const listdim = personalizer.listAnthropoBodyDimension();
            for (auto const& dim : listdim) {
                if ((BodySectionPersonalizing::isSegmentDimensionType(personalizer.getAnthropoBodyDimension(dim)->getType()) && (type == "segment")) ||
                    (!BodySectionPersonalizing::isSegmentDimensionType(personalizer.getAnthropoBodyDimension(dim)->getType()) && (type == "section")))  {
                    std::string const& refsection = personalizer.getAnthropoBodyDimension(dim)->getReferenceAnthropoComponent();
                    AnthropoDimensionType const& type = personalizer.getAnthropoBodyDimension(dim)->getType();
                    double value = personalizer.getAnthropoBodyDimension(dim)->getValue(&Context::instance().project().model());
                    double const& targetvalue = personalizer.getAnthropoBodyDimension(dim)->getTargetValue();
                    ModelBodySectionSourceTargetItem* tmp = new ModelBodySectionSourceTargetItem(dim, type, refsection, value, targetvalue);
                    items.append(tmp);
                }
            }
            this->endResetModel();
        }

        Qt::ItemFlags BodyDimensionSourceTargetTable::flags(const QModelIndex &index) const {
            Qt::ItemFlags flags = QAbstractItemModel::flags(index);
            if (index.column() > 0)
                flags |= Qt::ItemIsEditable;
            return flags;
		}

		void BodyDimensionSourceTargetTable::clear() {
			items.clear();
			this->beginResetModel();
			this->endResetModel();
		}

        BodySectionPersonalizing::BodySectionPersonalizing()
            : m_anthropoModel(Context::instance().project().anthropoModel())
            , m_hbmlandmarks(new ListModel())
            , m_hbmskinentities(new ListModel())
            , m_hbmcontrolpoints(new ListModel())
            , m_antrhopoTree(new AnthropoTree())
            , m_antrhopoTreeProxy(new AnthropoTreeProxy())
            , m_modelBodySegment(new ModelTable())
            , m_listBodySegment(new ListModel())
            , m_lislandmarkprox(new ModelTable())
            , m_lislandmarkdist(new ModelTable())
            , m_modelBodysection(new ModelTable())
            , m_listBodysection(new ListModel())
            //, m_listAnthropoSection(new ListModel())
            //, m_listAnthropoSegment(new ListModel())
            , m_skinregion(new ModelTable())
            , m_modelBodydim(new ModelTableCombo())
            , m_modelDimensionSegment(new ModelTableCombo())
            , m_modelDimensionSection(new ModelTableCombo())
            , m_BodySectionSourceTarget(new BodyDimensionSourceTargetTable())
            , m_BodyLengthSourceTarget(new BodyDimensionSourceTargetTable())
            , m_currentComponent("")
            , m_currentBodySegment("")
            , m_currentBodysection("")
            , m_currentBodydim("")
        {
            m_anthroDisplay = std::make_shared<AnthropoModelDisplay>();
            m_anthroDisplay->init(m_anthropoModel.getKrigingInterfaceGeodesic(), m_anthropoModel.getKrigingInterfaceEuclid(), &Context::instance().display());
            m_antrhopoTree->update();
            m_antrhopoTreeProxy->setSourceModel(m_antrhopoTree);
            m_antrhopoTreeProxy->setSortRole(AnthropoTree::DisplayRoles::NameRole);
            m_antrhopoTreeProxy->setDynamicSortFilter(true);
            m_antrhopoTreeProxy->sort(0);
			//signals related to hbm/model status
            connect(&Context::instance(), &Context::visDataLoaded, this, &BodySectionPersonalizing::InitModuleData);
            connect(&Context::instance(), &Context::modelUpdated, this, &BodySectionPersonalizing::InitModuleData);

            //coonect model signals to properties changed signals
			connect(this->m_hbmlandmarks, &ListModel::dataChanged, this, &BodySectionPersonalizing::hbmlandmarksChanged);
			connect(this->m_hbmskinentities, &ListModel::dataChanged, this, &BodySectionPersonalizing::hbmskinentitiesChanged);
            connect(this->m_hbmcontrolpoints, &ListModel::dataChanged, this, &BodySectionPersonalizing::hbmcontrolpointsChanged);
			
            //connect(this, &BodySectionPersonalizing::currentComponentChanged, this, &BodySectionPersonalizing::anthropoModelChanged);

            connect(this, &BodySectionPersonalizing::modelBodySegmentChanged, this, &BodySectionPersonalizing::listBodySegmentChanged);
            connect(this, &BodySectionPersonalizing::modelBodySegmentChanged, this, &BodySectionPersonalizing::currentBodySegmentChanged);
            //connect(this, &BodySectionPersonalizing::modelBodySegmentChanged, this, &BodySectionPersonalizing::modelBodydimChanged);
            connect(this, &BodySectionPersonalizing::modelBodySegmentChanged, this, &BodySectionPersonalizing::modelDimensionSegmentChanged);
            connect(this, &BodySectionPersonalizing::currentBodySegmentChanged, this, &BodySectionPersonalizing::anthropoModelChanged);
            connect(this, &BodySectionPersonalizing::currentBodySegmentChanged, this, &BodySectionPersonalizing::lislandmarkdistChanged);
            connect(this, &BodySectionPersonalizing::currentBodySegmentChanged, this, &BodySectionPersonalizing::lislandmarkproxChanged);


            connect(this, &BodySectionPersonalizing::modelBodysectionChanged, this, &BodySectionPersonalizing::listBodysectionChanged);
            connect(this, &BodySectionPersonalizing::modelBodysectionChanged, this, &BodySectionPersonalizing::currentBodySectionChanged);
            //connect(this, &BodySectionPersonalizing::modelBodysectionChanged, this, &BodySectionPersonalizing::modelBodydimChanged);
            connect(this, &BodySectionPersonalizing::modelBodysectionChanged, this, &BodySectionPersonalizing::modelDimensionSectionChanged);
            connect(this, &BodySectionPersonalizing::currentBodySectionChanged, this, &BodySectionPersonalizing::anthropoModelChanged);
            connect(this, &BodySectionPersonalizing::currentBodySectionChanged, this, &BodySectionPersonalizing::optionMinMaxWidthChanged);
            connect(this, &BodySectionPersonalizing::currentBodySectionChanged, this, &BodySectionPersonalizing::optionMinMaxDepthChanged);
            connect(this, &BodySectionPersonalizing::currentBodySectionChanged, this, &BodySectionPersonalizing::optionAngularPositionChanged);
            connect(this, &BodySectionPersonalizing::currentBodySectionChanged, this, &BodySectionPersonalizing::skinRegionChanged);
            connect(this, &BodySectionPersonalizing::currentBodySectionChanged, this, &BodySectionPersonalizing::anglerotationaxeChanged);
            connect(this, &BodySectionPersonalizing::currentBodySectionChanged, this, &BodySectionPersonalizing::angletiltChanged);
            connect(this, &BodySectionPersonalizing::currentBodySectionChanged, this, &BodySectionPersonalizing::optionCenterChanged);
            connect(this, &BodySectionPersonalizing::currentBodySectionChanged, this, &BodySectionPersonalizing::positionChanged);
            connect(this, &BodySectionPersonalizing::currentBodySectionChanged, this, &BodySectionPersonalizing::bodySegmentChanged);

            connect(this, &BodySectionPersonalizing::modelDimensionSectionChanged, this, &BodySectionPersonalizing::currentBodyDimChanged);
            connect(this, &BodySectionPersonalizing::modelDimensionSegmentChanged, this, &BodySectionPersonalizing::currentBodyDimChanged);
            connect(this, &BodySectionPersonalizing::modelDimensionSectionChanged, this, &BodySectionPersonalizing::bodySectionSourceTargetChanged);
            connect(this, &BodySectionPersonalizing::modelDimensionSegmentChanged, this, &BodySectionPersonalizing::bodySegmentSourceTargetChanged);
            connect(this, &BodySectionPersonalizing::currentBodyDimChanged, this, &BodySectionPersonalizing::anthropoModelChanged);
            connect(this, &BodySectionPersonalizing::bodySectionSourceTargetChanged, this, &BodySectionPersonalizing::currentBodyDimChanged);
            connect(this, &BodySectionPersonalizing::bodySegmentSourceTargetChanged, this, &BodySectionPersonalizing::currentBodyDimChanged);

            connect(this, &BodySectionPersonalizing::currentBodyDimChanged, this, &BodySectionPersonalizing::resetKrigingInterface);

            // connection signal to update GUI
                        
            connect(this, &BodySectionPersonalizing::optionScaleSkeletonChanged, this, &BodySectionPersonalizing::targetHeightChanged);

            m_anthropoModel.setModel(&Context::instance().project().model());
            m_anthropoModel.setOptionScaleSkeleton(anthropometricmodel::OptionScaleSkeleton::CONTROLPOINT_SET);
        }

        BodySectionPersonalizing::~BodySectionPersonalizing() {
            //clear body segment
            if (m_hbmlandmarks != nullptr) {
                m_hbmlandmarks->clear();
                delete m_hbmlandmarks;
            }
            if (m_modelBodySegment != nullptr) {
                m_modelBodySegment->clear();
                delete m_modelBodySegment;
            }
            if (m_listBodySegment != nullptr) {
                m_listBodySegment->clear();
                delete m_listBodySegment;
            }
            //clear body section
            if (m_hbmskinentities != nullptr) {
                m_hbmskinentities->clear();
                delete m_hbmskinentities;
            }
            if (m_listBodysection != nullptr) {
                m_listBodysection->clear();
                delete m_listBodysection;
            }
            if (m_modelBodysection != nullptr) {
                m_modelBodysection->clear();
                delete m_modelBodysection;
            }
            //clear body dim
            if (m_modelBodydim != nullptr) {
                m_modelBodydim->clear();
                delete m_modelBodydim;
            } 
            if (m_modelDimensionSegment != nullptr) {
                m_modelDimensionSegment->clear();
                delete m_modelDimensionSegment;
            }           
            if (m_modelDimensionSection != nullptr) {
                m_modelDimensionSection->clear();
                delete m_modelDimensionSection;
            }


            //kriging
            if (m_hbmcontrolpoints != nullptr) {
                m_hbmcontrolpoints->clear();
                delete m_hbmcontrolpoints;
            }
		}

        void BodySectionPersonalizing::resetKrigingInterface()
        {
            toggleBonePreview(false);
            toggleSkinPreview(false);
            m_anthropoModel.resetKrigingInterface();
            m_anthroDisplay->setBonePreviewValid(false);
            m_anthroDisplay->setSkinPreviewValid(false);
            emit krigingReset();
        }

		QStringList BodySectionPersonalizing::hbmlandmarks() const {
			return m_hbmlandmarks->data();
		}

		QStringList BodySectionPersonalizing::hbmskinentities() const {
			return m_hbmskinentities->data();
		}

        QStringList BodySectionPersonalizing::hbmcontrolpoints() const {
            return m_hbmcontrolpoints->data();
        }

        void BodySectionPersonalizing::InitModuleData() {
            if (Context::instance().hasModel()) {
                m_modelBodySegment->clear();
                m_modelBodydim->clear();
                m_modelBodysection->clear();
                void(*initModuleDataWrapper)(piper::anthropoPersonalizing::BodySectionPersonalizing*, void (BodySectionPersonalizing::*)())
                    = &piper::wrapClassMethodCall < BodySectionPersonalizing, void (BodySectionPersonalizing::*)() > ;

                Context::instance().performAsynchronousOperation(std::bind(initModuleDataWrapper,
                    this, &piper::anthropoPersonalizing::BodySectionPersonalizing::doInitModuleData),
                    false, false, false, false, false);
            }
            else {
                m_hbmlandmarks->clear();
                m_hbmskinentities->clear();
                m_hbmcontrolpoints->clear();
                m_currentComponent = "";
                m_currentBodydim = "";
                m_currentBodySegment = "";
                m_currentBodysection = "";
                // clean model
                m_modelBodySegment->clear();
                m_modelBodydim->clear();
                m_modelDimensionSegment->clear();
                m_modelDimensionSection->clear();
                m_modelBodysection->clear();
                //
                //
                updateModuleGUI();
                Context::instance().display().Refresh();
            }
        }
        
        void BodySectionPersonalizing::doInitModuleData() {
            pInfo() << INFO << "Module Initialisation.";
            //pInfo() << INFO << "Initialisation of body section module.";
            // init list hbm landmarks
            setOperationSignals(true, true, false);
            hbm::Metadata::LandmarkCont const& landmarks = Context::instance().project().model().metadata().landmarks();
            std::vector<std::string> listlandmarks;
			listlandmarks.push_back("Add");
			for (auto const& cur : landmarks)
				listlandmarks.push_back(cur.first);
			m_hbmlandmarks->init(listlandmarks);
			// init skin entities from hbm
			std::vector<std::string> listskins;
            listskins.push_back("Add");
            hbm::Metadata::EntityCont const& entities = Context::instance().project().model().metadata().entities();
			for (auto const& cur : entities) {
				if (anatomydb::isSkin(cur.first))
					listskins.push_back(cur.first);
			}
            m_hbmskinentities->init(listskins);
            // init list of set of control ponts from hbm metadata
            hbm::Metadata::InteractionControlPointCont const& controlpoints = Context::instance().project().model().metadata().interactionControlPoints();
            std::vector<std::string> listcontrolpoints;
            listcontrolpoints.push_back(" ");
            for (auto const& cur : controlpoints)
                    listcontrolpoints.push_back(cur.first);
            m_hbmcontrolpoints->init(listcontrolpoints);
            // init current
            m_currentComponent = "";
            m_currentBodydim = "";
            m_currentBodySegment = "";
            m_currentBodysection = "";
            // clean model
            m_anthropoModel.resetModel();
       }

        void BodySectionPersonalizing::importAnthropoModel(QUrl filename){
            if (Context::instance().hasModel()) {
                setOperationSignals(true, true, false);
                void(*importAnthropoModelWrapper)(piper::anthropoPersonalizing::BodySectionPersonalizing*, void (BodySectionPersonalizing::*)(std::string const&), std::string const&)
                    = &piper::wrapClassMethodCall < BodySectionPersonalizing, void (BodySectionPersonalizing::*)(std::string const&), std::string const& > ;
                Context::instance().performAsynchronousOperation(std::bind(importAnthropoModelWrapper, this,
                    &BodySectionPersonalizing::doImportAnthropoModel, filename.toLocalFile().toStdString()),
                    false, false, false, false, false);
            }
            else {
                pCritical() << QStringLiteral("No model is present: can not import a body section file.");
            }
        }

        void BodySectionPersonalizing::exportAnthropoModel(QUrl filename) {
            setOperationSignals(false, false, false);
            void(*exportAnthropoModelWrapper)(piper::anthropoPersonalizing::BodySectionPersonalizing*, void (BodySectionPersonalizing::*)(std::string const&)const, std::string const&)
                = &piper::wrapClassMethodCall<BodySectionPersonalizing, void (BodySectionPersonalizing::* )(std::string const&) const, std::string const&>;
            Context::instance().performAsynchronousOperation(std::bind(exportAnthropoModelWrapper, this,
                &BodySectionPersonalizing::doExportAnthropoModel, filename.toLocalFile().toStdString()),
                false, false, false, false, false);
        }

        void BodySectionPersonalizing::doExportAnthropoModel(std::string const& filename) const {
            pInfo() << START << "export Body Section file";
            m_anthropoModel.write(filename);
            pInfo() << DONE;
        }

        void BodySectionPersonalizing::doImportAnthropoModel(std::string const& filename) {
            //init();
            pInfo() << START << "Read Anthropometric Model file";
            validateXml(filename);

            try {
                m_anthropoModel.read(filename);
                std::set<std::string> const& listing = m_anthropoModel.listAnthropoBodySection();
                std::set<std::string> const& listingsegment = m_anthropoModel.listAnthropoBodySegment();

                std::string msgseg;
                if (listingsegment.size() > 0) {
                    for (auto const& cur : listingsegment)
                        msgseg = msgseg + cur + " - ";
                }
                else msgseg = " No body segment defined.";
                pInfo() << INFO << "Body Segments : " << msgseg;

                std::string msg;
                if (listing.size() > 0) {
                    for (auto const& cur : listing)
                        msg = msg + cur + " - ";
                }
                else msg = " No body section defined.";
                pInfo() << INFO << "Body Sections : " << msg;

                //determine value of ANSUR dim
                std::set<std::string> const listingdim = m_anthropoModel.listAnthropoBodyDimension();
                std::string msgdim;
                if (listing.size() > 0) {
                    for (auto const& cur : listing)
                        msgdim = msgdim + cur + " - ";
                }
                else msgdim = " No body Dimension defined.";
                pInfo() << INFO << "Body Dimensions : " << msgdim;
                m_anthropoModel.setOptionScaleSkeleton(anthropometricmodel::OptionScaleSkeleton::CONTROLPOINT_SET);
                pInfo() << DONE;

                m_anthropoModel.sourcesReset();
                updateModuleGUI();
            }
            catch (std::exception const& e) {
                m_anthropoModel.clearAnthropoModel();
                pCritical() << "Reading Anthropomodel: " << e.what();
            }
        }

        AnthropoTreeProxy* BodySectionPersonalizing::anthropoTree() const {
            m_antrhopoTree->update();
            return m_antrhopoTreeProxy;
        }

        ModelTable* BodySectionPersonalizing::modelBodySegment() const {
            m_modelBodySegment->clear();
            m_modelBodySegment->construct(m_anthropoModel.listAnthropoBodySegment());
            return m_modelBodySegment;
        }

		ModelTable* BodySectionPersonalizing::modelBodysection() const {
            m_modelBodysection->clear();
            m_modelBodysection->construct(m_anthropoModel.listAnthropoBodySection());
			return m_modelBodysection;
		}

        ModelTable* BodySectionPersonalizing::lislandmarkprox() const {
            m_lislandmarkprox->clear();
            if (m_currentBodySegment.size() > 0)
                m_lislandmarkprox->construct(m_anthropoModel.getAnthropoBodySegment(m_currentBodySegment)->getProxLandmarks());
            return m_lislandmarkprox;
        }

        ModelTable* BodySectionPersonalizing::lislandmarkdist() const {
            m_lislandmarkdist->clear();
            if (m_currentBodySegment.size() > 0)
                m_lislandmarkdist->construct(m_anthropoModel.getAnthropoBodySegment(m_currentBodySegment)->getDistLandmarks());
            return m_lislandmarkdist;
        }

        ModelTable* BodySectionPersonalizing::skinRegion() const {
            m_skinregion->clear();
            if (m_currentBodysection.size() > 0)
                m_skinregion->construct(m_anthropoModel.getAnthropoBodySection(m_currentBodysection)->getSkinEntity());
            return m_skinregion;
        }

        ModelTableCombo* BodySectionPersonalizing::modelBodydim() {
            m_modelBodydim->clear();
            std::set< std::string> list = m_anthropoModel.listAnthropoBodyDimension();
            std::vector<std::string> dimname, dimref;
            std::vector<AnthropoDimensionType> dim;
            for (auto const& cur : list) {
                dimname.push_back(cur);
                dimref.push_back(m_anthropoModel.getAnthropoBodyDimension(cur)->getReferenceAnthropoComponent());
                dim.push_back(m_anthropoModel.getAnthropoBodyDimension(cur)->getType());
            }
            m_modelBodydim->construct(dimname, dim, dimref);
            return m_modelBodydim;
        }

        ModelTableCombo* BodySectionPersonalizing::modelDimensionSegment() {
            m_modelDimensionSegment->clear();
            std::set< std::string> const& list = m_anthropoModel.listAnthropoBodyDimension();
            std::vector<std::string> dimname, dimref;
            std::vector<AnthropoDimensionType> dim;
            for (auto const& cur : list) {
                if (isSegmentDimensionType(m_anthropoModel.getAnthropoBodyDimension(cur)->getType())) {
                    dimname.push_back(cur);
                    dimref.push_back(m_anthropoModel.getAnthropoBodyDimension(cur)->getReferenceAnthropoComponent());
                    dim.push_back(m_anthropoModel.getAnthropoBodyDimension(cur)->getType());
                }
            }
            m_modelDimensionSegment->construct(dimname, dim, dimref);
            return m_modelDimensionSegment;
        }
        
        ModelTableCombo* BodySectionPersonalizing::modelDimensionSection() {
            m_modelDimensionSection->clear();
            std::set< std::string> const& list = m_anthropoModel.listAnthropoBodyDimension();
            std::vector<std::string> dimname, dimref;
            std::vector<AnthropoDimensionType> dim;
            for (auto const& cur : list) {
                if (!isSegmentDimensionType(m_anthropoModel.getAnthropoBodyDimension(cur)->getType())) {
                    dimname.push_back(cur);
                    dimref.push_back(m_anthropoModel.getAnthropoBodyDimension(cur)->getReferenceAnthropoComponent());
                    dim.push_back(m_anthropoModel.getAnthropoBodyDimension(cur)->getType());
                }
            }
            m_modelDimensionSection->construct(dimname, dim, dimref);
            return m_modelDimensionSection;
        }

        ModelAssBodySection* BodySectionPersonalizing::modelAnthropoComp(QString const& dimname) const {
            ModelAssBodySection* m_modelAnthropoComp = new ModelAssBodySection();
            m_modelAnthropoComp->clear();
            if (dimname.size() > 0) {
                m_modelAnthropoComp->construct(m_anthropoModel.getAnthropoBodyDimension(dimname.toStdString())->getAnthropoComponent());
            }
            return m_modelAnthropoComp;
        }

		QStringList BodySectionPersonalizing::listBodysection() {
            m_listBodysection->clear();
            std::vector<std::string> vlist;
            vlist.push_back("Select");
            std::set<std::string> const& vbodysection = m_anthropoModel.listAnthropoBodySection();
            vlist.insert(vlist.end(), vbodysection.begin(), vbodysection.end());
            m_listBodysection->init(vlist);
            return m_listBodysection->data();
        }

        QStringList BodySectionPersonalizing::listBodySegment() {
            m_listBodySegment->clear();
            std::vector<std::string> vlist;
            vlist.push_back("Select");
            std::set<std::string> const& vbodysection = m_anthropoModel.listAnthropoBodySegment();
            vlist.insert(vlist.end(), vbodysection.begin(), vbodysection.end());
            m_listBodySegment->init(vlist);
            return m_listBodySegment->data();
        }

        QString BodySectionPersonalizing::currentComponent() const {
            return QString::fromStdString(m_currentComponent);
        }

        QString BodySectionPersonalizing::currentComponentType() const {
            if (m_anthropoModel.hasAnthropoComponent(m_currentComponent))
                return QString::fromStdString(AnthropoComponentType_str.at(m_anthropoModel.getAnthropoComponent(m_currentComponent)->type()));
            else
                return "";
        }

        QString BodySectionPersonalizing::currentBodySection() const {
            return QString::fromStdString(m_currentBodysection);
        }

        QString BodySectionPersonalizing::currentBodySegment() const {
            return QString::fromStdString(m_currentBodySegment);
        }

        void BodySectionPersonalizing::setCurrentBodySection(QString const& sectionname) {
            if (m_currentBodysection != sectionname.toStdString()) {
                m_currentBodysection = sectionname.toStdString();
                emit currentBodySectionChanged();
            }
        }

        void BodySectionPersonalizing::setCurrentComponent(QString const& componentname) {
            if (m_currentComponent != componentname.toStdString()) {
                m_currentComponent = componentname.toStdString();
                emit currentComponentChanged();
            }
        }

        void BodySectionPersonalizing::setCurrentComponentType(QString const& componenttype) {
            //if (m_currentComponent != componentname.toStdString()) {
            //    m_currentComponent = componentname.toStdString();
            //    emit currentComponentChanged();
            //}
        }

        void BodySectionPersonalizing::setCurrentBodySegment(QString const& segmentname) {
            if (m_currentBodySegment != segmentname.toStdString()) {
                m_currentBodySegment = segmentname.toStdString();
                emit currentBodySegmentChanged();
            }
        }
        
        bool BodySectionPersonalizing::renameComponent(QString const& oldname, QString const& newname) {
            if (oldname != newname && m_anthropoModel.hasAnthropoComponent(oldname.toStdString()) && !m_anthropoModel.hasAnthropoComponent(newname.toStdString())) {
                m_anthropoModel.renameAnthropoComponent(m_anthropoModel.getAnthropoComponent(oldname.toStdString())->type(), oldname.toStdString(), newname.toStdString());
                m_currentComponent = newname.toStdString();
                std::set<std::string> const& rootcomponent = m_anthropoModel.getRootComponentName();
                emit this->anthropoModelChanged();
                return true;
            }
            else return false;
        }

        bool BodySectionPersonalizing::renameBodydim(QString const& oldname, QString const& newname) {
            if (oldname != newname && m_anthropoModel.hasAnthropoBodyDimension(oldname.toStdString()) && !m_anthropoModel.hasAnthropoBodyDimension(newname.toStdString())) {
                m_anthropoModel.renameAnthropoComponent(AnthropoComponentType::DIMENSION, oldname.toStdString(), newname.toStdString());
                m_currentBodydim = newname.toStdString();
                if (isSegmentDimensionType(m_anthropoModel.getAnthropoBodyDimension(m_currentBodydim)->getType()))
                    emit this->modelDimensionSegmentChanged();
                else
                    emit this->modelDimensionSectionChanged();
                //emit this->modelBodydimChanged();
                return true;
            }
            else return false;
        }

        void BodySectionPersonalizing::deleteComponent(QString const& compname) {
            if (m_anthropoModel.hasAnthropoComponent(compname.toStdString())) {
                AnthropoComponentType typecomp = m_anthropoModel.getAnthropoComponent(compname.toStdString())->type();
                m_anthropoModel.deleteAnthropoComponent(typecomp, compname.toStdString());
                emit currentComponentDeleted();
                setCurrentComponent(QString(""));
                if (typecomp == AnthropoComponentType::SEGMENT)
                    emit modelBodySegmentChanged();
                else
                    emit modelBodysectionChanged();
            }
        }

        void BodySectionPersonalizing::deleteComponentAndChild(QString const& compname) {
            if (m_anthropoModel.hasAnthropoComponent(compname.toStdString())) {
                AnthropoComponentType typecomp = m_anthropoModel.getAnthropoComponent(compname.toStdString())->type();
                std::set<AbstractAnthropoComponentNode*> children = m_anthropoModel.getAnthropoComponent(compname.toStdString())->getChildren();
                std::vector<std::string> childnames;
                for (auto & child : children)
                    childnames.push_back(child->name());
                for (auto & child : childnames) {
                    deleteComponentAndChild( QString::fromStdString(child));
                }
                setCurrentComponent(compname);
                m_anthropoModel.deleteAnthropoComponent(typecomp, compname.toStdString()); 
                emit currentComponentDeleted();
                setCurrentComponent(QString(""));
                if (typecomp == AnthropoComponentType::SEGMENT)
                    emit modelBodySegmentChanged();
                else
                    emit modelBodysectionChanged();
            }
        }

        void BodySectionPersonalizing::deleteBodydim(QString const& sectionname) {
            if (isSegmentDimensionType(m_anthropoModel.getAnthropoBodyDimension(m_currentBodydim)->getType())) {
                m_currentBodydim = "";
                m_anthropoModel.deleteAnthropoComponent(AnthropoComponentType::DIMENSION, sectionname.toStdString());
                emit this->modelDimensionSegmentChanged();
            }
            else {
                m_currentBodydim = "";
                m_anthropoModel.deleteAnthropoComponent(AnthropoComponentType::DIMENSION, sectionname.toStdString());
                emit this->modelDimensionSectionChanged();
            }
        }

        bool BodySectionPersonalizing::newBodySegment(QString const& segmentname) {
            if (!m_anthropoModel.hasAnthropoComponent(segmentname.toStdString())) {
                m_anthropoModel.newAnthropoComponent(AnthropoComponentType::SEGMENT, segmentname.toStdString());
                emit this->modelBodySegmentChanged();
                return true;
            }
            else
                return false;
        }
        
        bool BodySectionPersonalizing::newBodysection(QString const& sectionname) {
            if (!m_anthropoModel.hasAnthropoComponent(sectionname.toStdString())) {
                m_anthropoModel.newAnthropoComponent(AnthropoComponentType::SECTION, sectionname.toStdString());
                //m_currentBodysection = sectionname.toStdString();
                emit this->modelBodysectionChanged();
                return true;
            }
            else
                return false;
		}

        bool BodySectionPersonalizing::newBodydim(QString const& dimname, QString const& type) {
            if (!m_anthropoModel.hasAnthropoBodyDimension(dimname.toStdString())) {
                m_anthropoModel.newAnthropoComponent(AnthropoComponentType::DIMENSION, dimname.toStdString());
                m_anthropoModel.getAnthropoBodyDimension(dimname.toStdString())->setType(type.toStdString());
                setCurrentComponent(dimname);
                if (isSegmentDimensionType(m_anthropoModel.getAnthropoBodyDimension(m_currentBodydim)->getType()))
                    emit this->modelDimensionSegmentChanged();
                else
                    emit this->modelDimensionSectionChanged();
                return true;
            }
            else return false;
        }

		void BodySectionPersonalizing::setCurrentBodyDim(QString const& dimname) {
            if (m_currentBodydim != dimname.toStdString()) {
                m_currentBodydim = dimname.toStdString();
                emit this->currentBodyDimChanged();
            }
        }

        void BodySectionPersonalizing::setBodydimType(QString const& dimname, QString const& dimtype) {
            AnthropoBodyDimension* dimension = m_anthropoModel.getAnthropoBodyDimension(dimname.toStdString());
            if (!dimension->setType(AnthropoBodyDimension::AnthropoBodyDimensionTypefromString(dimtype.toStdString()))) {
                pInfo() << WARNING << "The type of dimension " << dimname.toStdString() << " was not modified.It will overconstrained at least one component in the model.";
                return;
            }
            if (isSegmentDimensionType(m_anthropoModel.getAnthropoBodyDimension(m_currentBodydim)->getType()))
                emit this->modelDimensionSegmentChanged();
            else
                emit this->modelDimensionSectionChanged();
            return;
        }

        bool BodySectionPersonalizing::setBodydimRef(QString const& dimname, QString const& dimref) {
            if ((isSegmentDimensionType(m_anthropoModel.getAnthropoBodyDimension(dimname.toStdString())->getType()) && m_anthropoModel.hasAnthropoBodySegment(dimref.toStdString())) ||
                (!isSegmentDimensionType(m_anthropoModel.getAnthropoBodyDimension(dimname.toStdString())->getType()) && m_anthropoModel.hasAnthropoBodySection(dimref.toStdString()))) {
                if (!m_anthropoModel.getAnthropoBodyDimension(dimname.toStdString())->setReferenceAnthropoComponent(
                    m_anthropoModel.getAnthropoComponent(dimref.toStdString()))) {
                    pInfo() << WARNING << "The component " << dimref.toStdString() << " was not added in current dimensions.It will be overconstrained if the dimension " << dimname.toStdString() << " is considered";
                    return false;

                }
                if (m_anthropoModel.hasAnthropoBodySegment(dimref.toStdString())) {
                    emit this->modelDimensionSegmentChanged();
                }
                else {
                    emit this->modelDimensionSectionChanged();
                }
                return true;
            }
            return false;
        }

        void BodySectionPersonalizing::removeBodydimRef(QString const& dimname) {
            m_anthropoModel.getAnthropoBodyDimension(dimname.toStdString())->removeReferenceAnthropoComponent();
            emit this->anthropoModelChanged();
        }

        void BodySectionPersonalizing::setAnthropoCompWeight(QString const& dimname, QString const& compname, const QVariant &weight) {
            std::map<AbstractAnthropoComponentNode*, double> const& bodydimmass = m_anthropoModel.getAnthropoBodyDimension(dimname.toStdString())->getAnthropoComponent();
            AbstractAnthropoComponentNode* componentptr = m_anthropoModel.getAnthropoComponent(compname.toStdString());
            if (bodydimmass.at(componentptr) != weight.toDouble()) {
                m_anthropoModel.getAnthropoBodyDimension(dimname.toStdString())->setAnthropoComponent(componentptr, weight.toDouble());
                emit this->anthropoModelChanged();
            }
        }

		bool BodySectionPersonalizing::optionCenter() const  {
            if (m_currentBodysection.size() > 0) {
                return m_anthropoModel.getAnthropoBodySection(m_currentBodysection)->hasControlPointatCenter();
            }
			else return false;
		}

		void BodySectionPersonalizing::setOptionCenter(const QVariant &value) {
			if (value == optionCenter())
				return;
            if (m_currentBodysection.size() > 0) {
                m_anthropoModel.getAnthropoBodySection(m_currentBodysection)->setControlPointatCenter(value.toBool());
                emit this->anthropoModelChanged();
            }
		}

        bool BodySectionPersonalizing::optionMinMaxWidth() const  {
            if (m_currentBodysection.size() > 0) {
                return m_anthropoModel.getAnthropoBodySection(m_currentBodysection)->hasControlPointatMinMaxWidth();
            }
            else return false;
        }

		void BodySectionPersonalizing::setOptionMinMaxWidth(const QVariant &value) {
			if (value == optionMinMaxWidth())
				return;
			if (m_currentBodysection.size() > 0) {
                m_anthropoModel.getAnthropoBodySection(m_currentBodysection)->setControlPointatMinMaxWidth(value.toBool());
                emit this->anthropoModelChanged();

            }
        }
        
        bool BodySectionPersonalizing::optionMinMaxDepth() const  {
            if (m_currentBodysection.size() > 0) {
                return m_anthropoModel.getAnthropoBodySection(m_currentBodysection)->hasControlPointatMinMaxDepth();
            }
            else return false;
        }

        void BodySectionPersonalizing::setOptionMinMaxDepth(const QVariant &value) {
			if (value == optionMinMaxDepth())
				return;
			if (m_currentBodysection.size() > 0) {
                m_anthropoModel.getAnthropoBodySection(m_currentBodysection)->setControlPointatMinMaxDepth(value.toBool());
                emit this->anthropoModelChanged();

            }
        }

        QString BodySectionPersonalizing::optionAngularPosition() const  {
            if (m_currentBodysection.size() > 0) {
                QString strvalues = angularPositiontoQstring(m_anthropoModel.getAnthropoBodySection(m_currentBodysection)->getcontrolPointsPosition());
                return strvalues;
            }
            else return "";
        }

		void BodySectionPersonalizing::setOptionAngularPosition(const QString &value) {
			if (value == optionAngularPosition())
				return;
			if (m_currentBodysection.size() > 0) {
                std::vector<double> newpos = angularPositiontoQstring(value);
                m_anthropoModel.getAnthropoBodySection(m_currentBodysection)->setcontrolPointsPosition(newpos);
                emit this->anthropoModelChanged();
            }
        }

        bool BodySectionPersonalizing::optionScaleSkeleton() const {
            return m_anthropoModel.getOptionScaleSkeleton() != OptionScaleSkeleton::NONE;
        }

        void BodySectionPersonalizing::setOptionScaleSkeleton(const QVariant &value) {
            if ((m_anthropoModel.getOptionScaleSkeleton() != OptionScaleSkeleton::NONE) == value.toBool())
                return;
            if (value.toBool())
                m_anthropoModel.setOptionScaleSkeleton(OptionScaleSkeleton::CONTROLPOINT_SET);
            else
                m_anthropoModel.setOptionScaleSkeleton(OptionScaleSkeleton::NONE);
            // option can not be set to true because of missing metdata, msg to the log
            if (value.toBool() && (m_anthropoModel.getOptionScaleSkeleton() == OptionScaleSkeleton::NONE)) {
                pCritical() << "Can not scale the skeleton because anthropometry metadata height is not defined in the model";
            }
            emit this->optionScaleSkeletonChanged();
            emit this->anthropoModelChanged();
        }

		double BodySectionPersonalizing::position() const  {
            if (m_currentBodysection.size() > 0) {
                return m_anthropoModel.getAnthropoBodySection(m_currentBodysection)->getPosition();
			}
			else return 0;
		}
		
		void BodySectionPersonalizing::setPosition(const double &value) {
			if (value == position())
				return;
			if (m_currentBodysection.size() > 0) {
                m_anthropoModel.getAnthropoBodySection(m_currentBodysection)->setPosition(value);
                emit this->anthropoModelChanged();
            }
		}

		QString BodySectionPersonalizing::bodySegment() const  {
            QString name = "";
            if (m_currentBodysection.size() > 0 && m_anthropoModel.getAnthropoComponent(m_currentBodysection)->getParent() != nullptr) {
                name = QString::fromStdString(m_anthropoModel.getAnthropoComponent(m_currentBodysection)->getParent()->name());
			}
            return name;
		}

        void BodySectionPersonalizing::setBodySegment(const QString &segmentname) {
            if (segmentname == bodySegment())
				return;
            if (m_currentBodysection.size() > 0) {
                if (m_anthropoModel.hasAnthropoBodySegment(segmentname.toStdString())) {
                    if (m_anthropoModel.getAnthropoComponent(m_currentBodysection)->hasParent())
                        m_anthropoModel.getAnthropoComponent(m_currentBodysection)->getParent()->removeChild(m_anthropoModel.getAnthropoComponent(m_currentBodysection));
                    m_anthropoModel.getAnthropoComponent(m_currentBodysection)->setParent(m_anthropoModel.getAnthropoComponent(segmentname.toStdString()));
                }
                emit this->anthropoModelChanged();
            }
		}
		
		double BodySectionPersonalizing::anglerotationaxe() const  {
            if (m_currentBodysection.size() > 0) {
                return m_anthropoModel.getAnthropoBodySection(m_currentBodysection)->getRotationAngleAxial();
            }
            else return 0.0;
        }

        void BodySectionPersonalizing::setAnglerotationaxe(const double &value) {
			if (value == anglerotationaxe())
				return;
			if (m_currentBodysection.size() > 0) {
                m_anthropoModel.getAnthropoBodySection(m_currentBodysection)->setRotationAngleAxial(value);
                emit this->anthropoModelChanged();
            }
        }

        double BodySectionPersonalizing::angletilt() const  {
            if (m_currentBodysection.size() > 0) {
                return m_anthropoModel.getAnthropoBodySection(m_currentBodysection)->getTiltangle();
            }
            else return 0.0;
        }

        void BodySectionPersonalizing::setAngletilt(const double &value) {
			if (value == angletilt())
				return;    
			if (m_currentBodysection.size() > 0) {
                m_anthropoModel.getAnthropoBodySection(m_currentBodysection)->setTiltangle(value);
                emit this->anthropoModelChanged();
            }
        }

  //      void BodySectionPersonalizing::updateBodysectioncontrolPoints() {
  //          if (m_currentBodysection.size() > 0) {
  //              m_anthropoModel.computeControlPoints(m_currentBodysection);
  //              emit this->anthropoModelChanged();
  //          }
		//}

        QString BodySectionPersonalizing::angularPositiontoQstring(std::vector<double> const& values) {
            std::stringstream ss;
            for (auto const& cur : values)
                ss << cur << ";";
            ss << std::endl;
            std::string out = ss.str();
            return QString::fromStdString(out);
        }

        std::vector<double> BodySectionPersonalizing::angularPositiontoQstring(QString const& valuestr) {
            std::vector<double> values;
            std::stringstream ss(valuestr.toStdString());
            double i;
            while (ss >> i) {
                values.push_back(i);
                if (ss.peek() == ';')
                    ss.ignore();
            }
            return values;
        }

        bool BodySectionPersonalizing::addAnthropoComp(QString const& nameBodydim, QString const& compname, const QVariant &weight) {
            AbstractAnthropoComponentNode* componentptr = m_anthropoModel.getAnthropoComponent(compname.toStdString());
            if (m_anthropoModel.getAnthropoBodyDimension(nameBodydim.toStdString())->setAnthropoComponent(componentptr, weight.toDouble())) {
                //  
                if (m_anthropoModel.hasAnthropoBodySegment(compname.toStdString()))
                    emit this->modelDimensionSegmentChanged();
                else
                    emit this->modelDimensionSectionChanged();
                return true;
            }
            else {
                pInfo() << WARNING << "The component " << compname.toStdString() << " was not added.It will be overconstrained if the dimension " << nameBodydim.toStdString() <<  " is considered";
                return false;
            }
        }

        void BodySectionPersonalizing::removeAnthropoComp(QString const& nameBodydim, QString const& compname) {
            m_anthropoModel.getAnthropoBodyDimension(nameBodydim.toStdString())->removeAnthropoComponent(compname.toStdString());
            if (isSegmentDimensionType(m_anthropoModel.getAnthropoBodyDimension(m_currentBodydim)->getType()))
                emit this->modelDimensionSegmentChanged();
            else
                emit this->modelDimensionSectionChanged();
		}

		void BodySectionPersonalizing::setProxLandmark(QString const& nameBodysegment, QString const& nameLand) {
            m_anthropoModel.getAnthropoBodySegment(nameBodysegment.toStdString())->addProxLandmarks(nameLand.toStdString());
            emit this->anthropoModelChanged();
            emit this->lislandmarkproxChanged();
        }

        void BodySectionPersonalizing::removeProxLandBodySegment(QString const& nameBodysegment, QString const& nameLand) {
            m_anthropoModel.getAnthropoBodySegment(nameBodysegment.toStdString())->removeProxLandmarks(nameLand.toStdString());        
            emit this->anthropoModelChanged();
            emit this->lislandmarkproxChanged();
        }

        void BodySectionPersonalizing::setDistLandmark(QString const& nameBodysegment, QString const& nameLand) {
            m_anthropoModel.getAnthropoBodySegment(nameBodysegment.toStdString())->addDistLandmarks(nameLand.toStdString());  
            emit this->anthropoModelChanged();
            emit this->lislandmarkdistChanged();
        }

        void BodySectionPersonalizing::removeDistLandBodySegment(QString const& nameBodysegment, QString const& nameLand) {
            m_anthropoModel.getAnthropoBodySegment(nameBodysegment.toStdString())->removeDistLandmarks(nameLand.toStdString());
            emit this->anthropoModelChanged();
            emit this->lislandmarkdistChanged();
        }


        void BodySectionPersonalizing::setSkinRegion(QString const& nameBodysection, QString const& nameskinregion) {
            m_anthropoModel.getAnthropoBodySection(nameBodysection.toStdString())->setSkinEntity(nameskinregion.toStdString());
            emit this->skinRegionChanged();
            emit this->anthropoModelChanged();
        }

        void BodySectionPersonalizing::removeskinregion(QString const& nameBodysection, QString const& nameskinregion) {
            m_anthropoModel.getAnthropoBodySection(nameBodysection.toStdString())->removeSkinEntity(nameskinregion.toStdString());
            emit this->anthropoModelChanged();
        }

		BodyDimensionSourceTargetTable* BodySectionPersonalizing::bodySectionSourceTarget() {
            m_BodySectionSourceTarget->clear();
            m_BodySectionSourceTarget->construct(m_anthropoModel, "section");
            return m_BodySectionSourceTarget;
		}

        BodyDimensionSourceTargetTable* BodySectionPersonalizing::bodySegmentSourceTarget() {
            m_BodyLengthSourceTarget->clear();
            m_BodyLengthSourceTarget->construct(m_anthropoModel, "segment");
            return m_BodyLengthSourceTarget;
        }
        		
        void BodySectionPersonalizing::loadTargets() {
            pInfo() << START << "Load anthropometricDimension targets";
			std::set<std::string> const listdim = m_anthropoModel.listAnthropoBodyDimension();
            // anthropometricDimension target
            std::vector<std::string> missing_dim;
            for (hbm::AnthropometricDimensionTarget const& bodysectiondimtarget : Context::instance().project().target().anthropometricDimension) {
                if (listdim.find(bodysectiondimtarget.name()) == listdim.end())
                    missing_dim.push_back(bodysectiondimtarget.name());
                else
                    m_anthropoModel.getAnthropoBodyDimension(bodysectiondimtarget.name())->setTargetValue(bodysectiondimtarget.value());
			}
            if (missing_dim.size() > 0) {
                std::string warnmsg;
                warnmsg += "No body dimension defined on HBM for the target ";
                for (auto const& curdim : missing_dim) {
                    warnmsg += curdim;
                    warnmsg += " ";
                }
                pInfo() << WARNING << warnmsg;
            }
            // load target height
            if (Context::instance().project().target().height.size() != 0) {
                m_anthropoModel.setTargetHeight(Context::instance().project().target().height.begin()->value());
                emit this->targetHeightChanged();
            }
            pInfo() << DONE;
            emit this->bodySectionSourceTargetChanged();
            emit this->bodySegmentSourceTargetChanged();
            emit this->anthropoModelChanged();

        }

        void BodySectionPersonalizing::loadTargetsFromFile(const QUrl& targetFile)
        {
            void(*loadTargetWrapper)(BodySectionPersonalizing*, void (BodySectionPersonalizing::*)(std::string const&), std::string const&)
                = &piper::wrapClassMethodCall<BodySectionPersonalizing, void (BodySectionPersonalizing::*)(std::string const&), std::string const&>;
            Context::instance().performAsynchronousOperation(
                std::bind(loadTargetWrapper, this, &BodySectionPersonalizing::doLoadTargetsFromFile, targetFile.toLocalFile().toStdString()),
                false, false, false, true, false);
        }

        void BodySectionPersonalizing::doLoadTargetsFromFile(std::string const& targetFile)
        {
            Context::instance().project().loadTarget(targetFile);
            loadTargets();
        }

        void BodySectionPersonalizing::saveTargets() const {
            //shortcut
            pInfo() << START << "Save anthropometricDimension targets";
            hbm::TargetList& target = Context::instance().project().target();
            std::set<std::string> const listdim = m_anthropoModel.listAnthropoBodyDimension();
            target.anthropometricDimension.clear(); //workaround until we can manage several targetlists
            int count = 0;
            for (auto const& cur : listdim) {
                if (m_anthropoModel.getAnthropoBodyDimension(cur)->isTargetValueDefined()) {
                    hbm::AnthropometricDimensionTarget newtarget = hbm::AnthropometricDimensionTarget();
                    newtarget.setUnit(Context::instance().project().model().metadata().lengthUnit());
                    newtarget.setName(cur);
                    newtarget.setValue(m_anthropoModel.getAnthropoBodyDimension(cur)->getTargetValue());
                    target.add(newtarget);
                    count++;
                }
            }
            // create targets height
            if (m_anthropoModel.getOptionScaleSkeleton() != OptionScaleSkeleton::NONE) {
                if (Context::instance().project().target().height.size() == 0) {
                    hbm::HeightTarget newheighttarget;
                    newheighttarget.setUnit(Context::instance().project().model().metadata().lengthUnit());
                    newheighttarget.setValue(m_anthropoModel.getTargetHeight());
                    target.add(newheighttarget);
                }
                else if (Context::instance().project().target().height.size() == 1) {
                    target.height.begin()->setUnit(Context::instance().project().model().metadata().lengthUnit());
                    target.height.begin()->setValue(m_anthropoModel.getTargetHeight());
                }
            }

            pInfo() << DONE << "saved " << count << " anthropometric targets";

        }

        void BodySectionPersonalizing::validateXml(std::string const& file) {
            static XMLValidationProcess xmllint;
            xmllint.setInput(QString::fromStdString(file), QString::fromStdString("anthropometricModel.dtd"));
            if (!xmllint.canBeStarted())
                throw std::runtime_error("File validity check cannot be started");
            else if (!xmllint.isValid())
                throw std::runtime_error(file + " is not valid\n"
                + xmllint.readAllStandardOutput().constData());
        }

        void BodySectionPersonalizing::setNewTargetValue(QString const& nameBodydim, const QVariant &value) {
            m_anthropoModel.getAnthropoBodyDimension(nameBodydim.toStdString())->setTargetValue(value.toDouble());
            emit currentBodyDimChanged();
        }


        void BodySectionPersonalizing::setHeightcontrolPoints(const QString &value) {
            if (value.toStdString() == m_anthropoModel.getHeightcontrolPointSet())
                return;
            m_anthropoModel.setHeightcontrolPoints(value.toStdString());
        }

        QString BodySectionPersonalizing::heightcontrolPoints() const {
            return QString::fromStdString(m_anthropoModel.getHeightcontrolPointSet());
        }

        QString BodySectionPersonalizing::getHbmHeight() const {
            std::string valuestr = std::to_string(Context::instance().project().model().metadata().anthropometry().height.value());
            return QString::fromStdString(valuestr);
        }

        void BodySectionPersonalizing::setTargetHeight(const QString &value) {
            if (value.toDouble() == m_anthropoModel.getTargetHeight())
                return;
            m_anthropoModel.setTargetHeight(value.toDouble());
            emit this->targetHeightChanged();
            emit this->anthropoModelChanged();
        }

        QString BodySectionPersonalizing::targetHeight() const {
            return QString::fromStdString(std::to_string(m_anthropoModel.getTargetHeight()));
        }

        QString BodySectionPersonalizing::getValidControlPointName() const {
            Metadata::InteractionControlPointCont & ctrlPtCont = Context::instance().project().model().metadata().interactionControlPoints();
            std::string trame("ControlPoints");
            std::string validname(trame);
            std::vector<std::string> vnames;
            if (ctrlPtCont.size() > 0) {
                for (auto const& cur : ctrlPtCont)
                    vnames.push_back(cur.first);
            }

            piper::hbm::TargetList const& target = Context::instance().project().target();
            if (target.controlPoint.size() > 0) {
                for (auto const& cur : target.controlPoint)
                    vnames.push_back(cur.name());
            }
            getValidName(trame, vnames);
            return QString::fromStdString(trame);
        }

        void BodySectionPersonalizing::saveKrigingControlPoints(const QString &name) {
            void(*saveKrigingControlPointsWrapper)(piper::anthropoPersonalizing::BodySectionPersonalizing*, void (BodySectionPersonalizing::*)(std::string const&), std::string const&)
                = &piper::wrapClassMethodCall<BodySectionPersonalizing, void (BodySectionPersonalizing::*)(std::string const&), std::string const&>;
            Context::instance().performAsynchronousOperation(std::bind(saveKrigingControlPointsWrapper, this,
                &BodySectionPersonalizing::doSaveKrigingControlPoints, name.toStdString()),
                false, false, false, false, false);
        }

        void BodySectionPersonalizing::doSaveKrigingControlPoints(std::string const &name) {
            setOperationSignals(true, false, false);
            pInfo() << START << "Save Control points source and targets.";
            VCoord source, target;
            m_anthropoModel.getControlPoints(source, target);
            //
            if (source.size() != target.size()) {
                pCritical() << "Number of source and target points are not equals.";
                return;
            }
            if ((source.size() == 0) || (target.size()==0)) {
                pCritical() << "No of source or target control points are defined.";
                return;
            }
            //
            InteractionControlPointSet ctrlPt;
            ctrlPt.setName(name);
            ctrlPt.setControlPointRole(InteractionControlPointSet::ControlPointRole::CONTROLPOINT_SOURCE);
            InteractionControlPoint def; // points with no association
            for (auto const& cur : source) {
                def.getControlPt3dCont().push_back(cur);
            }
            ctrlPt.addControlPointSubset(def);
            HumanBodyModel& hbmref = Context::instance().project().model();
            if (!hbmref.metadata().addInteractionControlPoint(ctrlPt)) {
                pCritical() << "Control Point metedata with name = " << ctrlPt.name() << " already exists.";
            }
            //
            // define target
            ControlPoint addtarget;
            addtarget.setName(name);
            addtarget.setValue(target);
            addtarget.setUnit(Context::instance().project().model().metadata().lengthUnit());
            Context::instance().project().target().add(addtarget);
            pInfo() << DONE << "Saved " << source.size() << " Control points and " << target.size() << " target points.";
        }

        void BodySectionPersonalizing::setOperationSignals( bool moduleData, bool anthropomodel, bool deformed) {
            disconnect(&Context::instance(), &Context::operationFinished, this, &BodySectionPersonalizing::updateModuleGUI);
            disconnect(&Context::instance(), &Context::operationFinished, this, &BodySectionPersonalizing::anthropoModelCleared);
            disconnect(&Context::instance(), &Context::operationFinished, this, &BodySectionPersonalizing::deformed);
            if (moduleData)
                connect(&Context::instance(), &Context::operationFinished, this, &BodySectionPersonalizing::updateModuleGUI);
            if (anthropomodel)
                connect(&Context::instance(), &Context::operationFinished, this, &BodySectionPersonalizing::anthropoModelCleared);
            if (deformed)
                connect(&Context::instance(), &Context::operationFinished, this, &BodySectionPersonalizing::deformed);
        }

        void BodySectionPersonalizing::updateModuleGUI() {
            // signal to update all models of the module
            emit this->hbmlandmarksChanged();
            emit this->hbmskinentitiesChanged();
            emit this->hbmcontrolpointsChanged();

            emit this->modelBodySegmentChanged();
            emit this->modelBodysectionChanged();
            emit this->modelDimensionSegmentChanged();
            emit this->modelDimensionSectionChanged();
            emit this->currentComponentChanged();

 
            emit m_hbmcontrolpoints->dataChanged();
            emit this->optionScaleSkeletonChanged();
            emit this->targetHeightChanged();
        }

        QString BodySectionPersonalizing::currentBodyDim() const {
            return QString::fromStdString(m_currentBodydim);
        }

        void BodySectionPersonalizing::setSmartKrigingTarget(bool smartUseSkin, bool smartUseBones)
        {
            if (smartUseBones == smartUseSkin)
            {
                m_anthropoModel.setUseSmartKrigingBones(true);
                m_anthropoModel.setUseSmartKrigingSkin(true);
            }
            else
            {
                m_anthropoModel.setUseSmartKrigingBones(smartUseBones);
                m_anthropoModel.setUseSmartKrigingSkin(smartUseSkin);
            }
            resetKrigingInterface();
        }

        void BodySectionPersonalizing::krige(bool useSmartKriging)
        {
            setOperationSignals(false, false, true);
            void(*krigeWrapper)(piper::anthropoPersonalizing::BodySectionPersonalizing*, void (piper::anthropoPersonalizing::BodySectionPersonalizing::*)(bool), bool)
                = &piper::wrapClassMethodCall < piper::anthropoPersonalizing::BodySectionPersonalizing, void (piper::anthropoPersonalizing::BodySectionPersonalizing::*)(bool), bool >;
            Context::instance().performAsynchronousOperation(std::bind(krigeWrapper, this, &piper::anthropoPersonalizing::BodySectionPersonalizing::doKrige, useSmartKriging),
                false, false, false, false, false);
        }


        void BodySectionPersonalizing::doKrige(bool useSmartKriging) {
            pInfo() << START << "Applying kriging to the model.";
            if (Context::instance().project().model().empty()){
                pCritical() << QStringLiteral("while trying to apply kriging deformation : no model.");
            }
            HumanBodyModel& hbmref = Context::instance().project().model();

            if (useSmartKriging)
            {
                m_anthropoModel.setGeoDistancePrecision(Context::instance().project().moduleParameter().getDouble(PARAM_MODULE_KRIG, PARAM_KRIG_GEODESIC_PRECISION));
                m_anthropoModel.scaleHBMDenseSmartKriging(&m_nodes,
                    Context::instance().project().moduleParameter().getUInt(PARAM_MODULE_KRIG, PARAM_KRIG_SPLIT_THRESHOLD_CP),
                    Context::instance().project().moduleParameter().getUInt(PARAM_MODULE_KRIG, PARAM_KRIG_SPLIT_THRESHOLD_AP),
                    Context::instance().project().moduleParameter().getDouble(PARAM_MODULE_KRIG, PARAM_KRIG_NUGGET_DEFAULT));
            }
            else
            {
                // copy fem nodes
                m_nodes = piper::hbm::Nodes(hbmref.fem().getNodes());
                m_anthropoModel.applyDeformation(hbmref.fem().getNodes(), &m_nodes, 
                    Context::instance().project().moduleParameter().getDouble(PARAM_MODULE_KRIG, PARAM_KRIG_NUGGET_DEFAULT));
            }
            pInfo() << DONE;
        }

        void BodySectionPersonalizing::doSetResultinHistory(std::string const& historyName) {
            pInfo() << START << "Save model in history ";
            FEModel& femodel = Context::instance().project().model().fem(); //shortcut
            Context::instance().addNewHistory(QString::fromStdString(historyName));
            Context::instance().display().RemoveNonpersistentActors();
            // copy new nodes coordinates in the current model in history
            femodel.getNodes() = m_nodes;
            femodel.updateVTKRepresentation();
            // updaye anthropo height if necessary
            if (m_anthropoModel.getOptionScaleSkeleton() != OptionScaleSkeleton::NONE)
                Context::instance().project().model().metadata().anthropometry().height.setValue(m_anthropoModel.getTargetHeight());
            std::string curmodel = Context::instance().currentModel().toStdString();
            //Context::instance().project().setCurrentModel(curmodel);
            pInfo() << DONE << "Model after Kriging deformation is saved in history as " << curmodel;
        }

        void BodySectionPersonalizing::setResultinHistory(QString const& historyName) {
            setOperationSignals(false, true, false);
            void(*setResultinHistoryWrapper)(piper::anthropoPersonalizing::BodySectionPersonalizing*, 
                void (piper::anthropoPersonalizing::BodySectionPersonalizing::*)(std::string const&), std::string const&)
                = &piper::wrapClassMethodCall < piper::anthropoPersonalizing::BodySectionPersonalizing,
                void(piper::anthropoPersonalizing::BodySectionPersonalizing::*)(std::string const&), std::string const& >;

            Context::instance().performAsynchronousOperation(std::bind(setResultinHistoryWrapper,
                this, &piper::anthropoPersonalizing::BodySectionPersonalizing::doSetResultinHistory, historyName.toStdString()),
                false, true, true, false, false);
        }

        bool BodySectionPersonalizing::isSegmentDimensionType(anthropometricmodel::AnthropoDimensionType const& type) {
            std::string type_str = anthropometricmodel::AnthropoDimensionType_str[(unsigned int)type];
            return isSegmentDimensionType(type_str);
        }

        bool BodySectionPersonalizing::isSegmentDimensionType(QString const& type) {
            return isSegmentDimensionType(type.toStdString());
        }

        bool BodySectionPersonalizing::isSegmentDimensionType(std::string const& type) {
            if (type.substr(0, 7) == "SECTION")
                return false;
            return true;
        }

        anthropometricmodel::AnthropoModelDisplay * BodySectionPersonalizing::anthroDisplay()
        {
            return m_anthroDisplay.get();
        }

        void BodySectionPersonalizing::toggleSkinPreview(bool visible)
        {
            if (m_anthropoModel.getIsSkinValid() && m_anthroDisplay->getSkinPreviewValid())
            {
                m_anthroDisplay->visibleSkinPreview(visible, false, false);
                Context::instance().display().Render();
            }
            else if (visible)
            {
                setOperationSignals(false, false, false);
                void(*transformSkinWrapper)(piper::anthropoPersonalizing::BodySectionPersonalizing*,
                    void (piper::anthropoPersonalizing::BodySectionPersonalizing::*)())
                    = &piper::wrapClassMethodCall < piper::anthropoPersonalizing::BodySectionPersonalizing,
                    void(piper::anthropoPersonalizing::BodySectionPersonalizing::*)() >;

                Context::instance().performAsynchronousOperation(std::bind(transformSkinWrapper,
                    this, &piper::anthropoPersonalizing::BodySectionPersonalizing::transformSkin),
                    false, false, false, false, false);
            }
        }

        void BodySectionPersonalizing::transformSkin()
        {
            m_anthropoModel.setGeoDistancePrecision(Context::instance().project().moduleParameter().getDouble(PARAM_MODULE_KRIG, PARAM_KRIG_GEODESIC_PRECISION));
            m_anthropoModel.scaleSkin();
            m_anthroDisplay->SetSkinPreview(m_anthropoModel.getScaledSkin());
            m_anthroDisplay->visibleSkinPreview(true, true, false);
        }

        void BodySectionPersonalizing::toggleBonePreview(bool visible)
        {
            if (m_anthropoModel.getIsBonesValid() && m_anthroDisplay->getBonePreviewValid())
            {
                m_anthroDisplay->visibleBonePreview(visible, false, false);
                Context::instance().display().Render();
            }
            else if (visible)
            {
                setOperationSignals(false, false, false);
                void(*transformBonesWrapper)(piper::anthropoPersonalizing::BodySectionPersonalizing*,
                    void (piper::anthropoPersonalizing::BodySectionPersonalizing::*)())
                    = &piper::wrapClassMethodCall < piper::anthropoPersonalizing::BodySectionPersonalizing,
                    void(piper::anthropoPersonalizing::BodySectionPersonalizing::*)() >;

                Context::instance().performAsynchronousOperation(std::bind(transformBonesWrapper,
                    this, &piper::anthropoPersonalizing::BodySectionPersonalizing::transformBones),
                    false, false, false, false, false);
            }
        }

        void BodySectionPersonalizing::transformBones()
        {
            m_anthropoModel.scaleBones();
            m_anthroDisplay->SetBonePreview(m_anthropoModel.getScaledBones());
            m_anthroDisplay->visibleBonePreview(true, true, false);
        }

        bool BodySectionPersonalizing::useGeodesicSkin()
        {
            return m_anthropoModel.getUseGeodesicSkin();
        }

        double BodySectionPersonalizing::nuggetBoneWeight()
        {
            return m_anthropoModel.getNuggetBoneWeight();
        }

        double BodySectionPersonalizing::decimationRadius()
        {
            return m_anthropoModel.getDecimationRadius();
        }

        double BodySectionPersonalizing::decimationDeviation()
        {
            return m_anthropoModel.getDecimationDeviation();
        }

        double BodySectionPersonalizing::nuggetScale()
        {
            return m_anthropoModel.getNuggetScale();
        }

        void BodySectionPersonalizing::setNuggetScale(double scale)
        {
            m_anthropoModel.setNuggetScale(scale);
            visualizeNuggetsOff(true, true); // nuggets are no longer valid
        }

        bool BodySectionPersonalizing::useDefaultNugget()
        {
            return m_anthropoModel.getUseDefaultNugget();
        }

        void BodySectionPersonalizing::setUseDefaultNugget(bool useDefault)
        {
            m_anthropoModel.setUseDefaultNugget(useDefault);
            visualizeNuggetsOff(true, true); // nuggets are no longer valid
        }

        void BodySectionPersonalizing::setDecimationRadius(double radius)
        {
            m_anthropoModel.setDecimationRadius(radius);
            visualizeNuggetsOff(true, true); // nuggets are no longer valid
        }

        void BodySectionPersonalizing::setDecimationDeviation(double deviation)
        {
            m_anthropoModel.setDecimationDeviation(deviation);
            visualizeNuggetsOff(true, true); // nuggets are no longer valid
        }

        void BodySectionPersonalizing::setNuggetBoneWeight(const double &weight)
        {
            m_anthropoModel.setNuggetBoneWeight(weight);
            visualizeNuggetsOff(true, true);
        }

        void BodySectionPersonalizing::setUseGeodesicSkin(bool usegeodesic)
        {
            m_anthropoModel.setUseGeodesicSkin(usegeodesic);
        }

        void BodySectionPersonalizing::decimateCtrlPoints()
        {
            setOperationSignals(false, false, false);
            void(*deciWrapper)(piper::anthropoPersonalizing::BodySectionPersonalizing*,
                void (piper::anthropoPersonalizing::BodySectionPersonalizing::*)())
                = &piper::wrapClassMethodCall < piper::anthropoPersonalizing::BodySectionPersonalizing,
                void(piper::anthropoPersonalizing::BodySectionPersonalizing::*)() >;

            Context::instance().performAsynchronousOperation(std::bind(deciWrapper,
                this, &piper::anthropoPersonalizing::BodySectionPersonalizing::doDecimateCtrlPoints),
                false, false, false, false, false);
        }

        void BodySectionPersonalizing::doDecimateCtrlPoints()
        {
            m_anthropoModel.decimateCtrlPoints();
            visualizeNuggetsOff(true, true);
        }

        void BodySectionPersonalizing::computeSmartNuggets()
        {
            setOperationSignals(false, false, false);
            void(*nuggetWrapper)(piper::anthropoPersonalizing::BodySectionPersonalizing*,
                void (piper::anthropoPersonalizing::BodySectionPersonalizing::*)())
                = &piper::wrapClassMethodCall < piper::anthropoPersonalizing::BodySectionPersonalizing,
                void(piper::anthropoPersonalizing::BodySectionPersonalizing::*)() >;

            Context::instance().performAsynchronousOperation(std::bind(nuggetWrapper,
                this, &piper::anthropoPersonalizing::BodySectionPersonalizing::doComputeSmartNuggets),
                false, false, false, false, false);
        }

        void BodySectionPersonalizing::doComputeSmartNuggets()
        {
            m_anthropoModel.computeNuggetsSmartKriging();
        }

        void BodySectionPersonalizing::visualizeNuggetsOff(bool skin, bool bones)
        {
            if (skin)
                Context::instance().display().HighlightElementsByScalarsOff(m_anthroDisplay->previewSkinName);
            if (bones)
            {
                auto bonePrevMeshes = m_anthroDisplay->GetBonePreview();
                for (auto &cur : *bonePrevMeshes)
                    Context::instance().display().HighlightElementsByScalarsOff(cur.first);
            }
            Context::instance().display().Render();
        }

        void BodySectionPersonalizing::visualizeNuggets(bool skin, bool bones)
        {
            if (skin)
            {
                vtkSmartPointer<vtkPolyData> skinmesh = m_anthroDisplay->GetSkinPreview();
                if (skinmesh)
                {
                    m_anthropoModel.createNuggetMapSkin(skinmesh);
                    vtkSmartPointer<vtkDoubleArray> map = vtkDoubleArray::SafeDownCast(skinmesh->GetPointData()->GetArray(_PIPER_NUGGET_MAP));
                    if (map)
                    {
                        double minVal = DBL_MAX;
                        for (vtkIdType i = 0; i < map->GetNumberOfTuples(); i++)
                        {
                            if (map->GetValue(i) < minVal)
                                minVal = map->GetValue(i);
                        }
                        vtkSmartPointer<vtkColorTransferFunction> ctf = vtkSmartPointer<vtkColorTransferFunction>::New();
                        ctf->AddRGBPoint(minVal, 1, 0.3, 0.3); // min (highest variance allowed) -> Red
                        ctf->AddRGBPoint(0, 0.3, 0.3, 1); // 0 -> Blue
                        ctf->AddRGBPoint(1, 1, 1, 1); // points with no nugget white
                        Context::instance().display().UpdateActor(m_anthroDisplay->previewSkinName);
                        Context::instance().display().HighlightElementsByScalars(_PIPER_NUGGET_MAP, true, m_anthroDisplay->previewSkinName, ctf);
                    }
                }
            }
            if (bones)
            {
                vtkSmartPointer<vtkDoubleArray> map = m_anthropoModel.createNuggetMapBones();
                if (map)
                {
                    double minVal = DBL_MAX;
                    for (vtkIdType i = 0; i < map->GetNumberOfTuples(); i++)
                    {
                        if (map->GetValue(i) < minVal)
                            minVal = map->GetValue(i);
                    }
                    vtkSmartPointer<vtkColorTransferFunction> ctf = vtkSmartPointer<vtkColorTransferFunction>::New();
                    ctf->AddRGBPoint(minVal, 1, 0.3, 0.3); // min (highest variance allowed) -> Red
                    ctf->AddRGBPoint(0, 0.3, 0.3, 1); // 0 -> Blue
                    ctf->AddRGBPoint(1, 1, 1, 1); // points with no nugget white
                    auto bonePrevMeshes = m_anthroDisplay->GetBonePreview();
                    for (auto &cur : *bonePrevMeshes)
                    {
                        cur.second->GetPointData()->AddArray(map);
                        Context::instance().display().UpdateActor(cur.first);
                        Context::instance().display().HighlightElementsByScalars(_PIPER_NUGGET_MAP, true, cur.first, ctf);                        
                    }
                }
            }
            Context::instance().display().Render();
        }

        void BodySectionPersonalizing::visualizeCtrlPointsOff(bool skin, bool bones)
        {
            if (skin)
                Context::instance().display().HighlightPointsOff(m_anthroDisplay->previewSkinName);
            if (bones)
            {
                auto bonePrevMeshes = m_anthroDisplay->GetBonePreview();
                for (auto &cur : *bonePrevMeshes)
                    Context::instance().display().HighlightPointsOff(cur.first);
            }
            Context::instance().display().Render();
        }

        void BodySectionPersonalizing::visualizeCtrlPoints(bool skin, bool bones)
        {
            if (skin)
            {
                vtkSmartPointer<vtkPolyData> skinmesh = m_anthroDisplay->GetSkinPreview();
                if (skinmesh)
                {
                    m_anthropoModel.createDecimationMapSkin(skinmesh);
                    Context::instance().display().UpdateActor(m_anthroDisplay->previewSkinName);
                    Context::instance().display().HighlightPoints(m_anthroDisplay->previewSkinName, false, 
                        Context::instance().display().POINTHIGHLIGHT_RADIUS / Context::instance().display().POINTHIGHLIGH_SMALL_FACTOR, false, _PIPER_DECIMATION_MAP);
                }
            }
            if (bones)
            {
                vtkSmartPointer<vtkBitArray> map = m_anthropoModel.createDecimationMapBones();
                auto bonePrevMeshes = m_anthroDisplay->GetBonePreview();
                for (auto &cur : *bonePrevMeshes)
                {
                    cur.second->GetPointData()->AddArray(map);
                    Context::instance().display().UpdateActor(cur.first);
                    Context::instance().display().HighlightPoints(cur.first, false,
                        Context::instance().display().POINTHIGHLIGHT_RADIUS / Context::instance().display().POINTHIGHLIGH_SMALL_FACTOR, false, _PIPER_DECIMATION_MAP);
                }
            }
            Context::instance().display().Refresh();
        }
    }
}


 
