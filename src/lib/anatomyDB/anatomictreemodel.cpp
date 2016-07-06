#include "anatomictreemodel.h"

#include <stdlib.h>
#include <iostream>
#include <QStringList>
#include <QVariant>
#include <QString>

#include "query.h"

AnatomicTreeModel::AnatomicTreeModel()
{

    std::cerr << "\n***************Default anatomic tree model****************\n";

    setClassName(QString::fromStdString(""));

    QList<QVariant> roles;
    roles << QString::fromStdString("");
    setRoles(roles);
//    std::cerr << "Before set DataList \n";
    setDataList(new std::vector<std::string>());

    std::map<QVariant,QList<QVariant>> relations_model = {};
    std::map<QVariant,QList<QVariant>> data_model = {};
//    std::cerr << "Before set Model\n";

//    setModel(new TreeModel(relations_model, data_model, this->getRoles()));
    this->m_model = new TreeModel(relations_model, data_model, this->getRoles());

//    std::cerr << "\n******************************************************************\n\n";
}

AnatomicTreeModel::AnatomicTreeModel(std::vector<std::string> valList, QString className, QList<QVariant> roles)
{
    if(className == QString::fromStdString(""))
        className = QString::fromStdString("Anatomical_entity");

    this->setClassName(className);
    this->setRoles(roles);
//    this->setQDataList({});
    this->setDataList(&valList);

    std::cerr << "\n***************Initialisation with List of values****************\n";

    std::map<QVariant,QList<QVariant>> relations_model;
    std::map<QVariant,QList<QVariant>> data_model;

    buildModelTreeFromList(&relations_model, &data_model);
//    std::cerr << "\n***************Building done, model to go!****************\n";
//    setModel(new TreeModel(relations_model,data_model,getRoles()));
    this->m_model = new TreeModel(relations_model,data_model,roles);
}

/**
 * @brief AnatomicTreeModel::className
 * @return the className used to build the model
 */
QString AnatomicTreeModel::className(){
//    if(anatomydb::exists(m_className))
        return m_className;
//    return QString::fromStdString("");
}

/**
 * @brief AnatomicTreeModel::setClassName
 * @param name : the new class to build the model from (this modification must change the model)
 */
void AnatomicTreeModel::setClassName(QString name){
//    if(anatomydb::exists(m_className.toStdString()))
    m_className = name;
//    std::cerr << "\n----------------className changed-----------------\n";
    emit classNameChanged();
}

/**
 * @brief AnatomicTreeModel::getModel
 * @return the model
 * TODO : maybe not useful (to remove)
 */
TreeModel* AnatomicTreeModel::getModel(){
    return m_model;
}

/**
 * @brief AnatomicTreeModel::setModel
 * @param model to set
 */
void AnatomicTreeModel::setModel(TreeModel* model){
    delete this->m_model;
    m_model = model;
//    std::cerr << "\n----------------model changed-----------------\n";
    emit modelChanged();
}

/**
 * @brief AnatomicTreeModel::getRoles
 * @return  the roles that are normally displayed on the screen.
 */
QList<QVariant> AnatomicTreeModel::getRoles(){
    QList<QVariant> roles = {};
//    std::cerr << "GET - Roles are : ";
    for (unsigned int i = 0; i< m_rolesList.size(); i++){
        roles << roleToQVariant(m_rolesList.at(i));
//        std::cerr << roles.at(i).toString().toStdString() << ", ";
    }
//    std::cerr << " \n";
    return roles;
}

/**
 * @brief AnatomicTreeModel::setRoles
 * @param roles
 */
void AnatomicTreeModel::setRoles(QList<QVariant> roles){
    m_rolesList.clear();
//    QList<Role> list = {};
//    std::cerr << "Root data is : ";
    for (unsigned int i = 0; i< roles.size(); i++){
        m_rolesList << roleFromQVariant(roles.at(i));
//        std::cerr << this->roleToQVariant(getRole(i)).toString().toStdString() << ", ";
    }
//    m_rolesList = list;
//    std::cerr << "\n----------------role changed-----------------\n";
    emit roleChanged();
}

QList<QVariant> AnatomicTreeModel::getQDataList(){
    QList<QVariant> list = {};
    for(unsigned int i = 0; i < getDataList().size(); i++ ){
        list.append(QString::fromStdString(getDataList().at(i)));
    }
    return list;
}

void AnatomicTreeModel::setQDataList(QList<QVariant> qlist){

    std::vector<std::string> list = {};
//    std::cerr << " QData list set, size : " << qlist.size() << ".\n";

    for(unsigned int i = 0; i < qlist.size(); i++ ){
        list.push_back(qlist.at(i).toString().toStdString());
    }

    setDataList(&list);

//    std::cerr << "\n----------------list changed-----------------\n";
}

/**
 * @brief AnatomicTreeModel::addRole : add a role to the rolesList
 * @param value the role to insert
 * @param index where the value is put in rolesList
 */
