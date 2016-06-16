#include "anatomictreemodel.h"

#include <stdlib.h>
#include <iostream>
#include <QStringList>
#include <QVariant>
#include <QString>

#include "/home/enavarro/projet/piper/src/lib/anatomyDB/query.h"

/**
 * @brief AnatomicTreeModel::AnatomicTreeModel
 */
AnatomicTreeModel::AnatomicTreeModel()
{
    m_className = QString::fromStdString("");

    QList<QVariant> rootData;
    rootData << QString::fromStdString("");
    rolesList = rootData;
    dataList = {};
    m_qdataList = {};

//    std::cerr << "\n***************Default anatomic tree model****************\n";

    std::map<QVariant,QList<QVariant>> relations_model = {};
    this->m_model = new TreeModel(relations_model,rolesList);

//    std::cerr << "\n******************************************************************\n\n";
}

/**
  * @brief AnatomicTreeModel::AnatomicTreeModel : deprecated
  * @param rootData
  */
 AnatomicTreeModel::AnatomicTreeModel(QList<QVariant> rootData)
 {
     m_className = "Anatomical_entity";
     rolesList.clear();
     rolesList = rootData;
     dataList = {};
     m_qdataList = {};

     std::cerr << "root data is : " << rootData.at(0).toString().toStdString();
     for(int i=1; i<rootData.size();i++)
         std::cerr << ", " << rootData.at(i).toString().toStdString();
     std::cerr << "\n";

     std::map<QVariant,QList<QVariant>> relations_model;

     buildModelTree(&relations_model);
     this->m_model = new TreeModel(relations_model,rootData);
   }

/**
 * @brief AnatomicTreeModel::AnatomicTreeModel
 * @param valList
 * @param className
 * @param rootData
 */
