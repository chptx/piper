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

    setClasses({QString::fromStdString("")});

//    QList<QVariant> roles;
//    roles << QString::fromStdString("");
    setRoles({});
//    std::cerr << "Before set DataList \n";
    setDataList(new std::vector<std::string>());

    std::map<QVariant,QList<QVariant>> relations_model = {};
    std::map<QVariant,QList<QVariant>> data_model = {};
//    std::cerr << "Before set Model\n";

//    setModel(new TreeModel(relations_model, data_model, this->getRoles()));
    this->m_model = new TreeModel(relations_model, data_model, this->getRoles());

//    std::cerr << "\n******************************************************************\n\n";
}

AnatomicTreeModel::AnatomicTreeModel(std::vector<std::string> valList, QStringList classes, QList<QVariant> roles)
{
    this->setRoles(roles);
//    this->setQDataList({});
    this->setDataList(&valList);
    this->setClasses(classes);

    std::cerr << "\n***************Initialisation with List of values****************\n";

    std::map<QVariant,QList<QVariant>> relations_model;
    std::map<QVariant,QList<QVariant>> data_model;

    buildModelTreeFromList(&relations_model, &data_model);
//    std::cerr << "\n***************Building done, model to go!****************\n";
//    setModel(new TreeModel(relations_model,data_model,getRoles()));
    this->m_model = new TreeModel(relations_model,data_model,roles);
//    std::cerr << "Model done \n";
}

AnatomicTreeModel::AnatomicTreeModel(std::vector<std::string> valList)
{
    this->setRoles();
//    this->setQDataList({});
    this->setDataList(&valList);
    this->setClasses();

    std::cerr << "\n***************Initialisation with List of values****************\n";

    std::map<QVariant,QList<QVariant>> relations_model;
    std::map<QVariant,QList<QVariant>> data_model;

    buildModelTreeFromList(&relations_model, &data_model);
//    std::cerr << "\n***************Building done, model to go!****************\n";
//    setModel(new TreeModel(relations_model,data_model,getRoles()));
    this->m_model = new TreeModel(relations_model,data_model,this->getRoles());
//    std::cerr << "Model done \n";
}


/**
 * @brief AnatomicTreeModel::getClasses
 * @return the classes used to build the model
 */
QStringList AnatomicTreeModel::getClasses(bool all){
    QStringList classes = {};

    for (std::map<QString,bool>::iterator c = m_classes.begin(); c != m_classes.end(); c++){
//        roles << roleToQVariant(m_classes.at(i));
//        std::cerr << "Class no " << i << " is " << m_classes.at(i).toStdString() << " \n";
        if(all || c->second)
            classes << c->first;
    }
    return classes;
}

/**
 * @brief AnatomicTreeModel::setClasses
 * @param name : the new class to build the model from (this modification must change the model)
 */