void AnatomicTreeModel::addRole(QVariant value, int index){
    m_rolesList.insert(index,roleFromQVariant(value));
    emit roleChanged();
}

void AnatomicTreeModel::appendRole(QVariant value){
    m_rolesList.append(roleFromQVariant(value));
//    std::cerr << " The role " << value.toString().toStdString() << " is appened and there are now " << m_rolesList.size() << " roles. \n";
    emit roleChanged();
}

/**
 * @brief AnatomicTreeModel::removeRole : remove a role referenced by its index
 * @param index
 * @return the role that has been remove
 */
QVariant AnatomicTreeModel::removeRole(int index){
    QVariant role = roleToQVariant(m_rolesList.at(index));
    m_rolesList.removeAt(index);
    emit roleChanged();
    return role;
}

/**
 * @brief AnatomicTreeModel::removeRole : remove a role referenced by its name
 * @param value
 * @return the index of the removed role
 */
int AnatomicTreeModel::removeRole(QVariant value){
    int index = m_rolesList.indexOf(roleFromQVariant(value));
    m_rolesList.removeAt(index);
//    std::cerr << " The role " << value.toString().toStdString() << " is removed and there are now " << m_rolesList.size() << " roles. \n";
    emit roleChanged();
    return index;
}

void AnatomicTreeModel::reloadModelTree(){
//    std::cerr << "\n***************Model reloading****************\n Class is " <<  this->className().toStdString() << ", " << getRoles().size() << " roles. \n";
    std::map<QVariant,QList<QVariant> > relations_model = {};
    std::map<QVariant,QList<QVariant> > data_model = {};


    if (getDataList().size()>0){
//        std::cerr << "Datalist exists \n";
//        buildModelTreeFromList(&relations_model, dataList);
        buildModelTreeFromList(&relations_model,&data_model);
    }
    this->setModel(new TreeModel(relations_model,data_model, getRoles()));

//    std::cerr << "\n******************************************************************\n\n";
}


/**
 * @brief AnatomicTreeModel::searchTree
 * @param word
 * @param doSynonyms
 * @return the list of elements of anatomydb that are matching the word. Can search also in the synonyms.
 */
QStringList AnatomicTreeModel::searchTree(QString const& word, bool doSynonyms){
    std::string stdWord = word.toStdString();
    std::vector<std::string> result = anatomydb::search(stdWord,className().toStdString(),doSynonyms);
    QStringList ret = {};
//    std::cerr << "Search tree : ";
    for(int i = 0; i<result.size(); i++){
        ret << QString::fromStdString(result[i]);
//        std::cerr << result[i] << " : " <<ret.at(i).toStdString() << ", ";
    }
//    std::cerr << "\n";
    return ret;
}


void AnatomicTreeModel::buildModelTreeFromList(std::map<QVariant,QList<QVariant>> *model_relations, std::map<QVariant,QList<QVariant>> *model_data){

    std::cerr << "Class value : " << className().toStdString() ;
    bool classExists = anatomydb::exists(className().toStdString());
//    std::cerr << " exists : " << classExists << ".\n";
    int outOfBounds = 0;

    if(classExists){
        std::vector<std::string>  parents;

        unsigned int i;
        int nbRootItems =0;
        int nbDisplayedElements =0;

//        std::cerr << "\n***** New building ****\n";
//        std::cerr << "List size : " << getDataList().size() << "\n";

        for(i=0 ; i<getDataList().size() ; i++){
            std::string elem = getDataList().at(i);
            QString qElem = QString::fromStdString(elem);   //Get the element of the list to add


            if(classExists && anatomydb::isEntitySubClassOf(elem,className().toStdString())){
                            //If the class is not in the database or if the element is subclass of className, add the element
                parents = anatomydb::getPartOfList(elem,className().toStdString());
                if(parents.size()>1) outOfBounds ++;
                nbDisplayedElements ++;
//                std::cerr << "The element " << elem << " is displayed ! \n";

                parents = getParentsAmong(elem, getDataList());      //Get its parents among the list
                QVariant parent;
                if(parents.empty()){  //This is a root item (ex : Body, Landmark, Skin etc.)
                    parent = getRoles().at(0);      //So its the child of the root item
                    nbRootItems ++;
                }else{
                    parent = QString::fromStdString(parents[0]);
    //                (*model_relations)[QString::fromStdString(parents[0])] << qElem;
                }
                (*model_relations)[parent] <<  qElem;

                        //Now we add the other interesting data (the ones that will be displayed in the table) to model_data
                    for(int k = 1; k<getRoles().size(); k++){
//                        std::cerr << "The element " << elem << " has " << roleToQVariant(getRole(k)).toString().toStdString() << " : " << getDataRole(roleToQVariant(getRole(k)),QString::fromStdString(elem)).toString().toStdString() << "\n";
                       (*model_data)[qElem].insert(k,getDataRole(roleToQVariant(getRole(k)),QString::fromStdString(elem)));
                    }
            }
        }

    //Recap of the results, with interesting data
    std::cerr << "Results for " << className().toStdString()
                  << " : \n Number out of bounds " << outOfBounds
              << " \n Number of elements : " << i
              << " \n Number of displayed elements : " << nbDisplayedElements
              << " \n Number of root items : " << nbRootItems << "\n";
    }else{
        std::cerr << "Access to " << m_className.toStdString() << " in database impossible. \n";
    }
}

