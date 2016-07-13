#ifndef ANATOMICTREEMODEL_H
#define ANATOMICTREEMODEL_H

#include "treemodel.h"

#ifdef WIN32
#	ifdef anatomyDB_EXPORTS
#		define ANATOMYDB_EXPORT __declspec( dllexport )
#	else
#		define ANATOMYDB_EXPORT __declspec( dllimport )
#	endif
#else
#	define ANATOMYDB_EXPORT
#endif

class TreeModel;

namespace Roles
{
  enum Role
  {
      Name,
      Synonyms,
      Class,
      PartOf,
      Landmark,
      Bibliography,
      Other
  };

  static const Role All[] = { Name, Synonyms, Class, PartOf, Landmark, Bibliography, Other};
}

class ANATOMYDB_EXPORT AnatomicTreeModel : public QObject
{
    Q_OBJECT
    //If it changes, the model must change
    Q_PROPERTY(QStringList classes READ getClasses WRITE setClasses NOTIFY classesChanged)
    //is build from className, rolesList and with buildModelTree
    Q_PROPERTY(TreeModel* model READ getModel WRITE setModel NOTIFY modelChanged)
    //There must be at least one role, to display the name of the data in the tree
    Q_PROPERTY(QList<QVariant> roles READ getRoles WRITE setRoles NOTIFY roleChanged)
    Q_PROPERTY(QList<QVariant> qdataList READ getQDataList WRITE setQDataList NOTIFY listChanged)
public:

    /**
     * @brief The Role enum, that refers all the values the AnatomicTreeModel's roles can have.
     * @todo remove the Other category, the indication of an incorrect Role is managed in the setRoles function.
     */
//    enum Role
//       {
//          Name,
//          Synonyms,
//          Class,
//          PartOf,
//          Landmark,
//          Bibliography,
//          Other
//       };


    /**
     * @brief AnatomicTreeModel : basic constructor so we can use qmlRegisterType. This builds an empty tree.
     */
    AnatomicTreeModel();
    /**
     * @brief AnatomicTreeModel : creates a tree model from a list of values.
     * @param valList : a list of strings from which the tree will be built
     * @param className : the class to display in the list. Ex : We can have a list of entities that have different classes, and we want to have a tree with just the Bones.
     * className can take a value among those data : Anatomical_entity, Joint, Bone, Landmark
     * @param roles : the details about an entity to display on the tree. It must start with "Name" which is the identifier for the entity in the tree.
     * roles can take a value among those data : Name, Synonyms, Class, PartOf, Landmark, Bibliography.
     */
    AnatomicTreeModel(std::vector<std::string> valList, QStringList classes, QList<QVariant> roles);

    AnatomicTreeModel(std::vector<std::string> valList);

    QStringList getClasses(bool all = false);
    void setClasses(QStringList names = {}); //if names are empty, the classes list is filled with the classes of the elements in the dataList

    TreeModel* getModel();
    void setModel(TreeModel* model);

    QList<QVariant> getRoles();
    void setRoles(QList<QVariant> roles = {});

    QList<QVariant> getQDataList();
    void setQDataList(QList<QVariant> list);

//    std::vector<std::string> getList();
//    void setList(std::vector<std::string> list);

    Q_INVOKABLE void addRole(QVariant value, int index);
    Q_INVOKABLE void appendRole(QVariant value);
    Q_INVOKABLE QVariant removeRole(int index);
    Q_INVOKABLE int removeRole(QVariant value);

    /**
     * @brief reloads the content of the tree. It must be called when the class, the datalist or the roles changed so that the model is up to date.
     * @todo instead of having this data to call on change, maybe call this method on setters, and make it private.
     */
    Q_INVOKABLE void reloadModelTree();

    /**
     * @brief  returns the results for the search function of anatomydb from dataList and classes
     */
    Q_INVOKABLE QStringList searchTree(QString const& word, bool doSynonyms);
    /**
     * @brief getDataRole
     * @param index
     * @param qelement
     * @return the value to set at the element's role
     * @todo remove this function
     */
//    Q_INVOKABLE QVariant getDataRole(int index, QString qelement);
    /**
     * @brief getDataRole
     * @param role
     * @param qelement
     * @return the value to set at the element's role
     */
    Q_INVOKABLE QVariant getDataRole(QVariant role, QString qelement);

    Q_INVOKABLE void removeClass(QString qClassName);
    Q_INVOKABLE void addClass(QString qClassName);

signals:
    void classesChanged();
    void modelChanged();
    void roleChanged();
    void listChanged();

private:
    /**
     * @brief buildModelTreeFromList : fills model_relations and model_data with the right data to create the TreeModel.
     * @param model_relations : a map with the parent's name as the key and the list of its children's name as the value
     * @param model_data : a map with an element's name as the key and the data to set in the tree for that item.
     */
    void buildModelTreeFromList(std::map<QVariant,QList<QVariant> >* model_relations, std::map<QVariant, QList<QVariant> > *model_data);
    /**
     * @brief getParentsAmong
     * @param element
     * @param valList
     * @return the element's parents that are among valList, from the closest to the further
     */
    std::vector<std::string> getParentsAmong(std::string element, std::string classElement, std::vector<std::string> valList);

    std::string getMatchingClass(std::string name = "");
    QStringList getElemClasses(std::string element);

    std::vector<std::string> getDataList();
    void setDataList(std::vector<std::string>* list);

    QVariant roleToQVariant(Roles::Role r);
    Roles::Role roleFromQVariant(QVariant val);
    Roles::Role getRole(int i);
    std::vector<std::string> getPartOf(std::string const& element, bool allAncestors);

    TreeModel *m_model;
    std::map<QString,bool> m_classes;
//    QStringList m_classes;// = QString::fromStdString("Anatomical_entity");
    QList<Roles::Role> m_rolesList;
//    QList<QVariant> rolesList2;
//    QList<QVariant> m_qdataList;
    std::vector<std::string> dataList;
};

#endif // ANATOMICTREEMODEL_H
