#include "hbm/HumanBodyModel.h"
#include "BodySectionPersonalizer/AnthropoModel.h"
#include "common/VtkDisplay.h"

#include <vtkAxesActor.h>

#include <QObject>
#include <QString>
#include <QUrl>
#include <QtCore>

#define SPHERE_SIZE 4

namespace piper {

    namespace anthropoPersonalizing {


       
		struct ModeItem {
			ModeItem(QString name) : m_name(name) {}
			QString m_name;
		};

		class ModelTable : public QAbstractListModel
		{
			Q_OBJECT
		public:
			ModelTable(QObject *parent = 0) : QAbstractListModel(parent) {}
			ModelTable(std::vector<std::string>& listnames, QObject *parent = 0);
			//implement abstract method of QAbstractTableModel
			QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;
            Q_INVOKABLE QString const get(int index) const { return items.at(index)->m_name; }
            Q_INVOKABLE QVariant const get(QString const& value) const;
			int rowCount(const QModelIndex &parent) const;
			int columnCount(const QModelIndex &parent) const;
			QHash<int, QByteArray> roleNames() const;
			enum Roles {
				NameRole = Qt::UserRole + 1,
			};
			bool setData(const QModelIndex &index, const QVariant &value, int role);
			Q_INVOKABLE bool setData(int row, int column, const QVariant value)
			{
				int role = Qt::UserRole + 1 + column;
				return setData(index(row, 0), value, role);
			}
			Qt::ItemFlags flags(const QModelIndex &index) const;


			void construct(const std::vector<std::string>& listnames);
			void clear();
			//private:
			QList<ModeItem*> items;
		};

        struct ModelcomboItem {
            ModelcomboItem(QString const& name, anthropometricmodel::AnthropoDimensionType const& type, QString const& ref);
            ModelcomboItem(QString const& name, anthropometricmodel::AnthropoDimensionType const& type);
            QString m_name;
            QString m_type;
            QString m_ref;
        };


        class ModelTableCombo : public QAbstractListModel
        {
            Q_OBJECT
        public:
            ModelTableCombo(QObject *parent = 0) : QAbstractListModel(parent), noOfColumns(2){}
            //ModelTableCombo(std::vector<std::string>& listnames, QObject *parent = 0);
            //implement abstract method of QAbstractTableModel
            QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;
            Q_INVOKABLE QString const getName(int index) const { return items.at(index)->m_name; }
            Q_INVOKABLE QString const getType(int index) const { return items.at(index)->m_type; }
            Q_INVOKABLE QString const getRef(int index) const { return items.at(index)->m_ref; }
            Q_INVOKABLE QVariant const get(QString const& value) const;
            Q_INVOKABLE int rowCount(const QModelIndex &parent) const;
            int columnCount(const QModelIndex &parent) const;
            QHash<int, QByteArray> roleNames() const;
            enum Roles {
                NameRole = Qt::UserRole + 1,
                TypeRole,
                RefRole,
            };
            bool setData(const QModelIndex &index, const QVariant &value, int role);
            Q_INVOKABLE bool setData(int row, int column, const QVariant value)
            {
                int role = Qt::UserRole + 1 + column;
                return setData(index(row, 0), value, role);
            }
            Qt::ItemFlags flags(const QModelIndex &index) const;


            void construct(const std::vector<std::string>& bodydimname, const std::vector<anthropometricmodel::AnthropoDimensionType>& bodydimtype,
                const std::vector<std::string>& bodydimref);
            void clear();
            //private:
            QList<ModelcomboItem*> items;
        protected:
            int noOfColumns; // the number of columns in the table
        };

        struct ModelAssBodySectionItem {
            ModelAssBodySectionItem(QString const& name, QVariant const& weight);
            QString m_name;
            double m_weight;
        };