std::vector<std::string> AnatomicTreeModel::getParentsAmong(std::string element, std::vector<std::string> valList){
    std::vector<std::string> ret;
    ret = anatomydb::getAllParents(element,className().toStdString());

//    std::cerr << "Element " << element << " is child of : ";
//    for(int i=0 ; i<ret.size() ; ++i)
//        std::cerr <<  ret.at(i) << ", ";
//    std::cerr << "\n" << "Number of elements : "<< ret.size() << "\n";

    int i;
    for(i=0 ; i<ret.size() ; i++){     //For each parent of the element
        std::string parent = ret.at(i);                                                 //Get the current parent

//        std::cerr << "List value : " << parent;

        unsigned int j;
        for(j=0 ; j<valList.size() ; j++){                                              //For each element of the list
            if(valList.at(j)==parent){                                                      //If the parent is in it we remember the position
//                std::cerr << " is equal to  " << valList.at(j);
                break;  //Search its position in the list
            }
        }
        if(j == valList.size()){                                                        //If the whole list has been checked and the parent hasn't been found
//            std::cerr << " is not in the list and is being removed";
            ret.erase(ret.begin() + i);                                                    //We remove it from the parent's list
            i--;                                                                           //And we decrement the count
        }
//        std::cerr << " \n";
    }
//    std::cerr << "There is " << i << " parents in that list ! \n";
    return ret;
}

QVariant AnatomicTreeModel::getDataRole(QVariant role, QString qelement){
    std::vector<std::string>  valuesList = {};
    std::string  valuesString = "";
    std::string element = qelement.toStdString();
    int start =0;

    switch(roleFromQVariant(role)){
    case Name :
        valuesList.push_back(element);
        break;
    case Synonyms :
        start = 1;
        valuesList = anatomydb::getSynonymList(element);
//        std::cerr << "The element " << element << " has " << valuesList.size() << " synonyms : ";
        break;
    case Class :
        valuesList = anatomydb::getParentClassList(element);
        break;
    case Joints :
        if(anatomydb::exists("Joint")){
//            std::cerr << "The list is full of joints! \n";
            valuesList = anatomydb::getPartOfList(element,"Anatomical_entity");
//            if(valuesList.size()>1) start = 1;
//            else valuesList = {};
            start = 1;
        }
//        std::cerr << "the element " << qelement.toStdString()<< " has " <<  valuesList.size() <<" joints \n";
        break;
    default :
        break;
    }

    for(unsigned int k = start ; k < valuesList.size(); k++){
        if( k != start) valuesString.append(", ");
        valuesString.append(valuesList.at(k));
    }
//    if(roleFromQVariant(role)==Synonyms)
//        std::cerr << valuesString << " \n ";
    return QString::fromStdString(valuesString);
}


//QVariant AnatomicTreeModel::getDataRole(int index, QString qelement){
//    return getDataRole(roleToQVariant(getRole(index)),qelement);
//}


std::vector<std::string> AnatomicTreeModel::getDataList(){
//    std::cerr << " Data list accessed, size : " << dataList.size() << ".\n";
    return this->dataList;
}

void AnatomicTreeModel::setDataList(std::vector<std::string> *list){
    this->dataList.clear();

    for(unsigned int i = 0; i < list->size(); i++ ){
        this->dataList.push_back(list->at(i));
    }
//    std::cerr << " Data list set, size : " << dataList.size() << ", and original list size : " << list->size() << "\n";

    emit listChanged();
}

QVariant AnatomicTreeModel::roleToQVariant(Role r){
    QVariant ret;
    switch (r) {
    case Name:
        ret = QString::fromStdString("Name");
        break;
    case Synonyms:
        ret = QString::fromStdString("Synonyms");
        break;
    case Class:
        ret = QString::fromStdString("Class");
        break;
    case Joints:
        ret = QString::fromStdString("Joints");
        break;
    default:
        ret = QString::fromStdString("");
        break;
    }
    return ret;
}

AnatomicTreeModel::Role AnatomicTreeModel::roleFromQVariant(QVariant val){
    std::string testVal = val.toString().toStdString();
    if(testVal == "Name") return Name;
    if(testVal == "Synonyms") return Synonyms;
    if(testVal == "Class") return Class;
    if(testVal == "Joints"){
        return Joints;
    }
    return Other;
}

AnatomicTreeModel::Role AnatomicTreeModel::getRole(int i){
    return this->m_rolesList.at(i);
}

