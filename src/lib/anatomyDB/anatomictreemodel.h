#ifndef ANATOMICTREEMODEL_H
#define ANATOMICTREEMODEL_H

#include "treemodel.h"

class TreeModel;

class AnatomicTreeModel : public QObject
{
    Q_OBJECT
    //If it changes, the model must change
    Q_PROPERTY(QString className READ className WRITE setClassName NOTIFY classNameChanged)
    //is build from className, rolesList and with buildModelTree
    Q_PROPERTY(TreeModel* model READ getModel WRITE setModel NOTIFY modelChanged)
    //There must be at least one role, to display the name of the data in the tree
    Q_PROPERTY(QList<QVariant> roles READ getRoles WRITE setRoles NOTIFY roleChanged)
    Q_PROPERTY(QList<QVariant> qdataList READ getQDataList WRITE setQDataList NOTIFY listChanged)
public:
    AnatomicTreeModel();
    AnatomicTreeModel(std::vector<std::string> valList, QString className, QList<QVariant> rootData);
    AnatomicTreeModel(QList<QVariant> rootData);
    //    ~AnatomicTreeModel();

    QString className();
    void setClassName(QString name);

    TreeModel* getModel();
    void setModel(TreeModel* model);

    QList<QVariant> getRoles();
    void setRoles(QList<QVariant> roles);

    QList<QVariant> getQDataList();
    void setQDataList(QList<QVariant> list);

//    std::vector<std::string> getList();
//    void setList(std::vector<std::string> list);

    Q_INVOKABLE void addRole(QVariant value, int index);
    Q_INVOKABLE void appendRole(QVariant value);
    Q_INVOKABLE QVariant removeRole(int index);
    Q_INVOKABLE int removeRole(QVariant value);
    Q_INVOKABLE void reloadModelTree();
    Q_INVOKABLE QStringList searchTree(QString const& word, bool doSynonyms);

signals:
    void classNameChanged();
    void modelChanged();
    void roleChanged();
    void listChanged();

private:
    void buildModelTreeFromList(std::map<QVariant,QList<QVariant>>* model_relations, std::map<QVariant, QList<QVariant> > *model_data);
    void buildModelTreeFromList(std::map<QVariant,QList<QVariant>> *modelMap, std::vector<std::string> valList);
    void buildModelTree(std::map<QVariant,QList<QVariant>>* modelMap);
    std::vector<std::string> getParentsAmong(std::string element, std::vector<std::string> valList);

    TreeModel *m_model;
    QString m_className;
    QList<QVariant> rolesList;
    QList<QVariant> m_qdataList;
    std::vector<std::string> dataList;
};

#endif // ANATOMICTREEMODEL_H