        class ModelAssBodySection : public QAbstractListModel
        {
            Q_OBJECT
        public:
            ModelAssBodySection(QObject *parent = 0) : QAbstractListModel(parent), noOfColumns(2){}
            //ModelTableCombo(std::vector<std::string>& listnames, QObject *parent = 0);
            //implement abstract method of QAbstractTableModel
            QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;
            Q_INVOKABLE QString const getName(int index) const { return items.at(index)->m_name; }
            Q_INVOKABLE QVariant const getWeight(int index) const { return items.at(index)->m_weight; }
            Q_INVOKABLE QVariant const get(QString const& value) const;
            Q_INVOKABLE int rowCount(const QModelIndex &parent) const;
            int columnCount(const QModelIndex &parent) const;
            QHash<int, QByteArray> roleNames() const;
            enum Roles {
                NameRole = Qt::UserRole + 1,
                WeightRole,
            };
            bool setData(const QModelIndex &index, const QVariant &value, int role);
            Q_INVOKABLE bool setData(int row, int column, const QVariant value)
            {
                int role = Qt::UserRole + 1 + column;
                return setData(index(row, 0), value, role);
            }
            Qt::ItemFlags flags(const QModelIndex &index) const;


            void construct(const std::map<std::string, double>& assbodysection);
            void clear();
            //private:
            QList<ModelAssBodySectionItem*> items;
        protected:
            int noOfColumns; // the number of columns in the table
        };


		struct ModelBodySectionSourceTargetItem {
            ModelBodySectionSourceTargetItem(std::string const& dimName, anthropometricmodel::AnthropoDimensionType const& dimType, std::string const& compName, double value);
            ModelBodySectionSourceTargetItem(std::string const& dimName, anthropometricmodel::AnthropoDimensionType const& dimType, std::string const& compName, double value, double valuetarget);
			QString m_nameDimension;
			QString m_typeDimension;
			QString m_nameComp;
			double m_valueSource;
            double m_valueTarget;
		};

        class BodySectionSourceTargetTable : public QAbstractListModel
		{
			Q_OBJECT
		public:
			BodySectionSourceTargetTable(QObject *parent = 0) : QAbstractListModel(parent), noOfColumns(5){}
			//implement abstract method of QAbstractTableModel
			QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;
            Q_INVOKABLE QString getSectionName(const int &index) const { return items[index]->m_nameComp; }
            Q_INVOKABLE QString getDimName(const int &index) const { return items[index]->m_nameDimension; }
			int rowCount(const QModelIndex &parent) const;
			int columnCount(const QModelIndex &parent) const;
			QHash<int, QByteArray> roleNames() const;
			enum Roles {
				NameDimRole = Qt::UserRole + 1,
				TypeDimRole,
				NameSectionRole,
				ValueSourceRole,
                ValueTargetRole,

			};
			bool setData(const QModelIndex &index, const QVariant &value, int role);
            Q_INVOKABLE bool setData(int row, int column, const QVariant value);
			Qt::ItemFlags flags(const QModelIndex &index) const;


            void construct(anthropometricmodel::AnthropoModel& personalizer);
			void clear();
			//private:
			QList<ModelBodySectionSourceTargetItem*> items;
		protected:
			int noOfColumns; // the number of columns in the table
		};

        struct ModelBodyLengthSourceTargetItem {
            ModelBodyLengthSourceTargetItem(std::string const& dimName, std::string const& compName, double value);
            ModelBodyLengthSourceTargetItem(std::string const& dimName, std::string const& compName, double value, double valuetarget);
            QString m_nameDimension;
            QString m_nameComp;
            double m_valueSource;
            double m_valueTarget;
        };

