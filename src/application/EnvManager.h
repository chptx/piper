#include "common/Context.h"
#include <QObject>
#include <QString>
#include <QUrl>
#include <QtCore>
#include <QtWidgets>


namespace piper {
    namespace envmanager {
        
    struct ModelParameterItem {
        ModelParameterItem(QString const& name, QUrl const& file): m_name(name), m_file(file) {}
        QString m_name;
        QUrl m_file;
    };

    class TableEnvModel : public QAbstractListModel 
    {
        Q_OBJECT
    public:
	    TableEnvModel( QObject *parent = 0): QAbstractListModel (parent) {}
        TableEnvModel( const std::map<std::string, std::string>& mapvalues, QObject *parent = 0);
	    //implement abstract method of QAbstractTableModel
	    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;
	    Q_INVOKABLE QVariantMap get(int idx) const;
	    int rowCount(const QModelIndex &parent) const;
	    int columnCount(const QModelIndex &parent) const;
	    QHash<int, QByteArray> roleNames() const;
	    enum Roles {
            NameRole = Qt::UserRole + 1,
            ValueRole
	    };
	    bool setData(const QModelIndex &index, const QVariant &value, int role);
	    Q_INVOKABLE bool setData(int row, int column, const QVariant value)
	    {
		    int role = Qt::UserRole + 1 + column;
		    return setData(index(row,0), value, role);
	    }
	    Qt::ItemFlags flags(const QModelIndex &index) const;


	    void construct( const std::map<std::string, std::string>& mapvalues);
	    void clear();
        QList<ModelParameterItem*> items;
    };



    class EnvManager : public QObject
    {
        Q_OBJECT
	    Q_PROPERTY(TableEnvModel* m_tablemodel READ getModel)

    public:
        EnvManager();
	    Q_INVOKABLE TableEnvModel* getModel( ) ;

	    Q_INVOKABLE QString defaultName( ) const ; 

	    Q_INVOKABLE void addEnvModel(const QString& name, const QUrl& envmodelFile, const QUrl& formatRuleFile, const QString& lengthUnit);
	    Q_INVOKABLE void delEnvModel( const QString& name); 
        
        /// <summary>
        /// Sets the scale transformation factors for a given environment model.
        /// </summary>
        /// <param name="name">The name of the environment model.</param>
        /// <param name="x">Scaling factor for x-axis.</param>
        /// <param name="y">Scaling factor for y-axis.</param>
        /// <param name="z">Scaling factor for z-axis.</param>
        Q_INVOKABLE void setScale(const QString& name, double x, double y, double z);

        /// <summary>
        /// Sets the translation distances for a given environment model.
        /// </summary>
        /// <param name="name">The name of the environment model.</param>
        /// <param name="x">Translation distance along x-axis.</param>
        /// <param name="y">Translation distance along y-axis.</param>
        /// <param name="z">Translation distance along z-axis.</param>
        Q_INVOKABLE void setTranslation(const QString& name, double x, double y, double z);

        /// <summary>
        /// Sets the rotation for a given environment model.
        /// </summary>
        /// <param name="name">The name of the environment model.</param>
        /// <param name="x">Rotation around x-axis, in degrees.</param>
        /// <param name="y">Rotation around y-axis, in degrees.</param>
        /// <param name="z">Rotation around z-axis, in degrees.</param>
        Q_INVOKABLE void setRotation(const QString& name, double x, double y, double z);

        /// <summary>
        /// The scale transformation of a specified environment model.
        /// </summary>
        /// <param name="name">The name of the environment model.</param>
        /// <returns>3 scale factors - for X, Y and Z axis on indices 0, 1, 2 respectively of the returned array.</returns>
        Q_INVOKABLE QVariantList getScale(const QString& name);

        /// <summary>
        /// The scale transformation of a specified environment model.
        /// </summary>
        /// <param name="name">The name of the environment model.</param>
        /// <returns>3 translation distances - for X, Y and Z axis on indices 0, 1, 2 respectively of the returned array.</returns>
        Q_INVOKABLE QVariantList getTranslation(const QString& name);

        /// <summary>
        /// The scale transformation of a specified environment model.
        /// </summary>
        /// <param name="name">The name of the environment model.</param>
        /// <returns>3 rotation angles - around X, Y and Z axis on indices 0, 1, 2 respectively of the returned array. In degrees.</returns>
        Q_INVOKABLE QVariantList getRotation(const QString& name);

        /// <summary>
        /// Changes the visibility of a specified environment model in the Context's VtkDisplay.
        /// </summary>
        /// <param name="name">The name of the environment model.</param>
        /// <param name="visible">If set to <c>true</c>, the specified model will be visible.</param>
        Q_INVOKABLE void envVisible(const QString& name, bool visible);

        /// <summary>
        /// Changes the opacity of a specified environment model in the Context's VtkDisplay.
        /// </summary>
        /// <param name="name">The name of the environment model.</param>
        /// <param name="opacity">1 for fully opaque, 0 for fully transparent.</param>
        Q_INVOKABLE void setEnvOpacity(const QString& name, QVariant opacity);

    public slots:
	    void update();

    signals:
        void defaultNameChanged();
        void modelChanged();
	    void datachanged();
        
        /// <summary>
        /// Signal emitted when rotation of the model changes.
        /// </summary>
        /// <param name="name">The name of the environment model as specified by the user.</param>
        /// <param name="x">The current rotation along x-axis in degrees.</param>
        /// <param name="y">The current rotation along y-axis in degrees.</param>
        /// <param name="z">The current rotation along z-axis in degrees.</param>
        void envRotated(std::string name, double x, double y, double z);
        
        /// <summary>
        /// Signal emitted when translation of the model changes.
        /// </summary>
        /// <param name="name">The name of the environment model as specified by the user.</param>
        /// <param name="x">The current absolute displacement along x-axis.</param>
        /// <param name="y">The current absolute displacement along y-axis.</param>
        /// <param name="z">The current absolute displacement along z-axis.</param>
        void envTranslated(std::string name, double x, double y, double z);

        /// <summary>
        /// Signal emitted when scale of the model changes.
        /// </summary>
        /// <param name="name">The name of the environment model as specified by the user.</param>
        /// <param name="x">The current scale factor of x-axis (compared to the original model).</param>
        /// <param name="y">The current scale factor of y-axis (compared to the original model).</param>
        /// <param name="z">The current scale factor of z-axis (compared to the original model).</param>
        void envScaled(std::string name, double x, double y, double z);
        
        /// <summary>
        /// Signal emitted when visibility of the model changes.
        /// </summary>
        /// <param name="name">The name of the environment model as specified by the user.</param>
        /// <param name="isVisible">If set to <c>true</c>, the user requests the model to be visible, otherwise it should be made invisible.</param>
        void envVisibleChanged(std::string name, bool isVisible);
        
        /// <summary>
        /// Signal emitted when opacity of the model changes.
        /// </summary>
        /// <param name="name">The name of the environment model as specified by the user.</param>
        /// <param name="currentOpacity">The current opacity requested by the user, 0 = fully transparent, 1 = fully opaque.</param>
        void envOpacityChanged(std::string name, double currentOpacity);

    private:
        QString m_info;

	    std::map<std::string,std::string> m_mapfile;
	    TableEnvModel* m_tablemodel;
	    int m_count;
	    QString m_defaultname;
	    void updateDefaultName();

    };

    }
}

Q_DECLARE_METATYPE(piper::envmanager::TableEnvModel*)
