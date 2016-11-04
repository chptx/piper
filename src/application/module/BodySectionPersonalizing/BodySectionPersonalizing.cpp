#include "BodySectionPersonalizing.h"

#include <QDebug>
#include <QTextStream>
#include <QFileInfo>
#include <QProcess>
#include <QCoreApplication>
#include <QFuture>
#include <QtConcurrent/QtConcurrent>

#include <vtkMath.h>

#include <utility>
#include <functional>

#include <tinyxml/tinyxml2.h>

#include "common/message.h"
#include "common/logging.h"
#include "common/Context.h"
#include "common/XMLValidationProcess.h"


#include "hbm/Metadata.h"
#include "hbm/Landmark.h"
#include "hbm/Helper.h"
#include "hbm/types.h"

#include "anatomyDB/query.h"

#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkTransform.h>
#include <vtkRenderer.h>
#include <vtkRendererCollection.h>
#include <vtkProperty.h>
#include <vtkSphereSource.h>
#include <vtkPointData.h>

#include "kriging/KrigingPiperInterface.h"


namespace piper {
    using namespace hbm;
    using namespace bodypersonalizer;

    namespace BodySectionPersonalizing {

		ModelTable::ModelTable(std::vector<std::string>& listnames, QObject *parent) : QAbstractListModel(parent) {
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

		void ModelTable::construct(const std::vector<std::string>& listnames) {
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

 
        ModelcomboItem::ModelcomboItem(QString const& name, BodyDimensionType const& type, QString const& ref)
            : m_name(name)
            , m_type(QString::fromStdString(BodyDimensionType_str[(unsigned int)type]))
            , m_ref(ref)
        {}
 
        ModelcomboItem::ModelcomboItem(QString const& name, BodyDimensionType const& type)
            : m_name(name)
            , m_type(QString::fromStdString(BodyDimensionType_str[(unsigned int)type]))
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

        void ModelTableCombo::construct(const std::vector<std::string>& bodydimname, const std::vector<BodyDimensionType>& bodydimtype,
            const std::vector<std::string>& bodydimref) {
            items.clear();
            //this->beginResetModel();
            std::vector<std::string>::const_iterator itdimname;
            std::vector<std::string>::const_iterator itref = bodydimref.begin();
            std::vector<BodyDimensionType>::const_iterator ittype = bodydimtype.begin();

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

        void ModelAssBodySection::construct(const std::map<std::string, double>& assbodysection) {
            items.clear();
            //this->beginResetModel();
            for (auto const& cur : assbodysection) {
                items.append(new ModelAssBodySectionItem(QString::fromStdString(cur.first), cur.second));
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

		ModelBodySectionSourceTargetItem::ModelBodySectionSourceTargetItem(std::string const& dimName, BodyDimensionType const& dimType, std::string const& sectionName, double value)
			: m_nameDimension(QString::fromStdString(dimName))
			, m_typeDimension(QString::fromStdString(BodyDimensionType_str[(unsigned int)dimType]))
			, m_nameSection(QString::fromStdString(sectionName))
			, m_valueSource(value)
            , m_valueTarget(value)
		{}

        ModelBodySectionSourceTargetItem::ModelBodySectionSourceTargetItem(std::string const& dimName, BodyDimensionType const& dimType, std::string const& sectionName, double value, double valuetarget)
            : m_nameDimension(QString::fromStdString(dimName))
            , m_typeDimension(QString::fromStdString(BodyDimensionType_str[(unsigned int)dimType]))
            , m_nameSection(QString::fromStdString(sectionName))
            , m_valueSource(value)
            , m_valueTarget(valuetarget)
        {}
        
        ModelBodyLengthSourceTargetItem::ModelBodyLengthSourceTargetItem(std::string const& dimName, double value)
            : m_nameDimension(QString::fromStdString(dimName))
            , m_valueSource(value)
            , m_valueTarget(value)
        {}

        ModelBodyLengthSourceTargetItem::ModelBodyLengthSourceTargetItem(std::string const& dimName, double value, double valuetarget)
            : m_nameDimension(QString::fromStdString(dimName))
            , m_valueSource(value)
            , m_valueTarget(valuetarget)
        {}
        
        int BodySectionSourceTargetTable::columnCount(const QModelIndex &parent) const {
			Q_UNUSED(parent);
			return noOfColumns;
		}

		int BodySectionSourceTargetTable::rowCount(const QModelIndex &parent) const {
			Q_UNUSED(parent);
			return items.count();
		}

		QVariant BodySectionSourceTargetTable::data(const QModelIndex &index, int role) const {
			switch (role) {
			case NameDimRole: return items[index.row()]->m_nameDimension;
			case TypeDimRole: return items[index.row()]->m_typeDimension;
            case NameSectionRole: return items[index.row()]->m_nameSection;
            case ValueSourceRole: return items[index.row()]->m_valueSource;
            case ValueTargetRole: 
            default:
                return items[index.row()]->m_valueTarget;
			}
		}

		QHash<int, QByteArray> BodySectionSourceTargetTable::roleNames() const {
			QHash<int, QByteArray> roles;
			roles[NameDimRole] = "NameDimRole";
			roles[TypeDimRole] = "TypeDimRole";
			roles[NameSectionRole] = "NameSectionRole";
            roles[ValueSourceRole] = "ValueSourceRole";
            roles[ValueTargetRole] = "ValueTargetRole";
			return roles;
		}

		bool BodySectionSourceTargetTable::setData(const QModelIndex &index, const QVariant &value, int role) {
			switch (role) {
			case NameDimRole: items[index.row()]->m_nameDimension = value.toString(); break;
			case TypeDimRole: items[index.row()]->m_typeDimension = value.toString(); break;
			case NameSectionRole: items[index.row()]->m_nameSection = value.toString(); break;
            case ValueSourceRole: items[index.row()]->m_valueSource = value.toDouble(); break;
            case ValueTargetRole: items[index.row()]->m_valueTarget = value.toDouble(); break;
			}
			emit dataChanged(index, index);
			return true;
		}

        bool BodySectionSourceTargetTable::setData(int row, int column, const QVariant value)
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


        void BodySectionSourceTargetTable::construct(BodySectionPersonalizer const& personalizer) {
            items.clear();
            this->beginResetModel();
            std::vector<std::pair<std::string, BodyDimensionType>> vbodydim = personalizer.getListBodySectionDimension();
            for (auto const& dim : vbodydim) {
                std::string refsection = personalizer.getBodyDimension(dim.first).getReferenceBodysection();
                double value = personalizer.getBodySectionValue(refsection, dim.second);
                ModelBodySectionSourceTargetItem* tmp = new ModelBodySectionSourceTargetItem(dim.first, dim.second, refsection, value, personalizer.getBodyDimension(dim.first).getValue());
                items.append(tmp);
            }
            this->endResetModel();
        }

        Qt::ItemFlags BodySectionSourceTargetTable::flags(const QModelIndex &index) const {
            Qt::ItemFlags flags = QAbstractItemModel::flags(index);
            if (index.column() > 0)
                flags |= Qt::ItemIsEditable;
            return flags;
		}

		void BodySectionSourceTargetTable::clear() {
			items.clear();
			this->beginResetModel();
			this->endResetModel();
		}

        int BodyLengthSourceTargetTable::columnCount(const QModelIndex &parent) const {
            Q_UNUSED(parent);
            return noOfColumns;
        }

        int BodyLengthSourceTargetTable::rowCount(const QModelIndex &parent) const {
            Q_UNUSED(parent);
            return items.count();
        }

        QVariant BodyLengthSourceTargetTable::data(const QModelIndex &index, int role) const {
            switch (role) {
            case NameDimRole: return items[index.row()]->m_nameDimension;
            case ValueSourceLengthRole: return items[index.row()]->m_valueSource;
            case ValueTargetLengthRole:
            default:
                return items[index.row()]->m_valueTarget;
            }
        }

        QHash<int, QByteArray> BodyLengthSourceTargetTable::roleNames() const {
            QHash<int, QByteArray> roles;
            roles[NameDimRole] = "NameDimRole";
            roles[ValueSourceLengthRole] = "ValueSourceLengthRole";
            roles[ValueTargetLengthRole] = "ValueTargetLengthRole";
            return roles;
        }

        bool BodyLengthSourceTargetTable::setData(const QModelIndex &index, const QVariant &value, int role) {
            switch (role) {
            case NameDimRole: items[index.row()]->m_nameDimension = value.toString(); break;
            case ValueSourceLengthRole: items[index.row()]->m_valueSource = value.toDouble(); break;
            case ValueTargetLengthRole: items[index.row()]->m_valueTarget = value.toDouble(); break;
            }
            emit dataChanged(index, index);
            return true;
        }

        bool BodyLengthSourceTargetTable::setData(int row, int column, const QVariant value)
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


        void BodyLengthSourceTargetTable::construct(BodySectionPersonalizer const& personalizer) {
            items.clear();
            this->beginResetModel();
            std::vector<std::string>& vbodylength = personalizer.getListBodySegment();
            for (auto const& cur : vbodylength) {
                ModelBodyLengthSourceTargetItem* tmp = new ModelBodyLengthSourceTargetItem(cur, personalizer.BodySegment_getValue(cur), personalizer.getBodySegment(cur).getTargetValue());
                items.append(tmp);
            }
            this->endResetModel();
        }

        Qt::ItemFlags BodyLengthSourceTargetTable::flags(const QModelIndex &index) const {
            Qt::ItemFlags flags = QAbstractItemModel::flags(index);
            if (index.column() > 0)
                flags |= Qt::ItemIsEditable;
            return flags;
        }

        void BodyLengthSourceTargetTable::clear() {
            items.clear();
            this->beginResetModel();
            this->endResetModel();
        }


        BodySectionPersonalizing::BodySectionPersonalizing()
            : myBodySectionpersonalizer(Context::instance().project().bodysectionpersonalizer())
            , m_hbmlandmarks(new ListModel())
            , m_hbmskinentities(new ListModel())
            , m_hbmcontrolpoints(new ListModel())
            , m_modelBodySegment(new ModelTable())
            , m_listBodySegment(new ListModel())
            , m_lislandmarkprox(new ModelTable())
            , m_lislandmarkdist(new ModelTable())
            , m_modelBodysection(new ModelTable())
            , m_listBodysection(new ListModel())
            , m_skinregion(new ModelTable())
            , m_modelBodydim(new ModelTableCombo())
            , m_modelBodysectiondim(new ModelAssBodySection())
            , m_BodySectionSourceTarget(new BodySectionSourceTargetTable())
            , m_BodyLengthSourceTarget(new BodyLengthSourceTargetTable())
            , m_currentBodySegment("")
            , m_currentBodysection("")
            , m_currentBodydim("")
            , m_showtarget(false)
            , m_showtargetcontrolpoint(false)
            , visualizationOn(false)
        {

			//signals related to hbm/model status
            connect(&Context::instance(), &Context::visDataLoaded, this, &BodySectionPersonalizing::InitModuleData);
            connect(&Context::instance(), &Context::modelChanged, this, &BodySectionPersonalizing::InitModuleData);

            //coonect model signals to properties changed signals
			connect(this->m_hbmlandmarks, &ListModel::dataChanged, this, &BodySectionPersonalizing::hbmlandmarksChanged);
			connect(this->m_hbmskinentities, &ListModel::dataChanged, this, &BodySectionPersonalizing::hbmskinentitiesChanged);
            connect(this->m_hbmcontrolpoints, &ListModel::dataChanged, this, &BodySectionPersonalizing::hbmcontrolpointsChanged);
			
			//connect models updates            
            connect(this, &BodySectionPersonalizing::anthropoModelChanged, this, &BodySectionPersonalizing::updateBodysectionDisplay);

            connect(this, &BodySectionPersonalizing::modelBodySegmentChanged, this, &BodySectionPersonalizing::listBodySegmentChanged);
            connect(this, &BodySectionPersonalizing::currentBodySegmentChanged, this, &BodySectionPersonalizing::lislandmarkdistChanged);
            connect(this, &BodySectionPersonalizing::currentBodySegmentChanged, this, &BodySectionPersonalizing::lislandmarkproxChanged);


            connect(this, &BodySectionPersonalizing::modelBodysectionChanged, this, &BodySectionPersonalizing::modelBodydimChanged);
            connect(this, &BodySectionPersonalizing::modelBodysectionChanged, this, &BodySectionPersonalizing::listBodysectionChanged);

            // connection signal to update GUI
            connect(this, &BodySectionPersonalizing::currentBodysectionChanged, this, &BodySectionPersonalizing::optionMinMaxWidthChanged);
            connect(this, &BodySectionPersonalizing::currentBodysectionChanged, this, &BodySectionPersonalizing::optionMinMaxDepthChanged);
			connect(this, &BodySectionPersonalizing::currentBodysectionChanged, this, &BodySectionPersonalizing::optionAngularPositionChanged);
			connect(this, &BodySectionPersonalizing::currentBodysectionChanged, this, &BodySectionPersonalizing::skinRegionChanged);
            connect(this, &BodySectionPersonalizing::currentBodysectionChanged, this, &BodySectionPersonalizing::anglerotationaxeChanged);
            connect(this, &BodySectionPersonalizing::currentBodysectionChanged, this, &BodySectionPersonalizing::angletiltChanged);
			connect(this, &BodySectionPersonalizing::currentBodysectionChanged, this, &BodySectionPersonalizing::optionCenterChanged);
            connect(this, &BodySectionPersonalizing::currentBodysectionChanged, this, &BodySectionPersonalizing::positionChanged);
            connect(this, &BodySectionPersonalizing::currentBodysectionChanged, this, &BodySectionPersonalizing::bodySegmentChanged);

            connect(this, &BodySectionPersonalizing::currentBodydimChanged, this, &BodySectionPersonalizing::modelBodysectiondimChanged);
            
            connect(this, &BodySectionPersonalizing::optionScaleSkeletonChanged, this, &BodySectionPersonalizing::targetHeightChanged);

            Context::instance().display().SetDisplayMode(DISPLAY_MODE::ENTITIES);
            Context::instance().display().ActivateDisplayMode(DISPLAY_MODE::AXES);
            Context::instance().display().Refresh();

            //doInitModuleData();
            //InitModuleDisplay();
		}

        BodySectionPersonalizing::~BodySectionPersonalizing() {
            deleteModuleActors();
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



            //kriging
            if (m_hbmcontrolpoints != nullptr) {
                m_hbmcontrolpoints->clear();
                delete m_hbmcontrolpoints;
            }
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
                visualizationOn = true;
                m_modelBodySegment->clear();
                m_modelBodydim->clear();
                m_modelBodysection->clear();
                setOperationSignals(true);
                void(*initModuleDataWrapper)(piper::BodySectionPersonalizing::BodySectionPersonalizing*, void (BodySectionPersonalizing::*)())
                    = &piper::wrapClassMethodCall < BodySectionPersonalizing, void (BodySectionPersonalizing::*)() > ;

                Context::instance().performAsynchronousOperation(std::bind(initModuleDataWrapper,
                    this, &piper::BodySectionPersonalizing::BodySectionPersonalizing::doInitModuleData),
                    false, false, false, false, false);
            }
            else {
                visualizationOn = false;
                m_hbmlandmarks->clear();
                m_hbmskinentities->clear();
                m_hbmcontrolpoints->clear();
                m_currentBodydim = "";
                m_currentBodySegment = "";
                m_currentBodysection = "";
                // clean model
                m_modelBodySegment->clear();
                m_modelBodydim->clear();
                m_modelBodysection->clear();
                //
                //
                updateModuleGUI();
                Context::instance().display().Refresh();
            }
        }
        
        void BodySectionPersonalizing::doInitModuleData() {
            pInfo() << INFO << "Initialisation of doInitModuleData.";
            InitModuleDisplay();
            //pInfo() << INFO << "Initialisation of body section module.";
            // init list hbm landmarks
            hbm::Metadata::LandmarkCont const& landmarks = Context::instance().project().model().metadata().landmarks();
            std::vector<std::string> listlandmarks;
			listlandmarks.push_back("Add");
			if (landmarks.size() > 0) {
				for (auto const& cur : landmarks)
					listlandmarks.push_back(cur.first);
			}
			m_hbmlandmarks->init(listlandmarks);
			// init skin entities from hbm
			std::vector<std::string> listskins;
            listskins.push_back("Add");
            hbm::Metadata::EntityCont const& entities = Context::instance().project().model().metadata().entities();
			if (entities.size() > 0) {
				for (auto const& cur : entities) {
					if (cur.first.substr(0, 4) == "Skin")
						listskins.push_back(cur.first);
				}
			}
            m_hbmskinentities->init(listskins);
            // init list of set of control ponts from hbm metadata
            hbm::Metadata::InteractionControlPointCont const& controlpoints = Context::instance().project().model().metadata().interactionControlPoints();
            std::vector<std::string> listcontrolpoints;
            listcontrolpoints.push_back(" ");
            if (controlpoints.size() > 0) {
                for (auto const& cur : controlpoints)
                        listcontrolpoints.push_back(cur.first);
            }
            m_hbmcontrolpoints->init(listcontrolpoints);
            // init current
            m_currentBodydim = "";
            m_currentBodySegment = "";
            m_currentBodysection = "";
            // clean model
            //
            doInitpersonalizer();
       }

        void BodySectionPersonalizing::InitModuleDisplay() {
            pInfo() << INFO << "Initialisation of InitModuleDisplay.";
            // change opacity of skin entities
            hbm::Metadata::EntityCont const& entities = Context::instance().project().model().metadata().entities();
            if (entities.size() > 0) {
                for (auto const& cur : entities) {
                    if (cur.first.substr(0, 4) == "Skin")
                        Context::instance().display().SetObjectOpacity(cur.first, 0.2);
                }
            }
            Context::instance().display().Refresh();
            //
        }

        void BodySectionPersonalizing::doInitpersonalizer() {
            myBodySectionpersonalizer = Context::instance().project().bodysectionpersonalizer();
            pInfo() << INFO << "Initialisation of body section personalizer.";
            myBodySectionpersonalizer.setModel(&Context::instance().project().model());
            myBodySectionpersonalizer.initTargets();
            //
        }

        void BodySectionPersonalizing::updateBodysectionDisplay() {
            if (visualizationOn) {
                HumanBodyModel const*const phbm = &Context::instance().project().model();
                // remove module actor:
                deleteModuleActors();
                // display of body segment
                std::vector<std::string> listBodyseg = myBodySectionpersonalizer.getListBodySegment();
                if (listBodyseg.size() > 0) {
                    vtkIdType list[2];
                    for (auto const& cur : listBodyseg) {
                        vtkSmartPointer<vtkPolyData> segment = vtkSmartPointer<vtkPolyData>::New();
                        segment->Allocate();
                        vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
                        std::vector<hbm::Coord> segcoord = myBodySectionpersonalizer.getBodySegment(cur).getSegment(phbm);
                        points->SetNumberOfPoints(segcoord.size());
                        segment->SetPoints(points);
                        int count = 0;
                        for (auto const& curcood : segcoord) {
                            points->SetPoint(count, curcood[0], curcood[1], curcood[2]);
                            count++;
                        }
                        for (size_t n = 0; n < segcoord.size(); n++) {
                            list[0] = n; list[1] = n+1;
                            segment->InsertNextCell(VTK_LINE, 2, list);
                        }
                        m_drawnSegment.push_back("segment" + cur);
                        Context::instance().display().AddActor(drawer.polyLine(segment->GetPoints()), "segment" + cur, false, DISPLAY_MODE::ALL); // maybe need a different display mode for contours
                   }
                }
                // display of VTK to generate contour of intersections for source contour
                std::vector<std::string> listBodysections = myBodySectionpersonalizer.getListBodySection();
                if (listBodysections.size() > 0) {
                    for (auto const& cur : listBodysections) {
                        vtkSmartPointer<vtkCutter>& cutter = myBodySectionpersonalizer.getBodySection(cur).getBodySectionCutters();
                        if (myBodySectionpersonalizer.getBodySection(cur).getContourCoord().cols() > 0) {
                            Context::instance().display().AddVtkPointSet(cutter->GetOutput(), "contour" + cur, false, DISPLAY_MODE::ALL, false, false);
                            drawnContour.push_back("contour" + cur);
                        }
                    }
                }
                // display of targets
                if (m_showtarget) {
                    std::vector<std::string> listtarget = myBodySectionpersonalizer.getListTargets();
                    if (listtarget.size() > 0) {
                        for (auto const& cur : listtarget) {
                            if (myBodySectionpersonalizer.getBodySectionTarget(cur).isDefined()) {
                                Eigen::Matrix3Xd const& curcontour = myBodySectionpersonalizer.getBodySectionTarget(cur).getContour();
                                vtkSmartPointer<vtkPolyData> vtkcontour = vtkSmartPointer<vtkPolyData>::New();
                                vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
                                vtkcontour->Allocate();
                                vtkcontour->SetPoints(points);
                                vtkcontour->GetPoints()->SetNumberOfPoints(curcontour.cols());
                                vtkIdType list[2];
                                for (int n = 0; n < curcontour.cols(); ++n) {
                                    vtkcontour->GetPoints()->SetPoint(n, curcontour.col(n)[0], curcontour.col(n)[1], curcontour.col(n)[2]);
                                }
                                // insert elements 1D
                                for (auto n = 0; n < curcontour.cols() - 1; ++n) {
                                    list[0] = n; list[1] = n + 1;
                                    vtkcontour->InsertNextCell(VTK_LINE, 2, list);
                                }
                                list[0] = curcontour.cols() - 1; list[1] = 0;
                                vtkcontour->InsertNextCell(VTK_LINE, 2, list);

                                drawnContourTarget[cur] = drawer.polyLine(vtkcontour->GetPoints());
                                //drawnContourTarget[cur]->GetProperty()->SetDiffuseColor(0, 204, 255);
                                Context::instance().display().AddActor(drawnContourTarget[cur], cur, false, DISPLAY_MODE::ALL); // maybe need a different display mode for contours
                                Context::instance().display().SetObjectColor(cur, 0.0, 204.0 / 255.0, 255.0 / 255.0);
                            }
                        }
                    }
                }
                if (m_showtargetcontrolpoint) {
                    std::vector<std::string> listtarget = myBodySectionpersonalizer.getListTargets();
                    for (auto const& cur : listtarget) {
                        // display control points
                        if (myBodySectionpersonalizer.getBodySectionTarget(cur).isDefined()) {
                            std::vector<hbm::Coord> const& points = myBodySectionpersonalizer.getBodySectionTarget(cur).getControlPoints();
                            for (auto const& curpoint : points) {
                                vtkSmartPointer<VtkDisplayActor> pointActor = drawer.point(curpoint[0], curpoint[1], curpoint[2], SPHERE_SIZE);
                                drawnControlPointsTarget[cur].push_back(pointActor);
                                Context::instance().display().AddActor(pointActor, pointActor->GetName(), false, DISPLAY_MODE::ALL, false, false);
                                Context::instance().display().SetObjectColor(pointActor->GetName(), 0.0, 204.0 / 255.0, 255.0 / 255.0);
                            }
                        }
                    }
                }
                // display of control points source & target for height scaling
                if (myBodySectionpersonalizer.optionScaleSkeleton() && m_showtargetcontrolpoint) {
                    std::vector<hbm::Coord> const& points_source = myBodySectionpersonalizer.controlpointsHeight_source();
                    std::vector<hbm::Coord> const& points_target = myBodySectionpersonalizer.controlpointsHeight_target();
                    if (points_source.size() > 0) {
                        unsigned int count = 0;
                        for (auto const& curpoint : points_source) {
                            vtkSmartPointer<VtkDisplayActor> pointActor = drawer.point(curpoint[0], curpoint[1], curpoint[2], SPHERE_SIZE);
                            pointActor->SetName("ControlPointsHeightSource_" + std::to_string(count));
                            drawnControlPointsHeightSource[pointActor->GetName()] = pointActor;
                            Context::instance().display().AddActor(pointActor, pointActor->GetName(), false, DISPLAY_MODE::ALL, false, false);
                            Context::instance().display().SetObjectColor(pointActor->GetName(), 255.0 / 255.0, 102 / 255.0, 0.0 / 255.0);
                            count++;
                        }
                    }
                    if (points_target.size() > 0) {
                        unsigned int count = 0;
                        for (auto const& curpoint : points_target) {
                            vtkSmartPointer<VtkDisplayActor> pointActor = drawer.point(curpoint[0], curpoint[1], curpoint[2], SPHERE_SIZE);
                            pointActor->SetName("ControlPointsHeightTarget_ " + std::to_string(count));
                            drawnControlPointsHeightTarget[pointActor->GetName()] = pointActor;
                            Context::instance().display().AddActor(pointActor, pointActor->GetName(), false, DISPLAY_MODE::ALL, false, false);
                            Context::instance().display().SetObjectColor(pointActor->GetName(), 255.0 / 255.0, 204 / 255.0, 51.0 / 255.0);
                            count++;
                        }
                    }

                }
                // Context::instance().display().Refresh() will be done in the end of updateCurrentBodysectionDisplay, no need to call it yet
                // update current bodysection display
                hightlight_bodysection(m_currentBodysection);
                hightlight_bodysegment(m_currentBodySegment);
                hightlight_bodydim(m_currentBodydim);
                hightlight_bodysectiondim(m_currentBodySectiondim);
                //updateCurrentBodySegmentDisplay();
            }
        }

        void BodySectionPersonalizing::deleteModuleActors() {
            //for (auto const& cur : drawnContour)
            //    Context::instance().display().RemoveActor(cur);
            for (auto const& cur : drawnContourTarget)
                Context::instance().display().RemoveActor(cur.second->GetName());
            drawnContourTarget.clear();
            //for (auto const& cur : drawnControlPoints)
            //    Context::instance().display().RemoveActor(cur);
            for (auto const& cur : drawnControlPointsTarget) {
                for (auto const& curpoint : cur.second)
                    Context::instance().display().RemoveActor(curpoint->GetName());
            }
            drawnControlPointsTarget.clear();

            for (auto const& cur : drawnControlPointsHeightSource)
                Context::instance().display().RemoveActor(cur.second->GetName());
            for (auto const& cur : drawnControlPointsHeightTarget)
                Context::instance().display().RemoveActor(cur.second->GetName());


            Context::instance().display().RemoveActor("bodysectionframe");
            Context::instance().display().RemoveNonpersistentActors();
            m_previewmodels.clear();
            m_drawnLand.clear();
            m_drawnSegment.clear();
            drawnControlPoints.clear();
            drawnContour.clear();


        }

        void BodySectionPersonalizing::updateSegmentLandmarks(QString const& name) {
            if (visualizationOn) {
                for (auto const& cur : m_drawnLand)
                    Context::instance().display().SetObjectColor(cur, 1, 1, 1);
                if (std::find(m_drawnLand.begin(), m_drawnLand.end(), name.toStdString()) != m_drawnLand.end())
                    Context::instance().display().SetObjectColor(name.toStdString(), 0, 1, 0);
                Context::instance().display().Refresh();
            }
        }


        void BodySectionPersonalizing::importBodySection(QUrl filename){
            if (Context::instance().hasModel()) {
                setOperationSignals(true);
                void(*importBodySectionWrapper)(piper::BodySectionPersonalizing::BodySectionPersonalizing*, void (BodySectionPersonalizing::*)(std::string const&), std::string const&)
                    = &piper::wrapClassMethodCall < BodySectionPersonalizing, void (BodySectionPersonalizing::*)(std::string const&), std::string const& > ;
                Context::instance().performAsynchronousOperation(std::bind(importBodySectionWrapper, this,
                    &BodySectionPersonalizing::doImportBodySectionfile, filename.toLocalFile().toStdString()),
                    false, false, false, false, false);
            }
            else {
                pCritical() << QStringLiteral("No model is present: can not import a body section file.");
            }
        }

        void BodySectionPersonalizing::exportBodySection(QUrl filename) {
            setOperationSignals(false);
            void(*exportBodySectionWrapper)(piper::BodySectionPersonalizing::BodySectionPersonalizing*, void (BodySectionPersonalizing::*)(std::string const&)const, std::string const&)
                = &piper::wrapClassMethodCall<BodySectionPersonalizing, void (BodySectionPersonalizing::* )(std::string const&) const, std::string const&>;
            Context::instance().performAsynchronousOperation(std::bind(exportBodySectionWrapper, this,
                &BodySectionPersonalizing::doExportBodySection, filename.toLocalFile().toStdString()),
                false, false, false, false, false);
        }

        void BodySectionPersonalizing::doExportBodySection(std::string const& filename) const {
            pInfo() << START << "export Body Section file";
            myBodySectionpersonalizer.exportBodySection(filename);
            pInfo() << DONE;
        }

        void BodySectionPersonalizing::doImportBodySectionfile(std::string const& filename) {
            //init();
            pInfo() << START << "Read Body Section file";
            validateXml(filename);

            myBodySectionpersonalizer.importBodySection(filename);
            std::vector<std::string> listbodysect = myBodySectionpersonalizer.getListBodySection();
            std::vector<std::string> listbodyseg = myBodySectionpersonalizer.getListBodySegment();
            myBodySectionpersonalizer.check();

            std::string msg;
            if (listbodyseg.size() > 0) {
                msg = listbodyseg[0];
                for (size_t n = 1; n < listbodyseg.size(); ++n)
                    msg = msg + " - " + listbodyseg[n];
            }
            else msg = " No body segment defined.";
            pInfo() << INFO << "Body Segments : " << msg;

            msg.clear();
            if (listbodysect.size() > 0) {
                msg = listbodysect[0];
                for (size_t n = 1; n < listbodysect.size(); ++n)
                    msg = msg + " - " + listbodysect[n];
            }
            else msg = " No body section defined.";
            pInfo() << INFO << "Body Section : " << msg;

            //determine value of ANSUR dim
            std::vector<std::pair<std::string, BodyDimensionType>> listingdim = myBodySectionpersonalizer.getListBodySectionDimension();
            std::string msgdim;
            if (listingdim.size() > 0) {
                msgdim = listingdim[0].first;
                for (size_t n = 1; n < listingdim.size(); ++n)
                    msgdim = msgdim + " - " + listingdim[n].first;
            }
            else msgdim = " No body Dimension defined.";
            pInfo() << INFO << "Body Dimensions : " << msgdim;
            pInfo() << DONE;

            doInitpersonalizer();

        }

        ModelTable* BodySectionPersonalizing::modelBodySegment() const {
            m_modelBodySegment->clear();
            m_modelBodySegment->construct(myBodySectionpersonalizer.getListBodySegment());
            return m_modelBodySegment;
        }

		ModelTable* BodySectionPersonalizing::modelBodysection() const {
            m_modelBodysection->clear();
            m_modelBodysection->construct(myBodySectionpersonalizer.getListBodySection());
			return m_modelBodysection;
		}

        ModelTable* BodySectionPersonalizing::lislandmarkprox() const {
            m_lislandmarkprox->clear();
            if (m_currentBodySegment.size() > 0)
                m_lislandmarkprox->construct(myBodySectionpersonalizer.getBodySegment(m_currentBodySegment).getProxLandmarks());
            return m_lislandmarkprox;
        }

        ModelTable* BodySectionPersonalizing::lislandmarkdist() const {
            m_lislandmarkdist->clear();
            if (m_currentBodySegment.size() > 0)
                m_lislandmarkdist->construct(myBodySectionpersonalizer.getBodySegment(m_currentBodySegment).getDistLandmarks());
            return m_lislandmarkdist;
        }

        ModelTable* BodySectionPersonalizing::skinRegion() const {
            m_skinregion->clear();
            if (m_currentBodysection.size() > 0)
                m_skinregion->construct(myBodySectionpersonalizer.getBodySection(m_currentBodysection).getSkinRegion());
            return m_skinregion;
        }

		ModelTableCombo* BodySectionPersonalizing::modelBodydim() {
            m_modelBodydim->clear();
            std::vector<std::pair<std::string, BodyDimensionType>> list = myBodySectionpersonalizer.getListBodySectionDimension();
            std::vector<std::string> dimname, dimref;
            std::vector<BodyDimensionType> dim;
            for (auto const& cur : list) {
                dimname.push_back(cur.first);
                dimref.push_back(myBodySectionpersonalizer.getBodyDimension(cur.first).getReferenceBodysection());
                dim.push_back(cur.second);
            }
            m_modelBodydim->construct(dimname, dim, dimref);
            return m_modelBodydim;
        }

        ModelAssBodySection* BodySectionPersonalizing::modelBodysectiondim() const {
            m_modelBodysectiondim->clear();
            if (m_currentBodydim.size() > 0)
                m_modelBodysectiondim->construct(myBodySectionpersonalizer.getAssociatedBodySection(m_currentBodydim));
            return m_modelBodysectiondim;
        }

		QStringList BodySectionPersonalizing::listBodysection() const {
            m_listBodysection->clear();
            std::vector<std::string> vlist;
            vlist.push_back("Select");
            std::vector<std::string> vbodysection = myBodySectionpersonalizer.getListBodySection();
            vlist.insert(vlist.end(), vbodysection.begin(), vbodysection.end());
            m_listBodysection->init(vlist);
            return m_listBodysection->data();
        }

        QStringList BodySectionPersonalizing::listBodySegment() const {
            m_listBodySegment->clear();
            std::vector<std::string> vlist;
            vlist.push_back("");
            std::vector<std::string> vbodysection = myBodySectionpersonalizer.getListBodySegment();
            vlist.insert(vlist.end(), vbodysection.begin(), vbodysection.end());
            m_listBodySegment->init(vlist);
            return m_listBodySegment->data();
        }

        QString BodySectionPersonalizing::currentBodySegment() const {
            return QString::fromStdString(m_currentBodySegment);
        }

        void BodySectionPersonalizing::setCurrentBodysection(QString const& sectionname) {
            hightlight_bodysection(m_currentBodysection, false);
            m_currentBodysection = sectionname.toStdString();
            hightlight_bodysection(m_currentBodysection);
            emit currentBodysectionChanged();
        }

        void BodySectionPersonalizing::setCurrentBodySegment(QString const& segmentname) {
            hightlight_bodysegment(m_currentBodySegment, false);
            m_currentBodySegment = segmentname.toStdString();
            hightlight_bodysegment(m_currentBodySegment, true);
            emit currentBodySegmentChanged();
        }
        
        bool BodySectionPersonalizing::renameBodySegment(QString const& oldname, QString const& newname) {
            bool spy = false;
            if (oldname != newname)
                spy = myBodySectionpersonalizer.renameBodySegment(oldname.toStdString(), newname.toStdString());
            if (spy) {
                m_currentBodySegment = "";
                emit this->modelBodySegmentChanged();
                emit this->anthropoModelChanged();
            }
            return spy;
        }

        bool BodySectionPersonalizing::renameBodysection(QString const& oldname, QString const& newname) {
			bool spy=false;
            if (oldname != newname)
				spy =  myBodySectionpersonalizer.renameBodysection(oldname.toStdString(), newname.toStdString());
			if (spy) {
				m_currentBodysection = "";
                emit this->modelBodysectionChanged();
			}
			return spy;
		}

        bool BodySectionPersonalizing::renameBodydim(QString const& oldname, QString const& newname) {
            bool spy = false;
            if (oldname != newname)
                spy = myBodySectionpersonalizer.renameBodyDimension(oldname.toStdString(), newname.toStdString());
            if (spy) {
                m_currentBodydim = newname.toStdString();
                emit this->modelBodydimChanged();
            }
            return spy;
        }


        void BodySectionPersonalizing::deleteBodySegment(QString const& segmentname) {
            m_currentBodySegment = "";
            myBodySectionpersonalizer.deleteBodySegment(segmentname.toStdString());
            emit this->modelBodySegmentChanged();
            emit this->anthropoModelChanged();
        }
        
        void BodySectionPersonalizing::deleteBodysection(QString const& sectionname) {
			m_currentBodysection = "";
			myBodySectionpersonalizer.deleteBodysection(sectionname.toStdString());
            emit this->modelBodysectionChanged();
            emit this->anthropoModelChanged();
        }

        void BodySectionPersonalizing::deleteBodydim(QString const& sectionname) {
            m_currentBodydim = "";
            myBodySectionpersonalizer.deleteBodyDimension(sectionname.toStdString());
            emit this->modelBodydimChanged();
            emit this->anthropoModelChanged();
        }

        bool BodySectionPersonalizing::newBodySegment(QString const& segmentname) {
            bool spy = false;
            spy = myBodySectionpersonalizer.addNewBodySegment(segmentname.toStdString());
            emit this->modelBodySegmentChanged();
            return spy;
        }
        
        bool BodySectionPersonalizing::newBodysection(QString const& sectionname) {
			bool spy = false;
            spy = myBodySectionpersonalizer.addNewBodySection(sectionname.toStdString());
            emit this->modelBodysectionChanged();
            return spy;
		}

        bool BodySectionPersonalizing::newBodydim(QString const& dimname, QString const& type) {
            bool spy = false;
            spy = myBodySectionpersonalizer.addNewBodyDimension(dimname.toStdString(), type.toStdString());
            if (spy) 
                emit this->modelBodydimChanged();
            return spy;
        }

		void BodySectionPersonalizing::setCurrentBodydim(QString const& dimname) {
            hightlight_bodydim(m_currentBodydim, false);
            m_currentBodydim = dimname.toStdString();
            hightlight_bodydim(m_currentBodydim, true);
			emit this->currentBodydimChanged();
        }

        void BodySectionPersonalizing::setBodydimType(QString const& dimname, QString const& dimtype) {
            myBodySectionpersonalizer.BodyDimension_setType(dimname.toStdString(), piper::getBodyDimensionTypeFromString(dimtype.toStdString()));
            emit this->modelBodydimChanged();
            myBodySectionpersonalizer.updateTargets();
            emit this->currentBodydimChanged();
        }

        void BodySectionPersonalizing::setBodydimRef(QString const& dimname, QString const& dimref) {
            myBodySectionpersonalizer.setBodySectionRef(dimname.toStdString(), dimref.toStdString());
            emit this->modelBodydimChanged();
            myBodySectionpersonalizer.updateTargets();
            emit this->currentBodydimChanged();
        }

        void BodySectionPersonalizing::removeBodydimRef(QString const& dimname) {
            myBodySectionpersonalizer.removeBodySectionRef(dimname.toStdString());
            emit this->modelBodydimChanged();
        }


        void BodySectionPersonalizing::setCurrentBodysectiondim(QString const& dimname) {
            hightlight_bodydim(m_currentBodydim);
            m_currentBodySectiondim = dimname.toStdString();
            hightlight_bodysectiondim(m_currentBodySectiondim);
            emit currentBodySectiondimChanged();
		}

        void BodySectionPersonalizing::setBodysectiondimWeight(QString const& dimname, QString const& sectionname, const QVariant &weight) {
            std::map<std::string, double> const& bodydimmass = myBodySectionpersonalizer.getBodySection(sectionname.toStdString()).getBodyDimensions();
            if (bodydimmass.at(dimname.toStdString()) != weight.toDouble()) {
                myBodySectionpersonalizer.setBodysectiondimWeight(dimname.toStdString(), sectionname.toStdString(), weight.toDouble());
                emit this->modelBodydimChanged();
                myBodySectionpersonalizer.updateTargets();
                setCurrentBodysectiondim(sectionname);
            }
        }

		bool BodySectionPersonalizing::optionCenter() const  {
            if (m_currentBodysection.size() > 0) {
				return myBodySectionpersonalizer.getBodySection(m_currentBodysection).hasControlPointatCenter();
            }
			else return false;
		}

		void BodySectionPersonalizing::setOptionCenter(const QVariant &value) {
			if (value == optionCenter())
				return;
            if (m_currentBodysection.size() > 0) {
                myBodySectionpersonalizer.BodySection_setOptionCenter(m_currentBodysection, value.toBool());
                updateBodysectioncontrolPoints();
            }
		}

        bool BodySectionPersonalizing::optionMinMaxWidth() const  {
            if (m_currentBodysection.size() > 0) {
				return myBodySectionpersonalizer.getBodySection(m_currentBodysection).hasControlPointatMinMaxWidth();
            }
            else return false;
        }

		void BodySectionPersonalizing::setOptionMinMaxWidth(const QVariant &value) {
			if (value == optionMinMaxWidth())
				return;
			if (m_currentBodysection.size() > 0) {
                myBodySectionpersonalizer.BodySection_setOptionMinMaxWidth(m_currentBodysection, value.toBool());
                updateBodysectioncontrolPoints();
            }
        }
        
        bool BodySectionPersonalizing::optionMinMaxDepth() const  {
            if (m_currentBodysection.size() > 0) {
				return myBodySectionpersonalizer.getBodySection(m_currentBodysection).hasControlPointatMinMaxDepth();
            }
            else return false;
        }

        bool BodySectionPersonalizing::optionShowTargetControlPoint() const  {
            return m_showtargetcontrolpoint;
        }

        bool BodySectionPersonalizing::optionShowTarget() const  {
            return m_showtarget;
        }

        void BodySectionPersonalizing::setOptionMinMaxDepth(const QVariant &value) {
			if (value == optionMinMaxDepth())
				return;
			if (m_currentBodysection.size() > 0) {
                myBodySectionpersonalizer.BodySection_setOptionMinMaxDepth(m_currentBodysection, value.toBool());
                updateBodysectioncontrolPoints();
            }
        }

        QString BodySectionPersonalizing::optionAngularPosition() const  {
            if (m_currentBodysection.size() > 0) {
				QString strvalues = angularPositiontoQstring(myBodySectionpersonalizer.getBodySection(m_currentBodysection).getcontrolPointsPosition());
                return strvalues;
            }
            else return "";
        }


		
		void BodySectionPersonalizing::setOptionAngularPosition(const QString &value) {
			if (value == optionAngularPosition())
				return;
			if (m_currentBodysection.size() > 0) {
                std::vector<double> newpos = angularPositiontoQstring(value);
                myBodySectionpersonalizer.BodySection_setOptionAngularPosition(m_currentBodysection, newpos);
                updateBodysectioncontrolPoints();
            }
        }

        bool BodySectionPersonalizing::optionScaleSkeleton() const {
            return myBodySectionpersonalizer.optionScaleSkeleton();
        }

        void BodySectionPersonalizing::setOptionScaleSkeleton(const QVariant &value) {
            if (myBodySectionpersonalizer.optionScaleSkeleton() == value.toBool())
                return;
            myBodySectionpersonalizer.setOptionScaleSkeleton(value.toBool());
            myBodySectionpersonalizer.updateTargets();
            // option can not be set to true because of missing metdata, msg to the log
            if (value.toBool() && !myBodySectionpersonalizer.optionScaleSkeleton()) {
                pCritical() << "Can not scale the skeleton because anthropometry metadata height is not defined in the model";
            }
            emit this->optionScaleSkeletonChanged();
            emit this->anthropoModelChanged();
        }

		double BodySectionPersonalizing::position() const  {
            if (m_currentBodysection.size() > 0) {
				return myBodySectionpersonalizer.getBodySection(m_currentBodysection).getPosition();
			}
			else return 0;
		}
		
		void BodySectionPersonalizing::setPosition(const double &value) {
			if (value == position())
				return;
			if (m_currentBodysection.size() > 0) {
                myBodySectionpersonalizer.BodySection_setPosition(m_currentBodysection, value);
                emit this->anthropoModelChanged();
            }
		}

		QString BodySectionPersonalizing::bodySegment() const  {
            if (m_currentBodysection.size() > 0) {
                return QString::fromStdString(myBodySectionpersonalizer.getBodySection(m_currentBodysection).bodySegment());
			}
            else return "";
		}

        void BodySectionPersonalizing::setBodySegment(const QString &segmentname) {
            if (segmentname == bodySegment())
				return;
            if (m_currentBodysection.size() > 0) {
                myBodySectionpersonalizer.BodySection_setBodySegment(m_currentBodysection, segmentname.toStdString());
                emit this->anthropoModelChanged();
            }
		}
		
		double BodySectionPersonalizing::anglerotationaxe() const  {
            if (m_currentBodysection.size() > 0) {
				return myBodySectionpersonalizer.getBodySection(m_currentBodysection).getRotationAngleAxial();
            }
            else return 0.0;
        }

        void BodySectionPersonalizing::setAnglerotationaxe(const double &value) {
			if (value == anglerotationaxe())
				return;
			if (m_currentBodysection.size() > 0) {
                myBodySectionpersonalizer.BodySection_setAnglerotationaxe(m_currentBodysection, value);
                emit this->anthropoModelChanged();
            }
        }

        double BodySectionPersonalizing::angletilt() const  {
            if (m_currentBodysection.size() > 0) {
				return myBodySectionpersonalizer.getBodySection(m_currentBodysection).getTiltangle();
            }
            else return 0.0;
        }

        void BodySectionPersonalizing::setAngletilt(const double &value) {
			if (value == angletilt())
				return;    
			if (m_currentBodysection.size() > 0) {
                myBodySectionpersonalizer.BodySection_setAngletilt(m_currentBodysection, value);
                emit this->anthropoModelChanged();
            }
        }

        void BodySectionPersonalizing::updateBodysectioncontrolPoints() {
            if (m_currentBodysection.size() > 0) {
                myBodySectionpersonalizer.computeControlPoints(m_currentBodysection);
                emit this->anthropoModelChanged();
            }
		}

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

        void BodySectionPersonalizing::addBodySectiondim(QString const& nameBodydim, QString const& nameBodysection, const QVariant &weight) {
            myBodySectionpersonalizer.addBodySectiondim(nameBodydim.toStdString(), nameBodysection.toStdString(), weight.toDouble());
            emit modelBodysectiondimChanged();
		}

		void BodySectionPersonalizing::removeBodySectiondim(QString const& nameBodydim, QString const& nameBodysection) {
            myBodySectionpersonalizer.removeBodySectiondim(nameBodydim.toStdString(), nameBodysection.toStdString());
            setCurrentBodysectiondim("");
            emit modelBodysectiondimChanged();
		}

		void BodySectionPersonalizing::setProxLandmark(QString const& nameBodysegment, QString const& nameLand) {
            myBodySectionpersonalizer.BodySegment_setProxLandmark(nameBodysegment.toStdString(), nameLand.toStdString());
            emit this->anthropoModelChanged();
            emit this->lislandmarkproxChanged();
        }

        void BodySectionPersonalizing::removeProxLandBodySegment(QString const& nameBodysegment, QString const& nameLand) {
            myBodySectionpersonalizer.BodySegment_removeProxLandmark(nameBodysegment.toStdString(), nameLand.toStdString());
            emit this->anthropoModelChanged();
            emit this->lislandmarkproxChanged();
        }

        void BodySectionPersonalizing::setDistLandmark(QString const& nameBodysegment, QString const& nameLand) {
            myBodySectionpersonalizer.BodySegment_setDistLandmark(nameBodysegment.toStdString(), nameLand.toStdString());
            emit this->anthropoModelChanged();
            emit this->lislandmarkdistChanged();
        }

        void BodySectionPersonalizing::removeDistLandBodySegment(QString const& nameBodysegment, QString const& nameLand) {
            myBodySectionpersonalizer.BodySegment_removeDistLandmark(nameBodysegment.toStdString(), nameLand.toStdString());
            emit this->anthropoModelChanged();
            emit this->lislandmarkdistChanged();
        }


        void BodySectionPersonalizing::setSkinRegion(QString const& nameBodysection, QString const& nameskinregion) {
            myBodySectionpersonalizer.BodySection_setSkinRegion(nameBodysection.toStdString(), nameskinregion.toStdString());
            emit this->skinRegionChanged();
            emit this->anthropoModelChanged();
        }

        void BodySectionPersonalizing::removeskinregion(QString const& nameBodysection, QString const& nameskinregion) {
            myBodySectionpersonalizer.BodySection_removeSkinRegion(nameBodysection.toStdString(), nameskinregion.toStdString());
            emit this->anthropoModelChanged();
        }

		BodySectionSourceTargetTable* BodySectionPersonalizing::bodySectionSourceTarget() {
			return m_BodySectionSourceTarget;
		}

        BodyLengthSourceTargetTable* BodySectionPersonalizing::bodyLengthSourceTarget() {
            return m_BodyLengthSourceTarget;
        }
        
        void BodySectionPersonalizing::initBodySectionSourceTarget() {
            m_BodySectionSourceTarget->clear();
            m_BodySectionSourceTarget->construct(myBodySectionpersonalizer);
            emit this->bodySectionSourceTargetChanged();
            emit this->anthropoModelChanged();
		}

        void BodySectionPersonalizing::initBodyLengthSourceTarget() {
            m_BodyLengthSourceTarget->clear();
            m_BodyLengthSourceTarget->construct(myBodySectionpersonalizer);
            emit this->bodyLengthSourceTargetChanged();
            emit this->anthropoModelChanged();
        }
		
        void BodySectionPersonalizing::loadTargets() {
            pInfo() << START << "Load anthropometricBodySection targets";
			std::vector<std::pair<std::string, BodyDimensionType>> const listdim = myBodySectionpersonalizer.getListBodySectionDimension();
			std::set<std::string> listbodydim, listtarget;
			for (auto const& cur : listdim)
				listbodydim.insert(cur.first);
            for (hbm::AnthropometricBodySectiontarget const& bodysectiondimtarget : Context::instance().project().target().anthropometricBodySection) {
                if (listbodydim.find(bodysectiondimtarget.name()) == listbodydim.end())
					pInfo() << WARNING << "No body section dimension defined on HBM for the target " << bodysectiondimtarget.name();
				else
                    myBodySectionpersonalizer.BodyDimension_setTargetValue(bodysectiondimtarget.name(), bodysectiondimtarget.value());
			}
            myBodySectionpersonalizer.updateTargets();
            // load target height
            if (Context::instance().project().target().height.size() != 0) {
                myBodySectionpersonalizer.setTargetHeight(Context::instance().project().target().height.begin()->value());
                emit this->targetHeightChanged();
            }
            pInfo() << DONE;
            emit this->anthropoModelChanged();
        }

        void BodySectionPersonalizing::saveTargets() const {
            //shortcut
            pInfo() << START << "Save anthropometricBodySection targets";
            hbm::TargetList& target = Context::instance().project().target();
            std::vector<std::pair<std::string, BodyDimensionType>> const listdim = myBodySectionpersonalizer.getListBodySectionDimension();
            int count = 0;
            target.anthropometricBodySection.clear(); //workaround until we can manage several targetlists
            for (auto const& cur : listdim) {
                if (myBodySectionpersonalizer.getBodyDimension(cur.first).isTargetValueDefined()) {
                    hbm::AnthropometricBodySectiontarget newtarget = hbm::AnthropometricBodySectiontarget();
                    newtarget.setUnit(Context::instance().project().model().metadata().lengthUnit());
                    newtarget.setName(cur.first);
                    newtarget.setValue(myBodySectionpersonalizer.getBodyDimension(cur.first).getValue());
                    //newtarget.convertToUnit(Context::instance().project().model().metadata().lengthUnit());
                    target.add(newtarget);
                    count++;
                }
            }
            // load target height
            if (optionScaleSkeleton()) {
                if (Context::instance().project().target().height.size() == 0) {
                    hbm::HeightTarget newheighttarget;
                    newheighttarget.setUnit(Context::instance().project().model().metadata().lengthUnit());
                    newheighttarget.setValue(myBodySectionpersonalizer.targetHeight());
                    target.add(newheighttarget);
                }
                else if (Context::instance().project().target().height.size() == 1) {
                    target.height.begin()->setUnit(Context::instance().project().model().metadata().lengthUnit());
                    target.height.begin()->setValue(myBodySectionpersonalizer.targetHeight());
                }
            }

            pInfo() << DONE << "saved " << count << " anthropometricBodySection targets";

        }

        void BodySectionPersonalizing::setOptionShowTarget(const QVariant &value) {
            if (m_showtarget == value.toBool())
                return;
            m_showtarget = value.toBool();
            updateBodysectionDisplay();
        }

        void BodySectionPersonalizing::setOptionShowTargetControlPoint(const QVariant &value) {
            if (m_showtargetcontrolpoint == value.toBool())
                return;
            m_showtargetcontrolpoint = value.toBool();
            updateBodysectionDisplay();
        }

        void BodySectionPersonalizing::validateXml(std::string const& file) {
            static XMLValidationProcess xmllint;
            xmllint.setInput(QString::fromStdString(file), QString::fromStdString("bodysection.dtd"));
            if (!xmllint.canBeStarted())
                throw std::runtime_error("File validity check cannot be started");
            else if (!xmllint.isValid())
                throw std::runtime_error(file + " is not valid\n"
                + xmllint.readAllStandardOutput().constData());
        }

        void BodySectionPersonalizing::setNewTargetValue(QString const& nameBodydim, const QVariant &value) {
            myBodySectionpersonalizer.BodyDimension_setTargetValue(nameBodydim.toStdString(), value.toDouble());
            emit this->bodySectionSourceTargetChanged();
            emit this->anthropoModelChanged();
        }


        void BodySectionPersonalizing::setHeightcontrolPoints(const QString &value) {
            if (value.toStdString() == myBodySectionpersonalizer.heightcontrolPoints())
                return;
            myBodySectionpersonalizer.setHeightcontrolPoints(value.toStdString());
            updateBodysectionDisplay();

        }

        QString BodySectionPersonalizing::heightcontrolPoints() const {
            if (myBodySectionpersonalizer.heightcontrolPointsDefined())
                return QString::fromStdString(myBodySectionpersonalizer.heightcontrolPoints());
            return QString("");
        }

        QString BodySectionPersonalizing::getHbmHeight() const {
            std::string valuestr = std::to_string(Context::instance().project().model().metadata().anthropometry().height.value());
            return QString::fromStdString(valuestr);
        }

        void BodySectionPersonalizing::setTargetHeight(const QString &value) {
            if (value.toDouble() == myBodySectionpersonalizer.targetHeight())
                return;
            myBodySectionpersonalizer.setTargetHeight(value.toDouble());
            emit this->targetHeightChanged();
            emit this->anthropoModelChanged();
        }

        QString BodySectionPersonalizing::targetHeight() const {
            return QString::fromStdString(std::to_string(myBodySectionpersonalizer.targetHeight()));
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
            setOperationSignals(true);
            void(*saveKrigingControlPointsWrapper)(piper::BodySectionPersonalizing::BodySectionPersonalizing*, void (BodySectionPersonalizing::*)(std::string const&), std::string const&)
                = &piper::wrapClassMethodCall<BodySectionPersonalizing, void (BodySectionPersonalizing::*)(std::string const&), std::string const&>;
            Context::instance().performAsynchronousOperation(std::bind(saveKrigingControlPointsWrapper, this,
                &BodySectionPersonalizing::doSaveKrigingControlPoints, name.toStdString()),
                false, false, false, false, false);
        }

        void BodySectionPersonalizing::doSaveKrigingControlPoints(std::string const &name) {
            pInfo() << START << "Save Control points source and targets.";
            VCoord source, target;
            myBodySectionpersonalizer.getControlPoints(source, target);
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
            InteractionControlPoint ctrlPt(name);
            ctrlPt.setControlPointRole(InteractionControlPoint::ControlPointRole::CONTROLPOINT_SOURCE);
            for (auto const& cur : source) {
                ctrlPt.getControlPt3dCont().push_back(cur);
            }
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

        void BodySectionPersonalizing::setOperationSignals( bool moduleData) {
            disconnect(&Context::instance(), &Context::operationFinished, this, &BodySectionPersonalizing::updateModuleGUI);
            if (moduleData)
                connect(&Context::instance(), &Context::operationFinished, this, &BodySectionPersonalizing::updateModuleGUI);
        }

        void BodySectionPersonalizing::updateModuleGUI() {
            // signal to update all models of the module
            emit this->hbmlandmarksChanged();
            emit this->hbmskinentitiesChanged();
            emit this->hbmcontrolpointsChanged();
            emit this->anthropoModelChanged();

            emit this->modelBodySegmentChanged();
            emit this->modelBodysectionChanged();
            emit this->modelBodydimChanged();

            emit this->currentBodySegmentChanged();
            emit this->currentBodysectionChanged();
            emit this->currentBodydimChanged();

            emit m_hbmcontrolpoints->dataChanged();
            emit this->optionScaleSkeletonChanged();
            emit this->targetHeightChanged();
        }

        QString BodySectionPersonalizing::getCurrentBodySectionDim() const {
            return QString::fromStdString(m_currentBodySectiondim);
        }

        QString BodySectionPersonalizing::getCurrentBodyDim() const {
            return QString::fromStdString(m_currentBodydim);
        }

        void BodySectionPersonalizing::generatePreview() {
            setOperationSignals(false);
            void(*generatePreviewWrapper)(piper::BodySectionPersonalizing::BodySectionPersonalizing*, void (piper::BodySectionPersonalizing::BodySectionPersonalizing::*)())
                = &piper::wrapClassMethodCall < piper::BodySectionPersonalizing::BodySectionPersonalizing, void (piper::BodySectionPersonalizing::BodySectionPersonalizing::*)() >;
            Context::instance().performAsynchronousOperation(std::bind(generatePreviewWrapper, this, &piper::BodySectionPersonalizing::BodySectionPersonalizing::doGeneratePreview),
                false, false, false, false, false);
        }

        void BodySectionPersonalizing::doGeneratePreview() {
            pInfo() << START << "generation of the preview: only skin entity is deformed.";

            FEModel femodel = Context::instance().project().model().fem();

            bool checkIndex = femodel.getMeshDefType() == MeshDefType::INDEX;
            //look for entity skin(s)
            std::vector<std::string> listskins;
            hbm::Metadata::EntityCont const& entities = Context::instance().project().model().metadata().entities();
            if (entities.size() > 0) {
                for (auto const& cur : entities) {
                    if (cur.first.substr(0, 4) == "Skin")
                        listskins.push_back(cur.first);
                }
            }
            if (listskins.size() == 0) {
                pCritical() << "No skins entities are defined in the current model: it is not possible to generate the preview of the deformation.";
                return;
            }

            // get nodes ids
            VId skinnodeids;
            for (auto const& cur : listskins) {
                VId curskinnodeids;
                Context::instance().project().model().metadata().entity(cur).getEntityNodesIds(Context::instance().project().model().fem(), curskinnodeids);
                skinnodeids.insert(skinnodeids.end(), curskinnodeids.begin(), curskinnodeids.end());
            }
            //get unique node ids
            SId s(skinnodeids.begin(), skinnodeids.end());
            skinnodeids.assign(s.begin(), s.end());
            Nodes nodes_before, nodes_after;
            // get copy of nodes that define entities skin(s)
            for (auto const& cur : skinnodeids) {
                NodePtr nd(new Node(*femodel.get<Node>(cur)));
                nodes_before.setEntity(NodePtr(nd));
            }

            //// check if VTK rep for entitites has been already generated
            //if (!Context::instance().display().HasActor(listskins[0]))
            //    Context::instance().display().s

            // extract VTK mesh entities to display them
            for (auto const& cur : listskins) {
                vtkSmartPointer<vtkPolyData> curentity = vtkSmartPointer<vtkPolyData>::New();
                curentity->DeepCopy(Context::instance().project().model().fem().getFEModelVTK()->getEntity2DElements(cur));
                if (curentity == nullptr)
                    pWarning() << "Missing mesh display for entity: " << cur << ".";
                m_previewmodels[cur] = curentity;
            }

            // Kriging on skins entities for preview
            VCoord coord_source, coord_target;
            myBodySectionpersonalizer.getControlPoints(coord_source, coord_target);
            KrigingPiperInterface m_kriging;
            m_kriging.clearSystemMatrix();
            m_kriging.setControlPoints(coord_source, coord_target);
            m_kriging.compute();
            nodes_after = nodes_before;
            m_kriging.applyDeformation(nodes_before, &nodes_after);
            // update m_previewmodels
            for (auto & cur : m_previewmodels) {
                vtkSmartPointer<vtkIntArray> nid = vtkIntArray::SafeDownCast(cur.second->GetPointData()->GetArray("nid"));
                bool isMeshDefIndex = femodel.getMeshDefType() == MeshDefType::INDEX;
                for (int i = 0; i < nid->GetNumberOfTuples(); i++) // for each node in the vtk representation
                {
                    int feNodeId = isMeshDefIndex ? i : nid->GetValue(i);
                    if (nodes_after.getEntity(feNodeId) != nullptr) {
                        cur.second->GetPoints()->SetPoint(i, nodes_after.getEntity(feNodeId)->getCoordX(), nodes_after.getEntity(feNodeId)->getCoordY(), nodes_after.getEntity(feNodeId)->getCoordZ());
                    }
                }
                // add preview models as non persistent actors
                std::string name("preview_" + cur.first);
                Context::instance().display().AddVtkPointSet(cur.second, name, false, DISPLAY_MODE::ALL, false, true);
                // change coor and opacity
                Context::instance().display().SetObjectColor(name, 1, 0, 0, 0.5);
            }
            Context::instance().display().Refresh();
            pInfo() << DONE;
        }

        void BodySectionPersonalizing::krige() {
            setOperationSignals(true);
            void(*krigeWrapper)(piper::BodySectionPersonalizing::BodySectionPersonalizing*, void (piper::BodySectionPersonalizing::BodySectionPersonalizing::*)())
                = &piper::wrapClassMethodCall < piper::BodySectionPersonalizing::BodySectionPersonalizing, void (piper::BodySectionPersonalizing::BodySectionPersonalizing::*)() >;
            Context::instance().performAsynchronousOperation(std::bind(krigeWrapper, this, &piper::BodySectionPersonalizing::BodySectionPersonalizing::doKrige),
                false, false, false, false, false);
        }


        void BodySectionPersonalizing::doKrige() {
            pInfo() << START << "Applying kriging to the model.";

            if (Context::instance().project().model().empty()){
                pCritical() << QStringLiteral("while trying to apply kriging deformation : no model.");
            }
            HumanBodyModel& hbmref = Context::instance().project().model();
            Metadata::InteractionControlPointCont  & ctrlPtCont = hbmref.metadata().interactionControlPoints();


            // collect source & target control points coord and prepare matrix 
            VCoord coord_source, coord_target;
            myBodySectionpersonalizer.getControlPoints(coord_source, coord_target);
            KrigingPiperInterface m_kriging;
            m_kriging.clearSystemMatrix();
            m_kriging.setControlPoints(coord_source, coord_target);
            m_kriging.compute();

            // copy fem nodes
            m_nodes = piper::hbm::Nodes(hbmref.fem().getNodes());
            m_kriging.applyDeformation(hbmref.fem().getNodes(), &m_nodes);

            pInfo() << DONE;
            emit this->deformed();
        }

        void BodySectionPersonalizing::doSetResultinHistory(std::string const& historyName) {
            pInfo() << START << "Save model in history ";
            FEModel& femodel = Context::instance().project().model().fem(); //shortcut
            Context::instance().addNewHistory(QString::fromStdString(historyName));
            Context::instance().display().RemoveNonpersistentActors();
            // copy new nodes coordinates in the current model in history
            if (m_nodes.size() > 0) {
                for (auto it = m_nodes.begin(); it != m_nodes.end(); ++it)
                    femodel.getNode((*it)->getId()).set((*it)->get());
            }
            femodel.updateVTKRepresentation();
            // updaye anthropo height if necessary
            if (myBodySectionpersonalizer.optionScaleSkeleton())
                Context::instance().project().model().metadata().anthropometry().height.setValue(myBodySectionpersonalizer.targetHeight());
            std::string curmodel = Context::instance().currentModel().toStdString();
            pInfo() << DONE << "Model after Kriging deformation is saved in history as " << curmodel;
            emit Context::instance().modelUpdated();
        }

        void BodySectionPersonalizing::setResultinHistory(QString const& historyName) {
            setOperationSignals(true);
            void(*setResultinHistoryWrapper)(piper::BodySectionPersonalizing::BodySectionPersonalizing*, void (piper::BodySectionPersonalizing::BodySectionPersonalizing::*)(std::string const&), std::string const&)
                = &piper::wrapClassMethodCall < piper::BodySectionPersonalizing::BodySectionPersonalizing, void(piper::BodySectionPersonalizing::BodySectionPersonalizing::*)(std::string const&), std::string const& >;

            Context::instance().performAsynchronousOperation(std::bind(setResultinHistoryWrapper,
                this, &piper::BodySectionPersonalizing::BodySectionPersonalizing::doSetResultinHistory, historyName.toStdString()),
                false, false, false, false, false);
        }

        void BodySectionPersonalizing::hightlight_bodysegment(std::string const& segname, bool truefalse) {
            if (visualizationOn && myBodySectionpersonalizer.hasBodySegment(segname)) {
                if (!truefalse) {
                    // remove old landmark
                    for (auto const& cur : m_drawnLand)
                        Context::instance().display().RemoveActor(cur);
                    m_drawnLand.clear();
                    if (std::find(m_drawnSegment.begin(), m_drawnSegment.end(), "segment" + m_currentBodySegment) != m_drawnSegment.end())
                        Context::instance().display().SetObjectColor("segment" + m_currentBodySegment, 1, 1, 1);
                }
                else {
                    if (std::find(m_drawnSegment.begin(), m_drawnSegment.end(), "segment" + m_currentBodySegment) != m_drawnSegment.end())
                        Context::instance().display().SetObjectColor("segment" + m_currentBodySegment, 1, 0, 0);
                    //display current segment landmark
                    m_drawnLand = myBodySectionpersonalizer.getBodySegment(m_currentBodySegment).getListLandmarks();
                    if (m_drawnLand.size() > 0) {
                        for (auto const& cur : m_drawnLand) {
                            Coord curcoord = Context::instance().project().model().metadata().landmark(cur).position(Context::instance().project().model().fem());
                            vtkSmartPointer<VtkDisplayActor> pointActor = drawer.point(curcoord[0], curcoord[1], curcoord[2], SPHERE_SIZE);
                            pointActor->SetName(cur);
                            Context::instance().display().AddActor(pointActor, pointActor->GetName(), false, DISPLAY_MODE::ALL, false, false);
                        }
                    }
                }
                Context::instance().display().Refresh();
            }
        }

        void BodySectionPersonalizing::hightlight_bodysection(std::string const& sectionname, bool truefalse) {
            if (visualizationOn && myBodySectionpersonalizer.hasBodySection(sectionname)) {
                if (!truefalse) {
                    // remove old control point
                    for (auto const& cur : drawnControlPoints)
                        Context::instance().display().RemoveActor(cur);
                    drawnControlPoints.clear();
                    //remove section frame
                    Context::instance().display().RemoveActor("bodysectionframe");
                    // set non active color for contour
                    if (std::find(drawnContour.begin(), drawnContour.end(), "contour" + m_currentBodysection) != drawnContour.end())
                        Context::instance().display().SetObjectColor("contour" + m_currentBodysection, 1, 1, 1);
                    // set non active color the body segment that support the body section
                    std::string segname = myBodySectionpersonalizer.getBodySection(m_currentBodysection).bodySegment();
                    if (segname.size() > 0)
                        Context::instance().display().SetObjectColor("segment" + segname, 1, 1, 1);

                    //same for target contour
                    if (drawnContourTarget.find(m_currentBodysection) != drawnContourTarget.end())
                        drawnContourTarget[m_currentBodysection]->GetProperty()->SetDiffuseColor(0, 0, 1);
                }
                else {
                    // display section frame
                    if (m_currentBodysection.size() > 0) {
                        // set active color for contour
                        if (std::find(drawnContour.begin(), drawnContour.end(), "contour" + m_currentBodysection) != drawnContour.end())
                            Context::instance().display().SetObjectColor("contour" + m_currentBodysection, 1, 0, 0);
                        //same for target contour
                        if (drawnContourTarget.find(m_currentBodysection) != drawnContourTarget.end())
                            drawnContourTarget[m_currentBodysection]->GetProperty()->SetDiffuseColor(1, 0, 0);
                        // body section actors
                        BodySection& current = myBodySectionpersonalizer.getBodySection(m_currentBodysection);
                        // set red the body segment that support the body section
                        std::string segname = current.bodySegment();
                        if (segname.size() > 0)
                            Context::instance().display().SetObjectColor("segment" + segname, 1, 0, 0);
                        // display section frame
                        double const* tmp = current.getMatrix();
                        double tmp_transpose[16];
                        for (int i = 0; i < 4; ++i) {
                            for (int j = 0; j < 4; ++j) {
                                double value = tmp[i + j * 4];
                                tmp_transpose[j + i * 4] = value;
                            }
                        }
                        Context::instance().display().AddAxesActor(drawer.frame(tmp_transpose, 50.0), "bodysectionframe", false);
                        // display control points
                        std::vector<hbm::Coord> const& points = current.getControlPoints();
                        if (points.size() > 0) {
                            int count = 0;
                            for (auto const& cur : points){
                                vtkSmartPointer<VtkDisplayActor> pointActor = drawer.point(cur[0], cur[1], cur[2], SPHERE_SIZE);
                                drawnControlPoints.push_back("control_points" + count);
                                Context::instance().display().AddActor(drawer.point(cur[0], cur[1], cur[2], SPHERE_SIZE), "control_points" + count, false, DISPLAY_MODE::ALL, false, false);
                                count++;
                            }
                        }
                    }
                }
                Context::instance().display().Refresh();
            }
        }

        void BodySectionPersonalizing::hightlight_bodydim(std::string const& dimname, bool truefalse) {
            if (visualizationOn && myBodySectionpersonalizer.hasBodyDimension(dimname)) {
                if (!truefalse) {
                    // get list of associated bodysections
                    std::map<std::string, double> const listbodysections = myBodySectionpersonalizer.getAssociatedBodySection(m_currentBodydim);
                    for (auto const& cur : listbodysections) {
                        // set active color for contour
                        if (std::find(drawnContour.begin(), drawnContour.end(), "contour" + cur.first) != drawnContour.end())
                            Context::instance().display().SetObjectColor("contour" + cur.first, 1, 1, 1);
                        //same for target contour
                        if (drawnContourTarget.find(cur.first) != drawnContourTarget.end())
                            drawnContourTarget[cur.first]->GetProperty()->SetDiffuseColor(1, 1, 1);
                    }
                }
                else {
                    // get list of associated bodysections
                    std::map<std::string, double> const listbodysections = myBodySectionpersonalizer.getAssociatedBodySection(m_currentBodydim);
                    for (auto const& cur : listbodysections) {
                        // set active color for contour
                        if (std::find(drawnContour.begin(), drawnContour.end(), "contour" + cur.first) != drawnContour.end())
                            Context::instance().display().SetObjectColor("contour" + cur.first, 1, 0, 0);
                        //same for target contour
                        if (drawnContourTarget.find(cur.first) != drawnContourTarget.end())
                            drawnContourTarget[cur.first]->GetProperty()->SetDiffuseColor(1, 0, 0);
                    }
                }
                Context::instance().display().Refresh();
            }


        }

        void BodySectionPersonalizing::hightlight_bodysectiondim(std::string const& sectiondimname, bool truefalse) {
            if (visualizationOn && myBodySectionpersonalizer.hasBodySection(sectiondimname)) {
                if (!truefalse) {
                    // set non active color for contour
                    if (std::find(drawnContour.begin(), drawnContour.end(), "contour" + sectiondimname) != drawnContour.end())
                        Context::instance().display().SetObjectColor("contour" + sectiondimname, 1, 1, 1);
                    //same for target contour
                    if (drawnContourTarget.find(sectiondimname) != drawnContourTarget.end())
                        drawnContourTarget[sectiondimname]->GetProperty()->SetDiffuseColor(1, 0, 0);
                }
                else {
                    // set active color for contour
                    if (std::find(drawnContour.begin(), drawnContour.end(), "contour" + sectiondimname) != drawnContour.end())
                        Context::instance().display().SetObjectColor("contour" + sectiondimname, 0, 1, 0);
                    //same for target contour
                    if (drawnContourTarget.find(sectiondimname) != drawnContourTarget.end())
                        drawnContourTarget[sectiondimname]->GetProperty()->SetDiffuseColor(0, 1, 0);

                }
                Context::instance().display().Refresh();
            }
        }


    }
}


 