        class BodyLengthSourceTargetTable : public QAbstractListModel
        {
            Q_OBJECT
        public:
            BodyLengthSourceTargetTable(QObject *parent = 0) : QAbstractListModel(parent), noOfColumns(4){}
            //implement abstract method of QAbstractTableModel
            QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;
            Q_INVOKABLE QString getSectionName(const int &index) const { return items[index]->m_nameComp; }
            Q_INVOKABLE QString getDimName(const int &index) const { return items[index]->m_nameDimension; }
            int rowCount(const QModelIndex &parent) const;
            int columnCount(const QModelIndex &parent) const;
            QHash<int, QByteArray> roleNames() const;
            enum Roles {
                NameDimRole = Qt::UserRole + 1,
                NameSectionRole,
                ValueSourceLengthRole,
                ValueTargetLengthRole,

            };
            bool setData(const QModelIndex &index, const QVariant &value, int role);
            Q_INVOKABLE bool setData(int row, int column, const QVariant value);
            Qt::ItemFlags flags(const QModelIndex &index) const;


            void construct(anthropometricmodel::AnthropoModel & personalizer);
            void clear();
            //private:
            QList<ModelBodyLengthSourceTargetItem*> items;
        protected:
            int noOfColumns; // the number of columns in the table
        };


        class ListModel : public QObject {
			Q_OBJECT
				Q_PROPERTY(QStringList data  READ data NOTIFY dataChanged)
		public:
			//ListModel();
			Q_INVOKABLE void init(const std::vector<std::string>& values);
			Q_INVOKABLE int getindex(QString const& value);
			QStringList data() const { return m_data; }
            void append(QString const& value) { m_data.append(value); }
            void remove(QString const& value) { m_data.removeAll(value); }
			void clear() { m_data.clear(); }
		signals:
			void dataChanged();
		private:
			QStringList m_data;
		};
        
        /** @brief BodySectionPersonalizing module.
		 *
		 * @author Erwan Jolivet @date 2016
         */
        class BodySectionPersonalizing : public QObject
        {
            Q_OBJECT
				//PROPERTY RELATED TO HBM in CONTEXT
                // list of landmarks defined on hbm
				Q_PROPERTY(QStringList hbmlandmarks READ hbmlandmarks NOTIFY hbmlandmarksChanged)
                // list of skin entities defined on hbm
				Q_PROPERTY(QStringList hbmskinentities READ hbmskinentities NOTIFY hbmskinentitiesChanged)
                // list of set of control points defined on hbm
                Q_PROPERTY(QStringList hbmcontrolpoints READ hbmcontrolpoints NOTIFY hbmcontrolpointsChanged)

                // BODY SEGMENT
                Q_PROPERTY(ModelTable* modelBodySegment READ modelBodySegment NOTIFY modelBodySegmentChanged)
                Q_PROPERTY(QStringList listBodySegment READ listBodySegment NOTIFY listBodySegmentChanged)
                Q_PROPERTY(QString currentBodySegment READ currentBodySegment WRITE setCurrentBodySegment NOTIFY currentBodySegmentChanged)
                Q_PROPERTY(ModelTable* lislandmarkprox READ lislandmarkprox NOTIFY lislandmarkproxChanged)
                Q_PROPERTY(ModelTable* lislandmarkdist READ lislandmarkdist NOTIFY lislandmarkdistChanged)


                // BODY SECTION
				Q_PROPERTY(ModelTable* modelBodysection READ modelBodysection NOTIFY modelBodysectionChanged)
				Q_PROPERTY(QStringList listBodysection READ listBodysection NOTIFY listBodysectionChanged)				
                Q_PROPERTY(QString currentBodySection READ currentBodySection WRITE setCurrentBodySection NOTIFY currentBodySectionChanged)
                Q_PROPERTY(ModelTable* skinRegion READ skinRegion NOTIFY skinRegionChanged)
				//Q_PROPERTY(QString refFrame READ refFrame WRITE setRefFrame NOTIFY refFrameChanged)
                Q_PROPERTY(QString bodySegment READ bodySegment WRITE setBodySegment NOTIFY bodySegmentChanged)
                Q_PROPERTY(double anglerotationaxe READ anglerotationaxe WRITE setAnglerotationaxe NOTIFY anglerotationaxeChanged)
                Q_PROPERTY(double angletilt READ angletilt WRITE setAngletilt NOTIFY angletiltChanged)
				Q_PROPERTY(bool optionCenter READ optionCenter WRITE setOptionCenter NOTIFY optionCenterChanged)
                Q_PROPERTY(bool optionMinMaxWidth READ optionMinMaxWidth WRITE setOptionMinMaxWidth NOTIFY optionMinMaxWidthChanged)
                Q_PROPERTY(bool optionMinMaxDepth READ optionMinMaxDepth WRITE setOptionMinMaxDepth NOTIFY optionMinMaxDepthChanged)
				Q_PROPERTY(QString optionAngularPosition READ optionAngularPosition WRITE setOptionAngularPosition NOTIFY optionAngularPositionChanged)
				Q_PROPERTY(double position READ position WRITE setPosition NOTIFY positionChanged)

