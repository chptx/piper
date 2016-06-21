#include "anatomictreemodel.h"

#include <stdlib.h>
#include <iostream>
#include <QStringList>
#include <QVariant>
#include <QString>

#include "/home/enavarro/projet/piper/src/lib/anatomyDB/query.h"

AnatomicTreeModel::AnatomicTreeModel()
{
    m_className = QString::fromStdString("");

    QList<QVariant> roles;
    roles << QString::fromStdString("");
    rolesList = roles;
    dataList = {};
    m_qdataList = {};

//    std::cerr << "\n***************Default anatomic tree model****************\n";

    std::map<QVariant,QList<QVariant>> relations_model = {};
    std::map<QVariant,QList<QVariant>> data_model = {};
    this->m_model = new TreeModel(relations_model, data_model, rolesList);

//    std::cerr << "\n******************************************************************\n\n";
}

AnatomicTreeModel::AnatomicTreeModel(std::vector<std::string> valList, QString className, QList<QVariant> roles)
{
    if(className == QString::fromStdString(""))
        m_className = QString::fromStdString("Anatomical_entity");
    else
        m_className = className;
    rolesList.clear();
    rolesList = roles;

    dataList = valList;
    m_qdataList = {};

    std::cerr << "\n***************Initialisation with List of values****************\nroot data is : " << roles.at(0).toString().toStdString() << "\n";

    std::map<QVariant,QList<QVariant>> relations_model;
    std::map<QVariant,QList<QVariant>> data_model;

    buildModelTreeFromList(&relations_model, &data_model);
    this->m_model = new TreeModel(relations_model,data_model,roles);
}

/**
 * @brief AnatomicTreeModel::className
 * @return the className used to build the model
 */
QString AnatomicTreeModel::className(){
    return m_className;
}

/**
 * @brief AnatomicTreeModel::setClassName
 * @param name : the new class to build the model from (this modification must change the model)
 */
void AnatomicTreeModel::setClassName(QString name){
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
    delete m_model;
    m_model = model;
//    std::cerr << "\n----------------model changed-----------------\n";
    emit modelChanged();
}

/**
 * @brief AnatomicTreeModel::getRoles
 * @return  the roles that are normally displayed on the screen.
 */
QList<QVariant> AnatomicTreeModel::getRoles(){
    return rolesList;
}

/**
 * @brief AnatomicTreeModel::setRoles
 * @param roles
 */
void AnatomicTreeModel::setRoles(QList<QVariant> roles){
    rolesList.clear();
    rolesList = roles;
//    std::cerr << "\n----------------role changed-----------------\n";
    emit roleChanged();
}

QList<QVariant> AnatomicTreeModel::getQDataList(){
    QList<QVariant> list = {};
    for(unsigned int i = 0; i < dataList.size(); i++ ){
        list.append(QString::fromStdString(dataList.at(i)));
    }
    return list;
}

void AnatomicTreeModel::setQDataList(QList<QVariant> list){
    dataList.clear();
    dataList = {};

    for(unsigned int i = 0; i < list.size(); i++ ){
        dataList.push_back(list.at(i).toString().toStdString());
    }
    emit listChanged();
//    std::cerr << "\n----------------list changed-----------------\n";
}

/**
 * @brief AnatomicTreeModel::addRole : add a role to the rolesList
 * @param value the role to insert
 * @param index where the value is put in rolesList
 */
void AnatomicTreeModel::addRole(QVariant value, int index){
    rolesList.insert(index,value);
    emit roleChanged();
}

void AnatomicTreeModel::appendRole(QVariant value){
    rolesList.append(value);
    emit roleChanged();
}

/**
 * @brief AnatomicTreeModel::removeRole : remove a role referenced by its index
 * @param index
 * @return the role that has been remove
 */
QVariant AnatomicTreeModel::removeRole(int index){
    QVariant role = rolesList.at(index);
    rolesList.removeAt(index);
    emit roleChanged();
    return role;
}

/**
 * @brief AnatomicTreeModel::removeRole : remove a role referenced by its name
 * @param value
 * @return the index of the removed role
 */
int AnatomicTreeModel::removeRole(QVariant value){
    int index = rolesList.indexOf(value);
    rolesList.removeAt(index);
    emit roleChanged();
    return index;
}

void AnatomicTreeModel::reloadModelTree(){
    std::cerr << "\n***************Model reloading****************\n Class is " << m_className.toStdString() << " \n";
    std::map<QVariant,QList<QVariant> > relations_model;
    std::map<QVariant,QList<QVariant> > data_model;


    if (dataList.size()>0){
        std::cerr << "Datalist exists \n";
//        buildModelTreeFromList(&relations_model, dataList);
        buildModelTreeFromList(&relations_model,&data_model);
        this->setModel(new TreeModel(relations_model,data_model, rolesList));
    }
    else{ //If there is no data list to match (must not happen)
        relations_model = {};
        data_model = {};
        std::cerr << "No data list : you must provide a data list to create a tree\n";
        this->setModel(new TreeModel(relations_model,data_model, rolesList));
    }

    std::cerr << "\n******************************************************************\n\n";
}