AnatomicTreeModel::AnatomicTreeModel(std::vector<std::string> valList, QString className, QList<QVariant> rootData)
{
    m_className = className;
    rolesList.clear();
    rolesList = rootData;

    dataList = valList;
    m_qdataList = {};

    std::cerr << "\n***************Initialisation with List of values****************\nroot data is : " << rootData.at(0).toString().toStdString();

    std::map<QVariant,QList<QVariant>> relations_model;
    std::map<QVariant,QList<QVariant>> data_model;

//    buildModelTreeFromList(&relations_model, dataList); //Former way
    buildModelTreeFromList(&relations_model, &data_model);
//    this->m_model = new TreeModel(relations_model,rootData); //Former way
    this->m_model = new TreeModel(relations_model,data_model,rootData);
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

/**
 * @brief AnatomicTreeModel::reloadModelTree : actualise the model tree with the current informations of AnatomicTreeModel
 */
void AnatomicTreeModel::reloadModelTree(){
    std::cerr << "\n***************Model reloading****************\n";
    std::map<QVariant,QList<QVariant>> relations_model;
    std::map<QVariant,QList<QVariant>> data_model;

//    if(fromClassName==true){
//        dataList = anatomydb::getSubClassOfList(m_className.toStdString());
//    }

    if (dataList.size()>0){
        std::cerr << "Datalist exists \n";
//        buildModelTreeFromList(&relations_model, dataList);
        buildModelTreeFromList(&relations_model,&data_model);
        this->setModel(new TreeModel(relations_model,data_model, rolesList));
    }
    else{ //If there is no data list to match (must not happen)
//        relations_model = {};
        std::cerr << "No data list \n";
        buildModelTree(&relations_model);
        this->setModel(new TreeModel(relations_model,rolesList));
    }
//    delete m_model;
//    this->m_model = new TreeModel(relations_model,rolesList);
//    emit modelChanged();

    std::cerr << "\n******************************************************************\n\n";
}

/**
 * @brief AnatomicTreeModel::buildModelTree : deprecated
 * @param modelMap, a pointer to the map filled by the function, that can then be used to fill a model
 */
void AnatomicTreeModel::buildModelTreeFromList(std::map<QVariant,QList<QVariant>> *modelMap, std::vector<std::string> valList){

    if(anatomydb::exists(m_className.toStdString())){

        //objects to get the database statement's answer
//        std::vector<std::string> regionsList = anatomydb::getSubClassOfList(m_className.toStdString());
        std::vector<std::string>  parents;

        std::vector<std::string>  synonymsList;
        std::string  synonymsString ;

        unsigned int i;
        int nbRootItems =0;

        std::cerr << "List size : " << valList.size() << "\n";

        //For each element of valLsit
        for(i=0 ; i<valList.size() ; i++){

            std::string elem = valList[i];
            QString qElem = QString::fromStdString(elem);
            parents = getParentsAmong(elem, valList);

//            std::cerr << "\nThe element " << elem << " is child of : ****\n";
//            for(int j=0 ; j<parents.size() ; j++){
//                std::cerr << "*" << parents.at(j) << "\n";
//            }
//            std::cerr << "in the list.\n\n";

            if(parents.empty()){  //This is a root item (ex : Body, Landmark, Skin etc.)
                (*modelMap)[qElem] << rolesList[0] ;
                nbRootItems ++;
            }else{
                (*modelMap)[qElem] << QString::fromStdString(parents[0]);
            }

                    //Now we add other interesting data (the ones that will be displayed in the table)
                    //It can be none, it can be several. Here we add the synonyms (as a QVariant) if it is defined
            if(rolesList.size()>1){
                synonymsList = anatomydb::getSynonymList(elem);
                synonymsString = "";
                unsigned int k ;
                for(k = 1 ; k < synonymsList.size(); k++){
                    if( k != 1)synonymsString.append(", ");
                    synonymsString.append(synonymsList.at(k));
                }
                (*modelMap)[qElem] << QString::fromStdString(synonymsString);
            }

            for(int k = 2; k<rolesList.size(); k++){
               (*modelMap)[qElem].insert(k,QString::fromStdString(""));
            }

        }

        //Recap of the results, with interesting data
        std::cerr << "Results for " << m_className.toStdString()
//                  << " : \n Number out of bounds " << outOfBounds
                  << " \n Number of elements : " << i
                  << " \n Number of root items : " << nbRootItems << "\n";
    }else{
        std::cerr << "Access to " << m_className.toStdString() << " in database impossible. \n";
    }
}

/**
* @brief AnatomicTreeModel::buildModelTree : deprecated
* @param modelMap, a pointer to the map filled by the function, that can then be used to fill a model
*/
void AnatomicTreeModel::buildModelTree(std::map<QVariant,QList<QVariant>> *modelMap){


  if(anatomydb::exists(m_className.toStdString())){

      //objects to get the database statement's answer
      std::vector<std::string> regionsList = anatomydb::getSubClassOfList(m_className.toStdString());
      std::vector<std::string>  partOfList;
//      std::vector<std::string>  synonymsList;

//      std::string  synonymsString ;

      int outOfBounds =0;
      unsigned int i;
      int nbRootItems =0;

      //For each element of class m_className
      for(i=0 ; i<regionsList.size() ; i++){
          //regionsList has the name. partOfList has the first element of getPartOfList (first parent). Data has to be add next if it is.
          //The root item's children has to be treated differently

                  //Do the requests to get the values to associate to each role plus the parent.child relations
          partOfList = anatomydb::getPartOfList(regionsList[i],m_className.toStdString());
//          synonymsList = anatomydb::getSynonymList(regionsList[i]);

                  //This is just for the record, not useful !
          if(partOfList.size()>1){
              outOfBounds ++;
          }


                  //First, we associate the element with its parent and put this information in modelMap
          if(partOfList.empty()){  //This is a root item (ex : Body, Landmark, Skin etc.)
              (*modelMap)[QString::fromStdString(regionsList[i])] << rolesList[0] ;
              nbRootItems ++;
          }else{
              (*modelMap)[QString::fromStdString(regionsList[i])] << QString::fromStdString(partOfList[0]);
          }

                  //Now we add other interesting data (the ones that will be displayed in the table)
                  //It can be none, it can be several. Here we add the synonyms (as a QVariant) if it is defined
//          if(rolesList.size()>1){
//              synonymsString = "";
//              unsigned int k ;
//              for(k = 1 ; k < synonymsList.size(); k++){
//                  if( k != 1)synonymsString.append(", ");
//                  synonymsString.append(synonymsList.at(k));
//              }
//              (*modelMap)[QString::fromStdString(regionsList[i])] << QString::fromStdString(synonymsString);
//          }
          for(int k = 1; k<rolesList.size(); k++){
             (*modelMap)[QString::fromStdString(regionsList[i])].insert(k,QString::fromStdString(""));
          }
      }

      //Recap of the results, with interesting data
      std::cerr << "Results for build model tree from " << m_className.toStdString()
                << " : \n Number out of bounds " << outOfBounds
                << " \n Number of elements : " << i
                << " \n Number of root items : " << nbRootItems << "\n";
  }else{
      std::cerr << "Access to " << m_className.toStdString() << " in database impossible. \n";
  }
}


/**
 * @brief AnatomicTreeModel::buildModelTreeFromList better use this function than the others
 * @param model_relations
 * @param model_data
 */
void AnatomicTreeModel::buildModelTreeFromList(std::map<QVariant,QList<QVariant>> *model_relations, std::map<QVariant,QList<QVariant>> *model_data){

    if(anatomydb::exists(m_className.toStdString())){

        //objects to get the database statement's answer
//        std::vector<std::string> regionsList = anatomydb::getSubClassOfList(m_className.toStdString());
        std::vector<std::string>  parents;
        std::vector<std::string>  synonymsList;
        std::string  synonymsString ;

        unsigned int i;
        int nbRootItems =0;

//        std::cerr << "\n***** New building ****\n";
//        std::cerr << "List size : " << dataList.size() << "\n";

        //For each element of valLsit
        for(i=0 ; i<dataList.size() ; i++){

            std::string elem = dataList[i];
            QString qElem = QString::fromStdString(elem);   //Get the element of the list to add
            parents = getParentsAmong(elem, dataList);      //Get its parents among the list

//            std::cerr << "\nThe element " << elem << " is child of : ****\n";
//            for(int j=0 ; j<parents.size() ; j++){
//                std::cerr << "*" << parents.at(j) << "\n";
//            }
//            std::cerr << "in the list.\n\n";

            if(anatomydb::isEntitySubClassOf(elem,m_className.toStdString())){
                if(parents.empty()){  //This is a root item (ex : Body, Landmark, Skin etc.)
                    (*model_relations)[rolesList[0]] <<  qElem; //So its the child of the root item
                    nbRootItems ++;
                }else{
                    (*model_relations)[QString::fromStdString(parents[0])] << qElem;
                }

                        //Now we add the other interesting data (the ones that will be displayed in the table) to model_data
                        //It can be none, it can be several. Here we add the synonyms (as a QVariant) if it is defined
                if(rolesList.size()>1){
                    synonymsList = anatomydb::getSynonymList(elem);
                    synonymsString = "";
                    unsigned int k ;
    //                std::cerr << "Element " << elem << " has synonyms : ";
                    for(k = 1 ; k < synonymsList.size(); k++){
                        if( k != 1) synonymsString.append(", ");
                        synonymsString.append(synonymsList.at(k));
    //                    std::cerr << synonymsList.at(k) << ", ";
                    }
    //                std::cerr <<  " !   and his synonyms are : " << synonymsString << " .\n";
                    (*model_data)[qElem] << QString::fromStdString(synonymsString);
                }

                for(int k = 2; k<rolesList.size(); k++){
                   (*model_data)[qElem].insert(k,QString::fromStdString(""));
                }
            }
        }

        //Recap of the results, with interesting data
        std::cerr << "Results for " << m_className.toStdString()
//                  << " : \n Number out of bounds " << outOfBounds
                  << " \n Number of elements : " << i
                  << " \n Number of root items : " << nbRootItems << "\n";
    }else{
        std::cerr << "Access to " << m_className.toStdString() << " in database impossible. \n";
    }
}


/**
 * @brief AnatomicTreeModel::getParentsAmong
 * @param element
 * @param valList
 * @return Only the element's parents that are among valList
 */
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