                // BODY DIMENSION
                Q_PROPERTY(ModelTableCombo* modelBodydim READ modelBodydim NOTIFY modelBodydimChanged)
                Q_PROPERTY(ModelTableCombo* modelDimensionSegment READ modelDimensionSegment NOTIFY modelDimensionSegmentChanged)
                Q_PROPERTY(ModelTableCombo* modelDimensionSection READ modelDimensionSection NOTIFY modelDimensionSectionChanged)
                Q_PROPERTY(QString currentBodyDim READ currentBodyDim WRITE setCurrentBodyDim NOTIFY currentBodyDimChanged)
                //Q_PROPERTY(QStringList listAnthropoSection READ listAnthropoSection NOTIFY listAnthropoSectionChanged)
                //Q_PROPERTY(QStringList listAnthropoSegment READ listAnthropoSegment NOTIFY listAnthropoSegmentChanged)
                Q_PROPERTY(ModelAssBodySection* modelAnthropoComp READ modelAnthropoComp NOTIFY modelAnthropoCompChanged)

				//source target
                Q_PROPERTY(BodySectionSourceTargetTable* bodySectionSourceTarget READ bodySectionSourceTarget NOTIFY bodySectionSourceTargetChanged)
                Q_PROPERTY(BodyLengthSourceTargetTable* bodyLengthSourceTarget READ bodyLengthSourceTarget NOTIFY bodyLengthSourceTargetChanged)
                Q_PROPERTY(bool optionShowTarget READ optionShowTarget WRITE setOptionShowTarget)
                Q_PROPERTY(bool optionShowTargetControlPoint READ optionShowTargetControlPoint WRITE setOptionShowTargetControlPoint)
                
                /*!
                *  \brief boolean to indicate if a global scaling of the skeleton is required to reach the target height
                *
                */
                Q_PROPERTY(bool optionScaleSkeleton READ optionScaleSkeleton WRITE setOptionScaleSkeleton NOTIFY optionScaleSkeletonChanged)
                /*!
                *  \brief string to identify the set of control points to drive the skeleton height
                *
                */
                Q_PROPERTY(QString heightcontrolPoints READ heightcontrolPoints WRITE setHeightcontrolPoints NOTIFY heightcontrolPointsChanged)
                /*!
                *  \brief double property for target height
                *
                */
                Q_PROPERTY(QString targetHeight READ targetHeight WRITE setTargetHeight NOTIFY targetHeightChanged)

        public:
            BodySectionPersonalizing();
            ~BodySectionPersonalizing();

            Q_INVOKABLE void InitModuleData();
            Q_INVOKABLE void importAnthropoModel(QUrl filename);
            Q_INVOKABLE void exportAnthropoModel(QUrl filename);
            Q_INVOKABLE void setResultinHistory(QString const& historyName);


			// get PROPERTY RELATED TO HBM in CONTEXT
			Q_INVOKABLE QStringList hbmlandmarks() const;
			Q_INVOKABLE QStringList hbmskinentities() const;
            Q_INVOKABLE QStringList hbmcontrolpoints() const;

