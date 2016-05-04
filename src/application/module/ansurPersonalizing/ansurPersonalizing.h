#include <QObject>
#include <QString>
#include <QUrl>
#include <QtCore>

#include "hbm/HumanBodyModel.h"
#include "ANSURpersonalizer/ANSURpersonalizer.h"
#include "module/vtkDisplay/VtkDisplay.h"

#include <vtkAxesActor.h>

namespace piper {

    namespace AnsurPersonalizing {
        vtkSmartPointer<vtkActor> Draw_point(vtkSmartPointer<vtkRenderWindow> rw, double x, double y, double z, double radius, float r=1.0, float g=1.0, float b=1.0);


		class AnsurDisplay : public VtkDisplay {
			Q_OBJECT
			//Q_PROPERTY(QVTKFrameBufferObjectItem *frameBuffer READ getFrameBuffer WRITE setFrameBuffer NOTIFY onFrameBufferChanged)

		public:
			AnsurDisplay() : VtkDisplay() {}
			/// <summary>
			/// Initializes a new instance of the <see cref="VtkDisplay"/> class.
			/// Use this constructor if you are initializing the display from within c++ and your qml file does not have a VtkDisplay explicitly created in it -
			/// this display will be added as a context property to the root Qt context so that you can access it in your qml file using this name.
			/// </summary>
			/// <param name="displayNameInQML">The display name to be used in qml files.</param>
			AnsurDisplay(std::string displayNameInQML);
			~AnsurDisplay();


			void refresh() { VtkDisplay::Refresh(); }
			void AddVtkPointSet(vtkPointSet *model, std::string name, DISPLAY_MODE activeIn = DISPLAY_MODE::ALL) { VtkDisplay::AddVtkPointSet(model, name, activeIn); }
			void addActorToScene(vtkAxesActor *actor, std::string name);

			vtkSmartPointer<vtkAxesActor> sectionframe;
			vtkSmartPointer<vtkRenderWindow>& getRender() { return rw; };

			public slots:
			// loads data from the current context hbm and prepares them for rendering
			void loadContextData();
		protected:
			// converts the hbm in the context of the app into a set of envelop of entities, displays each in a different color
			void createActorsEnvEntitybasedContextHBM(); 

		};


		struct BodySectionItem {
			BodySectionItem(QString name) : m_name(name) {}
			QString m_name;
		};

		class ListBodySection : public QAbstractListModel
		{
			Q_OBJECT
		public:
			ListBodySection(QObject *parent = 0) : QAbstractListModel(parent) {}
			ListBodySection(std::vector<std::string>& listnames, QObject *parent = 0);
			//implement abstract method of QAbstractTableModel
			QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;
			Q_INVOKABLE QString const get(int index) const { return items.at(index)->m_name; }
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
			QList<BodySectionItem*> items;
		};

		class ListSkinRegion : public QObject {
			Q_OBJECT
				Q_PROPERTY(QStringList data  READ data NOTIFY dataChanged)
		public:
			ListSkinRegion();
			Q_INVOKABLE void init();
			Q_INVOKABLE int getindex(QString const& value);
			QStringList data() const { return m_data; }
		signals:
			void dataChanged();
		private:
			QStringList m_data;
		};

        class ListLandmarks : public QObject {
            Q_OBJECT
                Q_PROPERTY(QStringList data  READ data NOTIFY dataChanged)
        public:
            ListLandmarks();
            Q_INVOKABLE void init();
            Q_INVOKABLE int getindex(QString const& value);
            QStringList data() const { return m_data; }
        signals:
            void dataChanged();
        private:
            QStringList m_data;
        };
        
        /** @brief AnsurPersonalizing module.
		 *
		 * @author Erwan Jolivet @date 2016
         */
        class AnsurPersonalizing : public QObject
        {
            Q_OBJECT
                // BODY SECTION
				Q_PROPERTY(ListBodySection* m_listmodel READ getModel NOTIFY BodySectionChanged)
                Q_PROPERTY(ListBodySection* m_lislandmarkprox READ lislandmarkprox NOTIFY lislandmarkproxChanged)
                Q_PROPERTY(ListBodySection* m_lislandmarkdist READ lislandmarkdist NOTIFY lislandmarkdistChanged)
                //Q_PROPERTY(QStringList m_listSkinRegion READ getSkinRegion NOTIFY listSkinRegionChanged)