void AnatomicTreeModel::setClasses(QStringList names){
    m_classes.clear();

    if(names.empty()){
        for(unsigned int j = 0; j < dataList.size(); j ++){
            std::string currentElem = dataList.at(j);
            std::vector<std::string> currentClasses = {};

            if(anatomydb::exists(currentElem))
                currentClasses = anatomydb::getParentClassList(currentElem);

            for(int i = 0; i < currentClasses.size(); i ++){
                if(currentClasses.at(i) != "Anatomical_entity")
                    addClass(QString::fromStdString(currentClasses.at(i)));
            }
        }
    }else{
        for (unsigned int i = 0; i< names.size(); i++){
    //        roles << roleToQVariant(m_classes.at(i));
//            std::cerr << "Class no " << i << " is " << names.at(i).toStdString() << " \n";
            if(anatomydb::exists(names.at(i).toStdString()))
                m_classes[names.at(i)] = true;
        }
    }


//    std::cerr << "\n----------------classes changed-----------------\n";
    emit classesChanged();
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
//    std::cerr << "GET - Roles are " << m_rolesList.size() << " : ";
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
//    std::cerr << "Root data has " << roles.size() << " elements : ";
    if(roles.empty()){
//        for(int i=Name; i<Other; i++){
//            m_rolesList << i;
//            std::cerr << "role is set : " << m_rolesList.at(i) << "\n";
//        }
        for ( const auto r : Roles::All )
            m_rolesList << r;
//          fun( e );
    }else{
        for (unsigned int i = 0; i< roles.size(); i++){
            m_rolesList << roleFromQVariant(roles.at(i));
    //        std::cerr << this->roleToQVariant(getRole(i)).toString().toStdString() << " - " << roles.at(i).toString().toStdString() << ", ";
        }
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


void AnatomicTreeModel::removeClass(QString qClassName){
//    std::string className = qClassName.toStdString();
//    for(int j = 0; j< m_classes.size(); j++){
//        if(className.compare(m_classes.at(j).toStdString()) == 0){
// //                    std::cerr << "The class of " << elem << " is " << classList.at(i) << ", element classes : " << classList.size() << ", classes : " << m_classes.size() <<"\n";
//            m_classes.removeAt(j);
// //            retClass = classList.at(i);
//            break;
//        }
//    }
//    m_classes.erase(qClassName);
    m_classes[qClassName] = false;
    emit classesChanged();
}

void AnatomicTreeModel::addClass(QString qClassName){
//    std::string className = qClassName.toStdString();
//    int j;
//    for(j = 0; j< m_classes.size(); j++){
//        if(className.compare(m_classes.at(j).toStdString()) == 0){
// //                    std::cerr << "The class of " << elem << " is " << classList.at(i) << ", element classes : " << classList.size() << ", classes : " << m_classes.size() <<"\n";
//            break;
//        }
//    }
//    if(j == m_classes.size()){
//        m_classes.append(QString::fromStdString(className));
//    }
    m_classes[qClassName] = true;
    emit classesChanged();
}



void AnatomicTreeModel::reloadModelTree(){
//    std::cerr << "\n***************Model reloading****************\n " << getRoles().size() << " roles. \n";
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
    QStringList retVal = {};
    std::vector<std::string> result = {};

    QStringList classes = getClasses(true);
    for(int i =0; i< classes.size(); i++){
//        std::cerr << "search tree\n";
        std::vector<std::string> temp = anatomydb::search(stdWord,classes.at(i).toStdString(),doSynonyms);

        result.insert( result.end(), temp.begin(), temp.end() );
    }
    for(int j = 0; j<result.size(); j++){
        retVal << QString::fromStdString(result[j]);
    }

    return retVal;
}


std::string AnatomicTreeModel::getMatchingClass(std::string name){
    std::string elem = "";
    std::string retClass = "";

//    std::cerr << "Get Matching Class \n";
//    if(name != "") elem = name;
//    std::cerr << "get matching class \n";
    if(anatomydb::exists(name)){
        elem = name;
        std::vector<std::string> classList= anatomydb::getParentClassList(elem);

        for(int i = 0; i < classList.size(); i++){
//            QStringList classes = this->getClasses(false);
//            for(int j = 0; j< m_classes.size(); j++){
//                if(classList.at(i).compare(m_classes.at(j).toStdString()) == 0){
// //                    std::cerr << "The class of " << elem << " is " << classList.at(i) << ", element classes : " << classList.size() << ", classes : " << m_classes.size() <<"\n";
//                    retClass = classList.at(i);
//                    break;
//                }
//            }
            QString key =QString::fromStdString(classList.at(i));
            if((m_classes.find(key) != m_classes.end()) && m_classes.at(key)){
                retClass = classList.at(i);
                break;
            }
        }
    }else{
        std::cerr << "The element " << name << " is not an anatomy DB element. \n";
    }

    return retClass;
}


void AnatomicTreeModel::buildModelTreeFromList(std::map<QVariant,QList<QVariant>> *model_relations, std::map<QVariant,QList<QVariant>> *model_data){

//    bool classExists = anatomydb::exists(className().toStdString());
//    std::cerr << " exists : " << classExists << ".\n";
    int outOfBounds = 0;

//    if(classExists){

        std::vector<std::string>  parents;

        unsigned int i;
        int nbRootItems =0;
        int nbDisplayedElements =0;

//        std::cerr << "\n***** New building ****\n";
//        std::cerr << "List size : " << getDataList().size() << "\n";

        for(i=0 ; i<getDataList().size() ; i++){
            std::string elem = getDataList().at(i);
            QString qElem = QString::fromStdString(elem);   //Get the element of the list to add

            std::string elemClass = getMatchingClass(elem);

            if(elemClass != ""){
//                std::cerr << "The class of " << elem << " is " << elemClass <<"\n";

                            //If the class is not in the database or if the element is subclass of className, add the element
//                parents = anatomydb::getPartOfList(elem,elemClass);
//                if(parents.size()>1) outOfBounds ++;
                nbDisplayedElements ++;
//                std::cerr << "The element " << elem << " is displayed ! \n";

                parents = getPartOf(elem,true);      //Get its parents among the list
//                std::vector<std::string>  parentsRegion = getParentsAmong(elem, "Region", getDataList());
//                parents.insert(parents.begin(),parentsRegion.begin(), parentsRegion.end());


//                std::vector<std::string>  parents = {};
//                for(int j = 0; j < classes.size(); j ++){
//                    std::vector<std::string>  parentsTemp = getParentsAmong(elem, classes.at(j).toStdString(), currentDataList);
//                    parents.insert(parents.begin(),parentsTemp.begin(), parentsTemp.end());
//                    std::cerr << parentsTemp.size(), " parents of class ", classes.at(j).toStdString(), "\n";
//                }

                QVariant parent;
                if(parents.empty()){  //This is a root item (ex : Body, Landmark, Skin etc.)
                    parent = getRoles().at(0);      //So its the child of the root item
                    nbRootItems ++;
                }else{
                    parent = QString::fromStdString(parents[0]);
                    if(parents.size()>1) outOfBounds ++;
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
    std::cerr // << "Results for " << className().toStdString()
                  << " : \n Number out of bounds " << outOfBounds
              << " \n Number of elements : " << i
              << " \n Number of displayed elements : " << nbDisplayedElements
              << " \n Number of root items : " << nbRootItems << "\n";
//    }else{
//        std::cerr << "Access to " << m_className.toStdString() << " in database impossible. \n";
//    }
}

std::vector<std::string> AnatomicTreeModel::getParentsAmong(std::string element, std::string classElement, std::vector<std::string> valList){
    std::vector<std::string> ret = {};
//    std::cerr << "Get Parents Among \n";
    if(!anatomydb::exists(classElement)){
        std::cerr << " The class " << classElement << " is not in anatomy DB ! The parents of " << element << " are not accessible. \n";
    }
    else{
        ret = anatomydb::getAllParents(element,classElement);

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
    case Roles::Name :
        valuesList.push_back(element);
        break;
    case Roles::Synonyms :
        start = 1;
//        std::cerr << "get data role synonym \n";
        valuesList = anatomydb::getSynonymList(element);
//        std::cerr << "The element " << element << " has " << valuesList.size() << " synonyms : ";
        break;
    case Roles::Class :
//        std::cerr << "get data role class \n";
        valuesList = anatomydb::getParentClassList(element);
        break;
    case Roles::PartOf :
        valuesList = this->getPartOf(element,false);
        start = 1;
        break;
    case Roles::Bibliography :
//        std::cerr << "get data role bibliography \n";
        if(anatomydb::exists("Bibliography")){
            valuesList = anatomydb::getEntityBibliographyList(element);
//            std::cerr << element << " has " << valuesList.size()<< " bibliographies \n";
        }
        break;
//    default :
//        break;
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

QVariant AnatomicTreeModel::roleToQVariant(Roles::Role r){
    QVariant ret;
    switch (r) {
    case Roles::Name:
        ret = QString::fromStdString("Name");
        break;
    case Roles::Synonyms:
        ret = QString::fromStdString("Synonyms");
        break;
    case Roles::Class:
        ret = QString::fromStdString("Class");
        break;
    case Roles::PartOf:
        ret = QString::fromStdString("PartOf");
        break;
    case Roles::Bibliography:
        ret = QString::fromStdString("Bibliography");
        break;
    default:
        ret = QString::fromStdString("");
        break;
    }
    return ret;
}

Roles::Role AnatomicTreeModel::roleFromQVariant(QVariant val){
    std::string testVal = val.toString().toStdString();
    if(testVal == "Name") return Roles::Name;
    if(testVal == "Synonyms") return Roles::Synonyms;
    if(testVal == "Class") return Roles::Class;
    if(testVal == "PartOf") return Roles::PartOf;
    if(testVal == "Bibliography") return Roles::Bibliography;
    return Roles::Other;
}

Roles::Role AnatomicTreeModel::getRole(int i){
    return this->m_rolesList.at(i);
}

QStringList AnatomicTreeModel::getElemClasses(std::string element){
    std::string elemClass = this->getMatchingClass(element);
    if(!anatomydb::exists(elemClass)) return {};
    QStringList allClasses = this->getClasses(true);
    QStringList finalClasses = {};
    std::string region = "Region";
    for(int i = 0; i < allClasses.size(); i ++){
        if((allClasses.at(i).toStdString() != elemClass)&&(allClasses.at(i).toStdString() != region)){
            finalClasses.append(allClasses.at(i));
        }
    }
    finalClasses.push_front(QString::fromStdString(region));
    finalClasses.push_front(QString::fromStdString(elemClass));
    return finalClasses;
}


std::vector<std::string> AnatomicTreeModel::getPartOf(std::string const& element, bool allAncestors){
    std::vector<std::string> partOf = {};
    QStringList classes = this->getElemClasses(element);

//    std::cerr << " get part of get " << classes.size() << " classes\n";
//    bool anatDone = false;

    for(int i = 0; i < classes.size(); i ++){
//        if(classes.at(i).toStdString() != "Anatomical_entity"
//                (!anatDone)||((classes.at(i).toStdString() != "Joint")
//            &&(classes.at(i).toStdString() != "Bone")
//               &&(classes.at(i).toStdString() != "Region"))
//                ){
            std::vector<std::string> parents = {};
            if(allAncestors)
                parents = this->getParentsAmong(element, classes.at(i).toStdString(),this->getDataList());
            else{
//                std::cerr << "get partof some ancestors \n";
//                if(anatomydb::exists(element) && (anatomydb::exists(classes.at(i).toStdString())))
                    parents = anatomydb::getPartOfList(element,classes.at(i).toStdString());
//                else std::cerr << "wtf on " << element << " ! \n";
            }
            partOf.insert(partOf.end(),parents.begin(),parents.end());
//            if(classes.at(i).toStdString() == "Anatomical_entity")
//                anatDone == true;
//        }
    }

    return partOf;
}