            //BODY SEGMENT
            Q_INVOKABLE ModelTable* modelBodySegment() const;
            Q_INVOKABLE QStringList listBodySegment();
            Q_INVOKABLE QString currentBodySegment() const;
            Q_INVOKABLE ModelTable* lislandmarkprox() const;
            Q_INVOKABLE ModelTable* lislandmarkdist() const;
            Q_INVOKABLE void setCurrentBodySegment(QString const& segmentname);
            Q_INVOKABLE bool renameBodySegment(QString const& oldname, QString const& newname);
            Q_INVOKABLE void deleteBodySegment(QString const& segmentname);
            Q_INVOKABLE bool newBodySegment(QString const& segmentname);
            Q_INVOKABLE void setProxLandmark(QString const& nameBodysegment, QString const& nameLand);
            Q_INVOKABLE void removeProxLandBodySegment(QString const& nameBodysegment, QString const& nameLand);
            Q_INVOKABLE void setDistLandmark(QString const& nameBodysegment, QString const& nameLand);
            Q_INVOKABLE void removeDistLandBodySegment(QString const& nameBodysegment, QString const& nameLand);

            //BODY SECTION
            Q_INVOKABLE ModelTable* modelBodysection() const;
			Q_INVOKABLE QStringList listBodysection();
			Q_INVOKABLE void setCurrentBodySection(QString const& sectionname);
            Q_INVOKABLE QString currentBodySection() const;
            Q_INVOKABLE bool renameBodysection(QString const& oldname, QString const& newname);
			Q_INVOKABLE void deleteBodysection(QString const& sectionname);
			Q_INVOKABLE bool newBodysection(QString const& sectionname);
            Q_INVOKABLE void setBodySegment(QString const& segmentname);
            Q_INVOKABLE void setOptionCenter(const QVariant &value);
            Q_INVOKABLE void setOptionMinMaxWidth(const QVariant &value);
			Q_INVOKABLE void setOptionMinMaxDepth(const QVariant &value);
			Q_INVOKABLE void setAnglerotationaxe(const double &value);
			Q_INVOKABLE void setAngletilt(const double &value);
			Q_INVOKABLE void setPosition(const double &value);
			Q_INVOKABLE void setOptionAngularPosition(const QString &value);
            Q_INVOKABLE ModelTable* skinRegion() const;
            Q_INVOKABLE void setSkinRegion(QString const& nameBodysection, QString const& nameLand);
            Q_INVOKABLE void removeskinregion(QString const& nameBodysection, QString const& nameLand);


            Q_INVOKABLE ModelTableCombo* modelBodydim();
            Q_INVOKABLE ModelTableCombo* modelDimensionSegment();
            Q_INVOKABLE ModelTableCombo* modelDimensionSection();
            Q_INVOKABLE ModelAssBodySection* modelAnthropoComp() const;
            //Q_INVOKABLE QStringList listAnthropoSection();
            //Q_INVOKABLE QStringList listAnthropoSegment();
			Q_INVOKABLE void setCurrentBodyDim(QString const& dimname);
            Q_INVOKABLE void setBodydimType(QString const& dimname, QString const& dimtype);
            Q_INVOKABLE bool setBodydimRef(QString const& dimname, QString const& dimref);
            Q_INVOKABLE void removeBodydimRef(QString const& dimname);
            Q_INVOKABLE bool renameBodydim(QString const& oldname, QString const& newname);
            Q_INVOKABLE void deleteBodydim(QString const& sectionname);
            Q_INVOKABLE bool newBodydim(QString const& sectionname, QString const& type);
            

            Q_INVOKABLE void setCurrentAnthropoComp(QString const& compname);
            Q_INVOKABLE void setAnthropoCompWeight(QString const& dimname, QString const& compname, const QVariant &weight = 1.0);
            Q_INVOKABLE void addAnthropoComp(QString const& nameBodydim, QString const& compname, const QVariant &weight = 1.0);
            Q_INVOKABLE void removeAnthropoComp(QString const& nameBodydim, QString const& compname);
            Q_INVOKABLE QString getCurrentAnthropoComp() const;
            Q_INVOKABLE QString currentBodyDim() const;
            