/**
 * @brief AnatomicTreeModel::searchTree
 * @param word
 * @param doSynonyms
 * @return the list of elements of anatomydb that are matching the word. Can search also in the synonyms.
 */
QStringList AnatomicTreeModel::searchTree(QString const& word, bool doSynonyms){
    std::string stdWord = word.toStdString();
    std::vector<std::string> result = anatomydb::search(stdWord,m_className.toStdString(),doSynonyms);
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

//    std::cerr << "Class value : " << m_className.toStdString() ;
    bool classExists = anatomydb::exists(m_className.toStdString());

//    std::cerr << " exists : " << classExists << ".\n";

    std::vector<std::string>  parents;

    unsigned int i;
    int nbRootItems =0;

//        std::cerr << "\n***** New building ****\n";
//        std::cerr << "List size : " << dataList.size() << "\n";

    for(i=0 ; i<dataList.size() ; i++){
        std::string elem = dataList[i];
        QString qElem = QString::fromStdString(elem);   //Get the element of the list to add
        parents = getParentsAmong(elem, dataList);      //Get its parents among the list

//            std::cerr << "\nThe element " << elem << " is child of : ****\n";
//            for(int j=0 ; j<parents.size() ; j++){
//                std::cerr << "*" << parents.at(j) << "\n";
//            }
//            std::cerr << "in the list.\n\n";

        if(!classExists || anatomydb::isEntitySubClassOf(elem,m_className.toStdString())){
                        //If the class is not in the database or if the element is subclass of className, add the element
            QVariant parent;
            if(parents.empty()){  //This is a root item (ex : Body, Landmark, Skin etc.)
                parent = rolesList[0];      //So its the child of the root item
                nbRootItems ++;
            }else{
                parent = QString::fromStdString(parents[0]);
//                (*model_relations)[QString::fromStdString(parents[0])] << qElem;
            }
            (*model_relations)[parent] <<  qElem;

                    //Now we add the other interesting data (the ones that will be displayed in the table) to model_data
                    //It can be none, it can be several. Here we add the synonyms (as a QVariant) if it is defined
//            if(rolesList.size()>1){
                for(int k = 1; k<rolesList.size(); k++){
                   (*model_data)[qElem].insert(k,getDataRole(rolesList.at(k),elem));
                }


//                    synonymsList = anatomydb::getSynonymList(elem);
//                    synonymsString = "";
//                    unsigned int k ;
//    //                std::cerr << "Element " << elem << " has synonyms : ";
//                    for(k = 1 ; k < synonymsList.size(); k++){
//                        if( k != 1) synonymsString.append(", ");
//                        synonymsString.append(synonymsList.at(k));
//    //                    std::cerr << synonymsList.at(k) << ", ";
//                    }
//    //                std::cerr <<  " !   and his synonyms are : " << synonymsString << " .\n";
//                    (*model_data)[qElem] << QString::fromStdString(synonymsString);
//                }

//                for(int k = 2; k<rolesList.size(); k++){
//                   (*model_data)[qElem].insert(k,QString::fromStdString(""));
//            }
        }
    }

    //Recap of the results, with interesting data
    std::cerr << "Results for " << m_className.toStdString()
//                  << " : \n Number out of bounds " << outOfBounds
              << " \n Number of elements : " << i
              << " \n Number of root items : " << nbRootItems << "\n";
//    }else{
//        std::cerr << "Access to " << m_className.toStdString() << " in database impossible. \n";
//    }
}

std::vector<std::string> AnatomicTreeModel::getParentsAmong(std::string element, std::vector<std::string> valList){
    std::vector<std::string> ret;
    ret = anatomydb::getAllParents(element,m_className.toStdString());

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
//    std::cerr << "There is " << i << " values ! \n";
    return ret;
}

QVariant AnatomicTreeModel::getDataRole(QVariant role, std::string element){

    std::vector<std::string>  valuesList;
    std::string  valuesString ;

    if(role == QString::fromStdString("Name")) return QString::fromStdString(element);
    if(role == QString::fromStdString("Synonyms")){
        valuesList = anatomydb::getSynonymList(element);
        valuesString = "";
        unsigned int k ;
//                std::cerr << "Element " << elem << " has synonyms : ";
        for(k = 1 ; k < valuesList.size(); k++){
            if( k != 1) valuesString.append(", ");
            valuesString.append(valuesList.at(k));
//                    std::cerr << synonymsList.at(k) << ", ";
        }
//                std::cerr <<  " !   and his synonyms are : " << synonymsString << " .\n";
        return QString::fromStdString(valuesString);
    }
    if(role == QString::fromStdString("Class")){
        valuesList = anatomydb::getParentClassList(element);
        return QString::fromStdString(valuesList.at(0)); //return the first class as the class of the element
    }
    if(role == QString::fromStdString("Joints")){
        valuesString = "";
        if(anatomydb::exists("Joint")){
            valuesList = anatomydb::getPartOfList(element,"Joint");
            unsigned int k ;
            for(k = 1 ; k < valuesList.size(); k++){
                if( k != 1) valuesString.append(", ");
                valuesString.append(valuesList.at(k));
            }
        }
        return QString::fromStdString(valuesString);
    }
    return QString::fromStdString("");
}

