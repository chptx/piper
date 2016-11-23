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
#include <vtkCutter.h>

#include "kriging/KrigingPiperInterface.h"


namespace piper {
    using namespace hbm;
    using namespace anthropometricmodel;

    namespace anthropoPersonalizing {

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
            case NameSectionRole: return items[index.row()]->m_nameComp;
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
            case NameSectionRole: items[index.row()]->m_nameComp = value.toString(); break;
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


        void BodySectionSourceTargetTable::construct(anthropometricmodel::AnthropoModel& personalizer) {
            items.clear();
            this->beginResetModel();
            std::vector<std::string> listdim = personalizer.listAnthropoBodyDimension();
            for (auto const& dim : listdim) {
                if (personalizer.getAnthropoBodyDimension(dim).getType() != AnthropoDimensionType::SEGMENT_LENGTH) {
                    std::string const& refsection = personalizer.getAnthropoBodyDimension(dim).getReferenceAnthropoComponent();
                    AnthropoDimensionType const& type = personalizer.getAnthropoBodyDimension(dim).getType();
                    double value = personalizer.getDimensionValue( dim);
                    double const& targetvalue = personalizer.getAnthropoBodyDimension(dim).getTargetValue();
                    ModelBodySectionSourceTargetItem* tmp = new ModelBodySectionSourceTargetItem(dim, type, refsection, value, targetvalue);
                    items.append(tmp);
                }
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


        void BodyLengthSourceTargetTable::construct(anthropometricmodel::AnthropoModel& personalizer) {
            items.clear();
            this->beginResetModel();
            std::vector<std::string> listdim = personalizer.listAnthropoBodyDimension();
            for (auto const& dim : listdim) {
                if (personalizer.getAnthropoBodyDimension(dim).getType() == AnthropoDimensionType::SEGMENT_LENGTH) {
                    std::string const& refsection = personalizer.getAnthropoBodyDimension(dim).getReferenceAnthropoComponent();
                    AnthropoDimensionType const& type = personalizer.getAnthropoBodyDimension(dim).getType();
                    double value = personalizer.getDimensionValue( dim);
                    double const& targetvalue = personalizer.getAnthropoBodyDimension(dim).getTargetValue();
                    ModelBodyLengthSourceTargetItem* tmp = new ModelBodyLengthSourceTargetItem(dim, refsection, value, targetvalue);
                    items.append(tmp);
                }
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
            : m_anthropoModel(Context::instance().project().anthropoModel())
            , m_hbmlandmarks(new ListModel())
            , m_hbmskinentities(new ListModel())
            , m_hbmcontrolpoints(new ListModel())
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
            , m_modelAnthropoComp(new ModelAssBodySection())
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

            connect(this, &BodySectionPersonalizing::modelBodydimChanged, this, &BodySectionPersonalizing::currentBodyDimChanged);
            connect(this, &BodySectionPersonalizing::modelBodydimChanged, this, &BodySectionPersonalizing::modelDimensionSectionChanged);
            connect(this, &BodySectionPersonalizing::modelBodydimChanged, this, &BodySectionPersonalizing::modelDimensionSegmentChanged);


            // connection signal to update GUI

            connect(this, &BodySectionPersonalizing::currentBodyDimChanged, this, &BodySectionPersonalizing::anthropoModelChanged);
            connect(this, &BodySectionPersonalizing::currentBodyDimChanged, this, &BodySectionPersonalizing::modelAnthropoCompChanged);
            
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
            //if (m_listAnthropoSection != nullptr) {
            //    m_listAnthropoSection->clear();
            //    delete m_listAnthropoSection;
            //}
            //if (m_listAnthropoSegment != nullptr) {
            //    m_listAnthropoSegment->clear();
            //    delete m_listAnthropoSegment;
            //}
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
                setOperationSignals(true, true);
                void(*initModuleDataWrapper)(piper::anthropoPersonalizing::BodySectionPersonalizing*, void (BodySectionPersonalizing::*)())
                    = &piper::wrapClassMethodCall < BodySectionPersonalizing, void (BodySectionPersonalizing::*)() > ;

                Context::instance().performAsynchronousOperation(std::bind(initModuleDataWrapper,
                    this, &piper::anthropoPersonalizing::BodySectionPersonalizing::doInitModuleData),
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
            m_anthropoModel = Context::instance().project().anthropoModel();
            pInfo() << INFO << "Initialisation of body section personalizer.";
            m_anthropoModel.setModel(&Context::instance().project().model());
            m_anthropoModel.initTargets();
            m_anthropoModel.setOptionScaleSkeleton(anthropometricmodel::OptionScaleSkeleton::CONTROLPOINT_SET);
            emit this->anthropoModelChanged();
            //
        }

        void BodySectionPersonalizing::updateBodysectionDisplay() {
            if (visualizationOn) {
                HumanBodyModel const*const phbm = &Context::instance().project().model();
                // remove module actor:
                deleteModuleActors();
                // display of body segment
                std::vector<std::string> listBodyseg = m_anthropoModel.listAnthropoBodySegment();
                if (listBodyseg.size() > 0) {
                    vtkIdType list[2];
                    for (auto const& cur : listBodyseg) {
                        vtkSmartPointer<vtkPolyData> segment = vtkSmartPointer<vtkPolyData>::New();
                        segment->Allocate();
                        vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
                        std::vector<hbm::Coord> segcoord = m_anthropoModel.getAnthropoBodySegment(cur).getSegmentCoord(phbm);
                        points->SetNumberOfPoints(segcoord.size());
                        segment->SetPoints(points);
                        int count = 0;
                        for (auto const& curcood : segcoord) {
                            points->SetPoint(count, curcood[0], curcood[1], curcood[2]);
                            count++;
                        }
                        for (size_t n = 0; n < segcoord.size(); n++) {
                            list[0] = n; list[1] = n + 1;
                            segment->InsertNextCell(VTK_LINE, 2, list);
                        }
                        m_drawnSegment.push_back("segment" + cur);
                        Context::instance().display().AddActor(drawer.polyLine(segment->GetPoints()), "segment" + cur, false, DISPLAY_MODE::ALL); // maybe need a different display mode for contours
                    }
                }
                // display of VTK to generate contour of intersections for source contour
                std::vector<std::string> listBodysections = m_anthropoModel.listAnthropoBodySection();
                if (listBodysections.size() > 0) {
                    for (auto const& cur : listBodysections) {
                        vtkSmartPointer<vtkCutter>const& cutter = m_anthropoModel.getBodySectioncontour(cur);
                        if (m_anthropoModel.getAnthropoBodySection(cur).isDefined()) {
                            Context::instance().display().AddVtkPointSet(cutter->GetOutput(), "contour" + cur, false, DISPLAY_MODE::ALL, false, false);
                            //drawnContour["contour" + cur] = (*(Context::instance().display().GetDisplayActors()))["contour" + cur]; // store the pointer to the contour
                        }
                    }
                }
                // display of targets
                if (m_showtarget) {
                    //std::vector<std::string> listtarget = m_anthropoModel.getListTargets();
                    //if (listtarget.size() > 0) {
                    //    for (auto const& cur : listtarget) {
                    //        if (m_anthropoModel.getBodySectionTarget(cur).isDefined()) {
                    //            Eigen::Matrix3Xd const& curcontour = m_anthropoModel.getBodySectionTarget(cur).getContour();
                    //            vtkSmartPointer<vtkPolyData> vtkcontour = vtkSmartPointer<vtkPolyData>::New();
                    //            vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
                    //            vtkcontour->Allocate();
                    //            vtkcontour->SetPoints(points);
                    //            vtkcontour->GetPoints()->SetNumberOfPoints(curcontour.cols());
                    //            vtkIdType list[2];
                    //            for (int n = 0; n < curcontour.cols(); ++n) {
                    //                vtkcontour->GetPoints()->SetPoint(n, curcontour.col(n)[0], curcontour.col(n)[1], curcontour.col(n)[2]);
                    //            }
                    //            // insert elements 1D
                    //            for (auto n = 0; n < curcontour.cols() - 1; ++n) {
                    //                list[0] = n; list[1] = n + 1;
                    //                vtkcontour->InsertNextCell(VTK_LINE, 2, list);
                    //            }
                    //            list[0] = curcontour.cols() - 1; list[1] = 0;
                    //            vtkcontour->InsertNextCell(VTK_LINE, 2, list);

                    //            drawnContourTarget[cur] = drawer.polyLine(vtkcontour->GetPoints());
                    //            //drawnContourTarget[cur]->GetProperty()->SetDiffuseColor(0, 204, 255);
                    //            Context::instance().display().AddActor(drawnContourTarget[cur], cur, false, DISPLAY_MODE::ALL); // maybe need a different display mode for contours
                                //Context::instance().display().SetObjectColor(cur, BODYSEC_COLOR_TARGET);
                    //        }
                    //    }
                    //}
                }
                if (m_showtargetcontrolpoint) {
                    //std::vector<std::string> listtarget = m_anthropoModel.getListTargets();
                    //for (auto const& cur : listtarget) {
                    //    // display control points
                    //    if (m_anthropoModel.getBodySectionTarget(cur).isDefined()) {
                    //        std::vector<hbm::Coord> const& points = m_anthropoModel.getBodySectionTarget(cur).getControlPoints();
                    //        for (auto const& curpoint : points) {
                    //            vtkSmartPointer<VtkDisplayActor> pointActor = drawer.point(curpoint[0], curpoint[1], curpoint[2], SPHERE_SIZE);
                    //            drawnControlPointsTarget[cur].push_back(pointActor);
                    //            Context::instance().display().AddActor(pointActor, pointActor->GetName(), false, DISPLAY_MODE::ALL, false, false);
                                //Context::instance().display().SetObjectColor(pointActor->GetName(), BODYSEC_COLOR_TARGET);
                    //        }
                    //    }
                    //}
                }
                // display of control points source & target for height scaling
                if (m_anthropoModel.getOptionScaleSkeleton() == OptionScaleSkeleton::CONTROLPOINT_SET && m_showtargetcontrolpoint) {
                    std::vector<hbm::Coord> const& points_source = m_anthropoModel.controlpointsHeight_source();
                    std::vector<hbm::Coord> const& points_target = m_anthropoModel.controlpointsHeight_target();
                    if (points_source.size() > 0) {
                        unsigned int count = 0;
                        for (auto const& curpoint : points_source) {
                            vtkSmartPointer<VtkDisplayActor> pointActor = drawer.point(curpoint[0], curpoint[1], curpoint[2], SPHERE_SIZE);
                            pointActor->SetName("ControlPointsHeightSource_" + std::to_string(count));
                            drawnControlPointsHeightSource[pointActor->GetName()] = pointActor;
                            Context::instance().display().AddActor(pointActor, pointActor->GetName(), false, DISPLAY_MODE::ALL, false, false);
                            //Context::instance().display().SetObjectColor(pointActor->GetName(), BODYSEC_COLOR_HEIGHTSRC);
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
                            //Context::instance().display().SetObjectColor(pointActor->GetName(), BODYSEC_COLOR_HEIGHTTRG);
                            count++;
                        }
                    }

                }
                // Context::instance().display().Refresh() will be done in the end of updateCurrentBodysectionDisplay, no need to call it yet
                // update current bodysection display
                //hightlight_bodysection(m_currentBodysection);
                hightlight_bodydim(m_currentBodydim);
                //hightlight_anthropoComp(m_currentAnthropoComp);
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

        void BodySectionPersonalizing::importAnthropoModel(QUrl filename){
            if (Context::instance().hasModel()) {
                setOperationSignals(true, true);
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
            setOperationSignals(false, false);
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

            m_anthropoModel.read(filename);
            std::vector<std::string> listbodysect = m_anthropoModel.listAnthropoBodySection();
            std::vector<std::string> listbodyseg = m_anthropoModel.listAnthropoBodySegment();
            m_anthropoModel.check();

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
            std::vector<std::string> listingdim = m_anthropoModel.listAnthropoBodyDimension();
            std::string msgdim;
            if (listingdim.size() > 0) {
                msgdim = listingdim[0];
                for (size_t n = 1; n < listingdim.size(); ++n)
                    msgdim = msgdim + " - " + listingdim[n];
            }
            else msgdim = " No body Dimension defined.";
            pInfo() << INFO << "Body Dimensions : " << msgdim;
            pInfo() << DONE;

            doInitpersonalizer();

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
                m_lislandmarkprox->construct(m_anthropoModel.getAnthropoBodySegment(m_currentBodySegment).getProxLandmarks());
            return m_lislandmarkprox;
        }

        ModelTable* BodySectionPersonalizing::lislandmarkdist() const {
            m_lislandmarkdist->clear();
            if (m_currentBodySegment.size() > 0)
                m_lislandmarkdist->construct(m_anthropoModel.getAnthropoBodySegment(m_currentBodySegment).getDistLandmarks());
            return m_lislandmarkdist;
        }

        ModelTable* BodySectionPersonalizing::skinRegion() const {
            m_skinregion->clear();
            if (m_currentBodysection.size() > 0)
                m_skinregion->construct(m_anthropoModel.getAnthropoBodySection(m_currentBodysection).getSkinEntity());
            return m_skinregion;
        }

        ModelTableCombo* BodySectionPersonalizing::modelBodydim() {
            m_modelBodydim->clear();
            std::vector< std::string> list = m_anthropoModel.listAnthropoBodyDimension();
            std::vector<std::string> dimname, dimref;
            std::vector<AnthropoDimensionType> dim;
            for (auto const& cur : list) {
                dimname.push_back(cur);
                dimref.push_back(m_anthropoModel.getAnthropoBodyDimension(cur).getReferenceAnthropoComponent());
                dim.push_back(m_anthropoModel.getAnthropoBodyDimension(cur).getType());
            }
            m_modelBodydim->construct(dimname, dim, dimref);
            return m_modelBodydim;
        }

        ModelTableCombo* BodySectionPersonalizing::modelDimensionSegment() {
            m_modelDimensionSegment->clear();
            std::vector< std::string> list = m_anthropoModel.listAnthropoBodyDimension();
            std::vector<std::string> dimname, dimref;
            std::vector<AnthropoDimensionType> dim;
            for (auto const& cur : list) {
                if (isSegmentDimensionType(m_anthropoModel.getAnthropoBodyDimension(cur).getType())) {
                    dimname.push_back(cur);
                    dimref.push_back(m_anthropoModel.getAnthropoBodyDimension(cur).getReferenceAnthropoComponent());
                    dim.push_back(m_anthropoModel.getAnthropoBodyDimension(cur).getType());
                }
            }
            m_modelDimensionSegment->construct(dimname, dim, dimref);
            return m_modelDimensionSegment;
        }
        
        ModelTableCombo* BodySectionPersonalizing::modelDimensionSection() {
            std::cout << "modelDimensionSection" << std::endl;
            m_modelDimensionSection->clear();
            std::vector< std::string> list = m_anthropoModel.listAnthropoBodyDimension();
            std::vector<std::string> dimname, dimref;
            std::vector<AnthropoDimensionType> dim;
            for (auto const& cur : list) {
                if (!isSegmentDimensionType(m_anthropoModel.getAnthropoBodyDimension(cur).getType())) {
                    std::cout << "modelDimensionSection" << cur << std::endl;
                    dimname.push_back(cur);
                    dimref.push_back(m_anthropoModel.getAnthropoBodyDimension(cur).getReferenceAnthropoComponent());
                    dim.push_back(m_anthropoModel.getAnthropoBodyDimension(cur).getType());
                }
            }
            std::cout << "modelDimensionSection construct" << std::endl;
            m_modelDimensionSection->construct(dimname, dim, dimref);
            std::cout << "modelDimensionSection construct ok" << std::endl;
            return m_modelDimensionSection;
        }
        ModelAssBodySection* BodySectionPersonalizing::modelAnthropoComp() const {
            m_modelAnthropoComp->clear();
            if (m_currentBodydim.size() > 0) {
                m_modelAnthropoComp->construct(m_anthropoModel.getAnthropoBodyDimension(m_currentBodydim).getAnthropoComponent());
            }
            return m_modelAnthropoComp;
        }

		QStringList BodySectionPersonalizing::listBodysection() {
            m_listBodysection->clear();
            std::vector<std::string> vlist;
            vlist.push_back("Select");
            std::vector<std::string> vbodysection = m_anthropoModel.listAnthropoBodySection();
            vlist.insert(vlist.end(), vbodysection.begin(), vbodysection.end());
            m_listBodysection->init(vlist);
            return m_listBodysection->data();
        }

        QStringList BodySectionPersonalizing::listBodySegment() {
            m_listBodySegment->clear();
            std::vector<std::string> vlist;
            vlist.push_back("Select");
            std::vector<std::string> vbodysection = m_anthropoModel.listAnthropoBodySegment();
            vlist.insert(vlist.end(), vbodysection.begin(), vbodysection.end());
            m_listBodySegment->init(vlist);
            return m_listBodySegment->data();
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

        void BodySectionPersonalizing::setCurrentBodySegment(QString const& segmentname) {
            if (m_currentBodySegment != segmentname.toStdString()) {
                m_currentBodySegment = segmentname.toStdString();
                emit currentBodySegmentChanged();
            }
        }
        
        bool BodySectionPersonalizing::renameBodySegment(QString const& oldname, QString const& newname) {
            if (oldname != newname && !m_anthropoModel.hasAnthropoBodySegment(oldname.toStdString()) && m_anthropoModel.hasAnthropoBodySegment(newname.toStdString())) {
                m_anthropoModel.renameAnthropoComponent(AnthropoComponentType::SEGMENT, oldname.toStdString(), newname.toStdString());
                m_currentBodySegment = newname.toStdString();
                emit this->modelBodySegmentChanged();
                return true;
            }
            else return false;
        }

        bool BodySectionPersonalizing::renameBodysection(QString const& oldname, QString const& newname) {
            if (oldname != newname && !m_anthropoModel.hasAnthropoBodySection(oldname.toStdString()) && m_anthropoModel.hasAnthropoBodySection(newname.toStdString())) {
                m_anthropoModel.renameAnthropoComponent(AnthropoComponentType::SECTION, oldname.toStdString(), newname.toStdString());
                m_currentBodysection = newname.toStdString();
                emit this->modelBodysectionChanged();
                return true;
            }
            else return false;
        }

        bool BodySectionPersonalizing::renameBodydim(QString const& oldname, QString const& newname) {
            if (oldname != newname && !m_anthropoModel.hasAnthropoBodyDimension(oldname.toStdString()) && m_anthropoModel.hasAnthropoBodyDimension(newname.toStdString())) {
                m_anthropoModel.renameAnthropoComponent(AnthropoComponentType::DIMENSION, oldname.toStdString(), newname.toStdString());
                m_currentBodydim = newname.toStdString();
                emit this->modelBodydimChanged();
                return true;
            }
            else return false;
        }


        void BodySectionPersonalizing::deleteBodySegment(QString const& segmentname) {
            m_currentBodySegment = "";
            m_anthropoModel.deleteAnthropoComponent(AnthropoComponentType::SEGMENT, segmentname.toStdString());
            emit this->modelBodySegmentChanged();
        }
        
        void BodySectionPersonalizing::deleteBodysection(QString const& sectionname) {
			m_currentBodysection = "";
            m_anthropoModel.deleteAnthropoComponent(AnthropoComponentType::SECTION, sectionname.toStdString());
            emit this->modelBodysectionChanged();
        }

        void BodySectionPersonalizing::deleteBodydim(QString const& sectionname) {
            m_currentBodydim = "";
            m_anthropoModel.deleteAnthropoComponent(AnthropoComponentType::DIMENSION, sectionname.toStdString());
            emit this->modelBodydimChanged();
        }

        bool BodySectionPersonalizing::newBodySegment(QString const& segmentname) {
            if (!m_anthropoModel.hasAnthropoBodySegment(segmentname.toStdString())) {
                m_anthropoModel.newAnthropoComponent(AnthropoComponentType::SEGMENT, segmentname.toStdString());
                m_currentBodySegment = segmentname.toStdString();
                emit this->modelBodySegmentChanged();
                return true;
            }
            else
                return false;
        }
        
        bool BodySectionPersonalizing::newBodysection(QString const& sectionname) {
            if (!m_anthropoModel.hasAnthropoBodySection(sectionname.toStdString())) {
                m_anthropoModel.newAnthropoComponent(AnthropoComponentType::SECTION, sectionname.toStdString());
                m_currentBodysection = sectionname.toStdString();
                emit this->modelBodysectionChanged();
                return true;
            }
            else
                return false;
		}

        bool BodySectionPersonalizing::newBodydim(QString const& dimname, QString const& type) {
            if (!m_anthropoModel.hasAnthropoBodyDimension(dimname.toStdString())) {
                m_anthropoModel.newAnthropoComponent(AnthropoComponentType::DIMENSION, dimname.toStdString());
                m_anthropoModel.getAnthropoBodyDimension(dimname.toStdString()).setType(type.toStdString());
                m_currentBodydim = dimname.toStdString();
                emit this->modelBodydimChanged();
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
            AnthropoBodyDimension& dimension =  m_anthropoModel.getAnthropoBodyDimension(dimname.toStdString());
            //get old type
            //std::string oldtype_str = anthropometricmodel::AnthropoDimensionType_str[(unsigned int)dimension.getType()];
            std::string newtype_str = dimtype.toStdString();
            dimension.setType(AnthropoBodyDimension::AnthropoBodyDimensionTypefromString(newtype_str));
            //if (0 != oldtype_str.substr(0, 6).compare(newtype_str.substr(0, 6))) {
            //    dimension.removeReferenceAnthropoComponent();
            //    std::map<std::string, double> const& listcomp = dimension.getAnthropoComponent();
            //    for (auto const& cur : listcomp)
            //        dimension.removeAnthropoComponent(cur.first);
            //    //setCurrentAnthropoComp("");
            //    emit this->modelAnthropoCompChanged();
            //}
            //emit this->modelBodydimChanged();
            m_anthropoModel.computeTargetsComponent();
            //emit this->currentBodyDimChanged();
        }

        bool BodySectionPersonalizing::setBodydimRef(QString const& dimname, QString const& dimref) {
            if ((isSegmentDimensionType(m_anthropoModel.getAnthropoBodyDimension(dimname.toStdString()).getType()) && m_anthropoModel.hasAnthropoBodySegment(dimref.toStdString())) ||
                (!isSegmentDimensionType(m_anthropoModel.getAnthropoBodyDimension(dimname.toStdString()).getType()) && m_anthropoModel.hasAnthropoBodySection(dimref.toStdString()))) {
                m_anthropoModel.getAnthropoBodyDimension(dimname.toStdString()).setReferenceAnthropoComponent(dimref.toStdString());
                //emit this->modelBodydimChanged();
                m_anthropoModel.computeTargetsComponent();
                //emit this->currentBodyDimChanged();
                return true;
            }
            return false;
        }

        void BodySectionPersonalizing::removeBodydimRef(QString const& dimname) {
            m_anthropoModel.getAnthropoBodyDimension(dimname.toStdString()).removeReferenceAnthropoComponent();
            emit this->modelBodydimChanged();
        }


        void BodySectionPersonalizing::setCurrentAnthropoComp(QString const& compname) {
            //hightlight_anthropoComp(m_currentAnthropoComp, false);
            m_currentAnthropoComp = compname.toStdString();
            //hightlight_anthropoComp(m_currentAnthropoComp);
            emit currentAnthropoCompChanged();
		}

        void BodySectionPersonalizing::setAnthropoCompWeight(QString const& dimname, QString const& compname, const QVariant &weight) {
            std::map<std::string, double> const& bodydimmass = m_anthropoModel.getAnthropoBodyDimension(dimname.toStdString()).getAnthropoComponent();
            if (bodydimmass.at(compname.toStdString()) != weight.toDouble()) {
                m_anthropoModel.getAnthropoBodyDimension(dimname.toStdString()).setAnthropoComponent(compname.toStdString(), weight.toDouble());
                emit this->modelBodydimChanged();
                m_anthropoModel.computeTargetsComponent();
                setCurrentAnthropoComp(compname);
            }
        }

		bool BodySectionPersonalizing::optionCenter() const  {
            if (m_currentBodysection.size() > 0) {
				return m_anthropoModel.getAnthropoBodySection(m_currentBodysection).hasControlPointatCenter();
            }
			else return false;
		}

		void BodySectionPersonalizing::setOptionCenter(const QVariant &value) {
			if (value == optionCenter())
				return;
            if (m_currentBodysection.size() > 0) {
                m_anthropoModel.getAnthropoBodySection(m_currentBodysection).setControlPointatCenter( value.toBool());
                emit this->anthropoModelChanged();
            }
		}

        bool BodySectionPersonalizing::optionMinMaxWidth() const  {
            if (m_currentBodysection.size() > 0) {
				return m_anthropoModel.getAnthropoBodySection(m_currentBodysection).hasControlPointatMinMaxWidth();
            }
            else return false;
        }

		void BodySectionPersonalizing::setOptionMinMaxWidth(const QVariant &value) {
			if (value == optionMinMaxWidth())
				return;
			if (m_currentBodysection.size() > 0) {
                m_anthropoModel.getAnthropoBodySection(m_currentBodysection).setControlPointatMinMaxWidth(value.toBool());
                emit this->anthropoModelChanged();

            }
        }
        
        bool BodySectionPersonalizing::optionMinMaxDepth() const  {
            if (m_currentBodysection.size() > 0) {
				return m_anthropoModel.getAnthropoBodySection(m_currentBodysection).hasControlPointatMinMaxDepth();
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
                m_anthropoModel.getAnthropoBodySection(m_currentBodysection).setControlPointatMinMaxDepth(value.toBool());
                emit this->anthropoModelChanged();

            }
        }

        QString BodySectionPersonalizing::optionAngularPosition() const  {
            if (m_currentBodysection.size() > 0) {
				QString strvalues = angularPositiontoQstring(m_anthropoModel.getAnthropoBodySection(m_currentBodysection).getcontrolPointsPosition());
                return strvalues;
            }
            else return "";
        }


		
		void BodySectionPersonalizing::setOptionAngularPosition(const QString &value) {
			if (value == optionAngularPosition())
				return;
			if (m_currentBodysection.size() > 0) {
                std::vector<double> newpos = angularPositiontoQstring(value);
                m_anthropoModel.getAnthropoBodySection(m_currentBodysection).setcontrolPointsPosition(newpos);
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
            m_anthropoModel.computeTargetsComponent();
            // option can not be set to true because of missing metdata, msg to the log
            if (value.toBool() && (m_anthropoModel.getOptionScaleSkeleton() == OptionScaleSkeleton::NONE)) {
                pCritical() << "Can not scale the skeleton because anthropometry metadata height is not defined in the model";
            }
            emit this->optionScaleSkeletonChanged();
            emit this->anthropoModelChanged();
        }

		double BodySectionPersonalizing::position() const  {
            if (m_currentBodysection.size() > 0) {
				return m_anthropoModel.getAnthropoBodySection(m_currentBodysection).getPosition();
			}
			else return 0;
		}
		
		void BodySectionPersonalizing::setPosition(const double &value) {
			if (value == position())
				return;
			if (m_currentBodysection.size() > 0) {
                m_anthropoModel.getAnthropoBodySection(m_currentBodysection).setPosition(value);
                emit this->anthropoModelChanged();
            }
		}

		QString BodySectionPersonalizing::bodySegment() const  {
            if (m_currentBodysection.size() > 0) {
                return QString::fromStdString(m_anthropoModel.getAnthropoBodySection(m_currentBodysection).bodySegment());
			}
            else return "";
		}

        void BodySectionPersonalizing::setBodySegment(const QString &segmentname) {
            if (segmentname == bodySegment())
				return;
            if (m_currentBodysection.size() > 0) {
                m_anthropoModel.getAnthropoBodySection(m_currentBodysection).setBodySegment(segmentname.toStdString());
                emit this->anthropoModelChanged();
            }
		}
		
		double BodySectionPersonalizing::anglerotationaxe() const  {
            if (m_currentBodysection.size() > 0) {
				return m_anthropoModel.getAnthropoBodySection(m_currentBodysection).getRotationAngleAxial();
            }
            else return 0.0;
        }

        void BodySectionPersonalizing::setAnglerotationaxe(const double &value) {
			if (value == anglerotationaxe())
				return;
			if (m_currentBodysection.size() > 0) {
                m_anthropoModel.getAnthropoBodySection(m_currentBodysection).setRotationAngleAxial(value);
                emit this->anthropoModelChanged();
            }
        }

        double BodySectionPersonalizing::angletilt() const  {
            if (m_currentBodysection.size() > 0) {
				return m_anthropoModel.getAnthropoBodySection(m_currentBodysection).getTiltangle();
            }
            else return 0.0;
        }

        void BodySectionPersonalizing::setAngletilt(const double &value) {
			if (value == angletilt())
				return;    
			if (m_currentBodysection.size() > 0) {
                m_anthropoModel.getAnthropoBodySection(m_currentBodysection).setTiltangle(value);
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

        void BodySectionPersonalizing::addAnthropoComp(QString const& nameBodydim, QString const& compname, const QVariant &weight) {
            m_anthropoModel.getAnthropoBodyDimension(nameBodydim.toStdString()).setAnthropoComponent(compname.toStdString(), weight.toDouble());
            m_anthropoModel.computeTargetsComponent();
            emit modelAnthropoCompChanged();
        }

        void BodySectionPersonalizing::removeAnthropoComp(QString const& nameBodydim, QString const& compname) {
            m_anthropoModel.getAnthropoBodyDimension(nameBodydim.toStdString()).removeAnthropoComponent(compname.toStdString());
            m_anthropoModel.computeTargetsComponent();
            setCurrentAnthropoComp("");
            emit modelAnthropoCompChanged();
		}

		void BodySectionPersonalizing::setProxLandmark(QString const& nameBodysegment, QString const& nameLand) {
            m_anthropoModel.getAnthropoBodySegment(nameBodysegment.toStdString()).addProxLandmarks(nameLand.toStdString());
            std::vector<std::string> const& sections = m_anthropoModel.listAnthropoBodySection();
            for (auto const& cur : sections) {
                if (m_anthropoModel.getAnthropoBodySection(cur).bodySegment() == nameBodysegment.toStdString())
                    m_anthropoModel.getAnthropoBodySection(cur).resetContour();
            }
            emit this->anthropoModelChanged();
            emit this->lislandmarkproxChanged();
        }

        void BodySectionPersonalizing::removeProxLandBodySegment(QString const& nameBodysegment, QString const& nameLand) {
            m_anthropoModel.getAnthropoBodySegment(nameBodysegment.toStdString()).removeProxLandmarks( nameLand.toStdString());
            std::vector<std::string> const& sections = m_anthropoModel.listAnthropoBodySection();
            for (auto const& cur : sections) {
                if (m_anthropoModel.getAnthropoBodySection(cur).bodySegment() == nameBodysegment.toStdString())
                    m_anthropoModel.getAnthropoBodySection(cur).resetContour();
            }            emit this->anthropoModelChanged();
            emit this->lislandmarkproxChanged();
        }

        void BodySectionPersonalizing::setDistLandmark(QString const& nameBodysegment, QString const& nameLand) {
            m_anthropoModel.getAnthropoBodySegment(nameBodysegment.toStdString()).addDistLandmarks( nameLand.toStdString());
            std::vector<std::string> const& sections = m_anthropoModel.listAnthropoBodySection();
            for (auto const& cur : sections) {
                if (m_anthropoModel.getAnthropoBodySection(cur).bodySegment() == nameBodysegment.toStdString())
                    m_anthropoModel.getAnthropoBodySection(cur).resetContour();
            }            emit this->anthropoModelChanged();
            emit this->lislandmarkdistChanged();
        }

        void BodySectionPersonalizing::removeDistLandBodySegment(QString const& nameBodysegment, QString const& nameLand) {
            m_anthropoModel.getAnthropoBodySegment(nameBodysegment.toStdString()).removeDistLandmarks( nameLand.toStdString());
            std::vector<std::string> const& sections = m_anthropoModel.listAnthropoBodySection();
            for (auto const& cur : sections) {
                if (m_anthropoModel.getAnthropoBodySection(cur).bodySegment() == nameBodysegment.toStdString())
                    m_anthropoModel.getAnthropoBodySection(cur).resetContour();
            }            emit this->anthropoModelChanged();
            emit this->lislandmarkdistChanged();
        }


        void BodySectionPersonalizing::setSkinRegion(QString const& nameBodysection, QString const& nameskinregion) {
            m_anthropoModel.getAnthropoBodySection(nameBodysection.toStdString()).setSkinEntity( nameskinregion.toStdString());
            emit this->skinRegionChanged();
            emit this->anthropoModelChanged();
        }

        void BodySectionPersonalizing::removeskinregion(QString const& nameBodysection, QString const& nameskinregion) {
            m_anthropoModel.getAnthropoBodySection(nameBodysection.toStdString()).removeSkinEntity( nameskinregion.toStdString());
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
            m_BodySectionSourceTarget->construct(m_anthropoModel);
            emit this->bodySectionSourceTargetChanged();
            emit this->anthropoModelChanged();
		}

        void BodySectionPersonalizing::initBodyLengthSourceTarget() {
            m_BodyLengthSourceTarget->clear();
            m_BodyLengthSourceTarget->construct(m_anthropoModel);
            emit this->bodyLengthSourceTargetChanged();
            emit this->anthropoModelChanged();
        }
		
        void BodySectionPersonalizing::loadTargets() {
            pInfo() << START << "Load anthropometricBodySection targets";
			std::vector<std::string> const listdim = m_anthropoModel.listAnthropoBodyDimension();
			std::set<std::string> listbodydim, listtarget;
            for (auto const& cur : listdim)
            {
                listbodydim.insert(cur);
                m_anthropoModel.addTarget(cur, -1); // reset the loaded targets
            }
            for (hbm::AnthropometricBodySectiontarget const& bodysectiondimtarget : Context::instance().project().target().anthropometricBodySection) {
                if (listbodydim.find(bodysectiondimtarget.name()) == listbodydim.end())
					pInfo() << WARNING << "No body dimension defined on HBM for the target " << bodysectiondimtarget.name();
				else
                    m_anthropoModel.getAnthropoBodyDimension(bodysectiondimtarget.name()).setTargetValue( bodysectiondimtarget.value());
			}
            m_anthropoModel.computeTargetsComponent();
            // load target height
            if (Context::instance().project().target().height.size() != 0) {
                m_anthropoModel.setTargetHeight(Context::instance().project().target().height.begin()->value());
                emit this->targetHeightChanged();
            }
            pInfo() << DONE;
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
            pInfo() << START << "Save anthropometricBodySection targets";
            hbm::TargetList& target = Context::instance().project().target();
            std::vector<std::string> const listdim = m_anthropoModel.listAnthropoBodyDimension();
            target.anthropometricBodySection.clear(); //workaround until we can manage several targetlists
            int count = 0;
            for (auto const& cur : listdim) {
                if (m_anthropoModel.getAnthropoBodyDimension(cur).isTargetValueDefined()) {
                    if (m_anthropoModel.getAnthropoBodyDimension(cur).getType() == AnthropoDimensionType::SEGMENT_LENGTH) {
                        hbm::AnthropometricLengthTarget newtarget = hbm::AnthropometricLengthTarget();
                        newtarget.setUnit(Context::instance().project().model().metadata().lengthUnit());
                        newtarget.setName(cur);
                        newtarget.setValue(m_anthropoModel.getDimensionValue(cur));
                        target.add(newtarget);
                        count++;
                    }
                    else {
                        hbm::AnthropometricBodySectiontarget newtarget = hbm::AnthropometricBodySectiontarget();
                        newtarget.setUnit(Context::instance().project().model().metadata().lengthUnit());
                        newtarget.setName(cur);
                        newtarget.setValue(m_anthropoModel.getDimensionValue(cur));
                        target.add(newtarget);
                        count++;
                    }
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
            m_anthropoModel.getAnthropoBodyDimension(nameBodydim.toStdString()).setTargetValue( value.toDouble());
            emit this->bodySectionSourceTargetChanged();
            emit this->anthropoModelChanged();
        }


        void BodySectionPersonalizing::setHeightcontrolPoints(const QString &value) {
            if (value.toStdString() == m_anthropoModel.getHeightcontrolPointSet())
                return;
            m_anthropoModel.setHeightcontrolPoints(value.toStdString());
            updateBodysectionDisplay();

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
            setOperationSignals(true,false);
            void(*saveKrigingControlPointsWrapper)(piper::anthropoPersonalizing::BodySectionPersonalizing*, void (BodySectionPersonalizing::*)(std::string const&), std::string const&)
                = &piper::wrapClassMethodCall<BodySectionPersonalizing, void (BodySectionPersonalizing::*)(std::string const&), std::string const&>;
            Context::instance().performAsynchronousOperation(std::bind(saveKrigingControlPointsWrapper, this,
                &BodySectionPersonalizing::doSaveKrigingControlPoints, name.toStdString()),
                false, false, false, false, false);
        }

        void BodySectionPersonalizing::doSaveKrigingControlPoints(std::string const &name) {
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

        void BodySectionPersonalizing::setOperationSignals( bool moduleData, bool anthropomodel) {
            disconnect(&Context::instance(), &Context::operationFinished, this, &BodySectionPersonalizing::updateModuleGUI);
            disconnect(&Context::instance(), &Context::operationFinished, this, &BodySectionPersonalizing::anthropoModelChanged);
            if (moduleData)
                connect(&Context::instance(), &Context::operationFinished, this, &BodySectionPersonalizing::updateModuleGUI);
            if (anthropomodel)
                connect(&Context::instance(), &Context::operationFinished, this, &BodySectionPersonalizing::anthropoModelChanged);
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
            emit this->currentBodySectionChanged();
            emit this->heightcontrolPointsChanged();

            emit m_hbmcontrolpoints->dataChanged();
            emit this->optionScaleSkeletonChanged();
            emit this->targetHeightChanged();

            emit this->listBodySegmentChanged();
            emit this->listBodysectionChanged();
        }

        QString BodySectionPersonalizing::getCurrentAnthropoComp() const {
            return QString::fromStdString(m_currentAnthropoComp);
        }

        QString BodySectionPersonalizing::currentBodyDim() const {
            return QString::fromStdString(m_currentBodydim);
        }

        void BodySectionPersonalizing::generatePreview() {
            setOperationSignals(false,false);
            void(*generatePreviewWrapper)(piper::anthropoPersonalizing::BodySectionPersonalizing*, void (piper::anthropoPersonalizing::BodySectionPersonalizing::*)())
                = &piper::wrapClassMethodCall < piper::anthropoPersonalizing::BodySectionPersonalizing, void (piper::anthropoPersonalizing::BodySectionPersonalizing::*)() >;
            Context::instance().performAsynchronousOperation(std::bind(generatePreviewWrapper, this, &piper::anthropoPersonalizing::BodySectionPersonalizing::doGeneratePreview),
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
                nodes_before.setEntity(std::make_shared<Node>((*femodel.get<Node>(cur))));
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
            m_anthropoModel.getControlPoints(coord_source, coord_target);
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
            setOperationSignals(true,true);
            void(*krigeWrapper)(piper::anthropoPersonalizing::BodySectionPersonalizing*, void (piper::anthropoPersonalizing::BodySectionPersonalizing::*)())
                = &piper::wrapClassMethodCall < piper::anthropoPersonalizing::BodySectionPersonalizing, void (piper::anthropoPersonalizing::BodySectionPersonalizing::*)() >;
            Context::instance().performAsynchronousOperation(std::bind(krigeWrapper, this, &piper::anthropoPersonalizing::BodySectionPersonalizing::doKrige),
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
            m_anthropoModel.getControlPoints(coord_source, coord_target);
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
            if (m_anthropoModel.getOptionScaleSkeleton() != OptionScaleSkeleton::NONE)
                Context::instance().project().model().metadata().anthropometry().height.setValue(m_anthropoModel.getTargetHeight());
            std::string curmodel = Context::instance().currentModel().toStdString();
            pInfo() << DONE << "Model after Kriging deformation is saved in history as " << curmodel;
            emit Context::instance().modelUpdated();
        }

        void BodySectionPersonalizing::setResultinHistory(QString const& historyName) {
            setOperationSignals(true,false);
            void(*setResultinHistoryWrapper)(piper::anthropoPersonalizing::BodySectionPersonalizing*, void (piper::anthropoPersonalizing::BodySectionPersonalizing::*)(std::string const&), std::string const&)
                = &piper::wrapClassMethodCall < piper::anthropoPersonalizing::BodySectionPersonalizing, void(piper::anthropoPersonalizing::BodySectionPersonalizing::*)(std::string const&), std::string const& >;

            Context::instance().performAsynchronousOperation(std::bind(setResultinHistoryWrapper,
                this, &piper::anthropoPersonalizing::BodySectionPersonalizing::doSetResultinHistory, historyName.toStdString()),
                false, false, false, false, false);
        }

        void BodySectionPersonalizing::hightlight_bodysection(std::string const& sectionname, bool truefalse) {
            if (visualizationOn && m_anthropoModel.hasAnthropoBodySection(sectionname)) {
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
                    std::string segname = m_anthropoModel.getAnthropoBodySection(m_currentBodysection).bodySegment();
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
                        AnthropoBodySection& current = m_anthropoModel.getAnthropoBodySection(m_currentBodysection);
                        // set red the body segment that support the body section
                        std::string segname = current.bodySegment();
                        if (segname.size() > 0)
                            Context::instance().display().SetObjectColor("segment" + segname, 1, 0, 0);
                        // display section frame
                        double const* tmp = current.getLocalFrameMatrix();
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
            if (visualizationOn && m_anthropoModel.hasAnthropoBodyDimension(dimname)) {
                if (!truefalse) {
                    // get list of associated bodysections
                    std::map<std::string, double> const listbodysections = m_anthropoModel.getAnthropoBodyDimension(m_currentBodydim).getAnthropoComponent();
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
                    std::map<std::string, double> const listbodysections = m_anthropoModel.getAnthropoBodyDimension(m_currentBodydim).getAnthropoComponent();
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

        void BodySectionPersonalizing::hightlight_anthropoComp(std::string const& compname, bool truefalse) {
            if (visualizationOn && m_anthropoModel.hasAnthropoBodySection(compname)) {
                if (!truefalse) {
                    // set non active color for contour
                    if (std::find(drawnContour.begin(), drawnContour.end(), "contour" + compname) != drawnContour.end())
                        Context::instance().display().SetObjectColor("contour" + compname, 1, 1, 1);
                    //same for target contour
                    if (drawnContourTarget.find(compname) != drawnContourTarget.end())
                        drawnContourTarget[compname]->GetProperty()->SetDiffuseColor(1, 0, 0);
                }
                else {
                    // set active color for contour
                    if (std::find(drawnContour.begin(), drawnContour.end(), "contour" + compname) != drawnContour.end())
                        Context::instance().display().SetObjectColor("contour" + compname, 0, 1, 0);
                    //same for target contour
                    if (drawnContourTarget.find(compname) != drawnContourTarget.end())
                        drawnContourTarget[compname]->GetProperty()->SetDiffuseColor(0, 1, 0);

                }
                Context::instance().display().Refresh();
            }
            if (visualizationOn && m_anthropoModel.hasAnthropoBodySection(compname)) {
                if (!truefalse) {
                    // set non active color for contour
                    if (std::find(m_drawnSegment.begin(), m_drawnSegment.end(), "segment" + compname) != m_drawnSegment.end())
                        Context::instance().display().SetObjectColor("segment" + compname, 1, 1, 1);
                }
                else {
                    // set non active color for contour
                    if (std::find(m_drawnSegment.begin(), m_drawnSegment.end(), "segment" + compname) != m_drawnSegment.end())
                        Context::instance().display().SetObjectColor("segment" + compname, 0, 1, 0);
                }
                Context::instance().display().Refresh();

            }
        }

        //QStringList BodySectionPersonalizing::listAnthropoSection() {
        //    m_listAnthropoSection->clear();
        //    std::vector<std::string> vlist;
        //    vlist.push_back("Select");
        //    std::vector<std::string> vbodysection = m_anthropoModel.listAnthropoBodySection();
        //    vlist.insert(vlist.end(), vbodysection.begin(), vbodysection.end());
        //    m_listAnthropoSection->init(vlist);
        //    return m_listAnthropoSection->data();
        //}

        //QStringList BodySectionPersonalizing::listAnthropoSegment() {
        //    std::cout << "listAnthropoSegment" << std::endl;
        //    m_listAnthropoSegment->clear();
        //    std::vector<std::string> vlist;
        //    vlist.push_back("Select");
        //    std::vector<std::string> vbodysegment = m_anthropoModel.listAnthropoBodySegment();
        //    vlist.insert(vlist.end(), vbodysegment.begin(), vbodysegment.end());
        //    m_listAnthropoSegment->init(vlist);
        //    return m_listAnthropoSegment->data();
        //}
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

    }
}


 