            Q_INVOKABLE void initBodySectionSourceTarget();
            Q_INVOKABLE void initBodyLengthSourceTarget();
            Q_INVOKABLE BodySectionSourceTargetTable* bodySectionSourceTarget();
            Q_INVOKABLE BodyLengthSourceTargetTable* bodyLengthSourceTarget();
            Q_INVOKABLE void setOptionShowTarget(const QVariant &value);
            Q_INVOKABLE void setOptionShowTargetControlPoint(const QVariant &value);
            Q_INVOKABLE void setOptionScaleSkeleton(const QVariant &value);
            Q_INVOKABLE static bool isSegmentDimensionType(QString const& type);


            // TARGETS
			Q_INVOKABLE void loadTargets();
            /// import a target from file, stores it in project's target list and loads it into the bodysection's target list
            Q_INVOKABLE void loadTargetsFromFile(const QUrl& targetFile);
            Q_INVOKABLE void saveTargets() const;
            Q_INVOKABLE void setNewTargetValue(QString const& nameBodysection, const QVariant &value);
            Q_INVOKABLE void setHeightcontrolPoints(const QString &value);
            Q_INVOKABLE void setTargetHeight(const QString &value);            
            Q_INVOKABLE QString getHbmHeight() const;
            Q_INVOKABLE QString getValidControlPointName() const;

            // KRIGING
            Q_INVOKABLE void generatePreview();
            Q_INVOKABLE void krige();
            Q_INVOKABLE void saveKrigingControlPoints(const QString &name);


            void InitModuleDisplay();
            void setOperationSignals(bool moduleData, bool anthropomodel);


        public slots:        
            void updateBodysectionDisplay();
			//void updateBodysectioncontrolPoints();

            QString bodySegment() const;
            bool optionCenter() const;
            bool optionMinMaxWidth() const;
            bool optionMinMaxDepth() const;
            QString optionAngularPosition() const;
			double position() const;
            double anglerotationaxe() const;
            double angletilt() const;
            bool optionShowTargetControlPoint() const;
            bool optionShowTarget() const;
            bool optionScaleSkeleton() const;
            QString heightcontrolPoints() const;
            QString targetHeight() const;

        signals:
            void deformed();
            void anthropoModelChanged();

			// signal PROPERTY RELATED TO HBM in CONTEXT
			void hbmlandmarksChanged();
			void hbmskinentitiesChanged();
			void hbmframeentitiesChanged();
            void hbmcontrolpointsChanged();
            // BODY SEGMENT
            void modelBodySegmentChanged();
            void listBodySegmentChanged();
            void currentBodySegmentChanged();
            void lislandmarkproxChanged();
            void lislandmarkdistChanged();

			// BODY SECTION
			void listBodysectionChanged();
			void modelBodysectionChanged();
			void currentBodySectionChanged();
            void bodySegmentChanged();
            void optionCenterChanged();
            void optionMinMaxWidthChanged();
            void optionMinMaxDepthChanged();
            void positionChanged();
            void skinRegionChanged();
            void anglerotationaxeChanged();
            void angletiltChanged();
            void optionAngularPositionChanged();

            // BODY DIM
			void modelBodydimChanged();
            void modelDimensionSegmentChanged();
            void modelDimensionSectionChanged();
            void currentBodyDimChanged();
            void currentAnthropoCompChanged();
			void modelAnthropoCompChanged();
            //void listAnthropoSectionChanged();
            //void listAnthropoSegmentChanged();

            // TARGETS
            void bodySectionSourceTargetChanged();
            void bodyLengthSourceTargetChanged();
            void optionScaleSkeletonChanged();
            void heightcontrolPointsChanged();
            void targetHeightChanged() const;

private:
            bool visualizationOn;
            anthropometricmodel::AnthropoModel& m_anthropoModel;
            piper::hbm::Nodes m_nodes;