				Q_PROPERTY(QString skinRegion READ skinRegion WRITE setSkinRegion NOTIFY skinRegionChanged)
                Q_PROPERTY(double anglerotationaxe READ anglerotationaxe WRITE setAnglerotationaxe NOTIFY anglerotationaxeChanged)
                Q_PROPERTY(double angletilt READ angletilt WRITE setAngletilt NOTIFY angletiltChanged)

				Q_PROPERTY(bool optionCenter READ optionCenter WRITE setOptionCenter NOTIFY optionCenterChanged)
                Q_PROPERTY(bool optionMinMaxWidth READ optionMinMaxWidth WRITE setOptionMinMaxWidth NOTIFY optionMinMaxWidthChanged)
                Q_PROPERTY(bool optionMinMaxDepth READ optionMinMaxDepth WRITE setOptionMinMaxDepth NOTIFY optionMinMaxDepthChanged)
                Q_PROPERTY(QString optionPosition READ optionPosition WRITE setOptionPosition NOTIFY optionPositionChanged)

                // BODY DIMENSION
                Q_PROPERTY(ListBodySection* m_dimensions READ dimensions NOTIFY dimensionsChanged)

        public:
            AnsurPersonalizing();
            ~AnsurPersonalizing();

			Q_INVOKABLE ListBodySection* getModel();
            Q_INVOKABLE ListBodySection* lislandmarkprox();
            Q_INVOKABLE ListBodySection* lislandmarkdist();
            Q_INVOKABLE ListBodySection* dimensions();


            //Q_INVOKABLE QStringList getSkinRegion();

            Q_INVOKABLE void importAnsurSection(QUrl filename);
            Q_INVOKABLE void setCurrent(QString sectionname);
            Q_INVOKABLE void setCurrentDimension(QString dimname);
			Q_INVOKABLE void setOptionCenter(const QVariant &value);
            Q_INVOKABLE void setOptionMinMaxWidth(const QVariant &value);
            Q_INVOKABLE void setOptionMinMaxDepth(const QVariant &value);
            Q_INVOKABLE void setOptionPosition(const QString &value);
			Q_INVOKABLE void setSkinRegion(const QString &value);
            Q_INVOKABLE void setAnglerotationaxe(const double &value);
            Q_INVOKABLE void setAngletilt(const double &value);
            //Q_INVOKABLE void setLandmarkProx(const double &value) {};
            //Q_INVOKABLE void setLislandmarkdist(const double &value) {};

            Q_INVOKABLE void updateProxLandmarks(QString const& name);
            Q_INVOKABLE void updateDistLandmarks(QString const& name);


            void setOperationSignals(bool model, bool bodysection);


        public slots:
			Q_INVOKABLE void init();

			bool optionCenter() const;
            bool optionMinMaxWidth() const;
            bool optionMinMaxDepth() const;
            QString optionPosition() const;
			QString skinRegion() const;
            double anglerotationaxe() const;
            double angletilt() const;
            void updateBodySectioncontrolPoints();
			void updateDisplayCurrent();

        signals:
            void modelChanged();
			void BodySectionChanged();
			void optionCenterChanged();
            void optionMinMaxWidthChanged();
            void optionMinMaxDepthChanged();
            void optionPositionChanged();
            void skinRegionChanged();
            void anglerotationaxeChanged();
            void angletiltChanged();
            void lislandmarkproxChanged();
            void lislandmarkdistChanged();
            void dimensionsChanged();

            //void listSkinRegionChanged();

			//void controlPointsChanged();
            void currentSectionChanged();
            void currentDimensionChanged();

		private:
			ListBodySection* m_listmodel;
            ListBodySection* m_lislandmarkprox;
            ListBodySection* m_lislandmarkdist;
            ListBodySection* m_dimensions;

            //QStringList m_listSkinRegion;
            ANSURpersonalizer myANSURpersonalizer;
			AnsurDisplay display; // a display for visualizing

            // current body sections
			std::string m_current;
            // current body dim
            std::string m_currentDim;

			bool m_setcurrent;

			void importAnsurSectionfile(std::string const& filename);
			void update(); // update the body section from ansurpersonalizer
            void updateDimensions(); // update the body dimenions from ansurpersonalizer

			void update(std::string const& sectionname); //update the display for the current body section


			void displayBodySections();
			//void displayBodySectionsControlPoints();
            static QString angularPositiontoQstring(std::vector<double> const& values);
            static std::vector<double> angularPositiontoQstring(QString const& valuestr);
        };



    }

} // namespace piper

Q_DECLARE_METATYPE(piper::AnsurPersonalizing::ListBodySection*)