			//member model PROPERTY RELATED TO HBM in CONTEXT
			ListModel* m_hbmlandmarks;
			ListModel* m_hbmskinentities;
			ListModel* m_hbmframeentities;
            ListModel* m_hbmcontrolpoints;

            ModelTable* m_modelBodySegment;
            ListModel* m_listBodySegment;
            ModelTable* m_lislandmarkprox;
            ModelTable* m_lislandmarkdist;
            std::string m_currentBodySegment;

            ModelTable* m_modelBodysection;
			ListModel* m_listBodysection;			
            ModelTable* m_skinregion;
            // current body sections
			std::string m_currentBodysection;

            ModelTableCombo* m_modelBodydim;
            ModelTableCombo* m_modelDimensionSegment;
            ModelTableCombo* m_modelDimensionSection;
            ModelAssBodySection* m_modelAnthropoComp;
            //ListModel* m_listAnthropoSection;
            //ListModel* m_listAnthropoSegment;
            // current body dim
            std::string m_currentBodydim;
            std::string m_currentAnthropoComp;


            BodySectionSourceTargetTable* m_BodySectionSourceTarget;
            BodyLengthSourceTargetTable* m_BodyLengthSourceTarget;
            bool m_showtarget;
            bool m_showtargetcontrolpoint;



            piper::hbm::Nodes hbm_nodes;

            void doInitpersonalizer();
            void doInitModuleData();
            void updateModuleGUI();
            void doSaveKrigingControlPoints(std::string const &name);
            void doGeneratePreview();
            void doKrige();



            void doImportAnthropoModel(std::string const& filename);
            void doExportAnthropoModel(std::string const& filename) const;
            void validateXml(std::string const& file);
            void doSetResultinHistory(std::string const& historyName);
            void doLoadTargetsFromFile(std::string const& targetFile);

            static QString angularPositiontoQstring(std::vector<double> const& values);
            static std::vector<double> angularPositiontoQstring(QString const& valuestr);

			void deleteModuleActors();

            //display managment
            VtkDisplayHighlighters drawer;
            std::vector<std::string> drawnContour;
            boost::container::map<std::string, vtkSmartPointer<VtkDisplayActor>> drawnContourTarget;
            std::vector<std::string> drawnControlPoints;
            boost::container::map<std::string, std::vector<vtkSmartPointer<VtkDisplayActor>>> drawnControlPointsTarget;
            boost::container::map<std::string, vtkSmartPointer<VtkDisplayActor>> drawnControlPointsHeightSource;
            boost::container::map<std::string, vtkSmartPointer<VtkDisplayActor>> drawnControlPointsHeightTarget;
            boost::container::map<std::string, vtkSmartPointer<vtkPolyData>> m_previewmodels;

            std::vector<std::string> m_drawnLand, m_drawnSegment;

            void hightlight_bodysection(std::string const& sectionname, bool truefalse = true);
            void hightlight_bodydim(std::string const& dimname, bool truefalse = true);
            void hightlight_anthropoComp(std::string const& compname, bool truefalse = true);

            static bool isSegmentDimensionType(anthropometricmodel::AnthropoDimensionType const& type);
            static bool isSegmentDimensionType(std::string const& type);
        };



    }

} // namespace piper

Q_DECLARE_METATYPE(piper::anthropoPersonalizing::ModelTable*)
Q_DECLARE_METATYPE(piper::anthropoPersonalizing::ModelTableCombo*)
Q_DECLARE_METATYPE(piper::anthropoPersonalizing::BodySectionSourceTargetTable*)
Q_DECLARE_METATYPE(piper::anthropoPersonalizing::BodyLengthSourceTargetTable*)
Q_DECLARE_METATYPE(piper::anthropoPersonalizing::ModelAssBodySection*)
Q_DECLARE_METATYPE(piper::anthropoPersonalizing::ListModel*)
