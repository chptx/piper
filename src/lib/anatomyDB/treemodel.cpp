/****************************************************************************
**
** Copyright (C) 2015 The Qt Company Ltd.
** Contact: http://www.qt.io/licensing/
**
** This file is part of the examples of the Qt Toolkit.
**
** $QT_BEGIN_LICENSE:BSD$
** You may use this file under the terms of the BSD license as follows:
**
** "Redistribution and use in source and binary forms, with or without
** modification, are permitted provided that the following conditions are
** met:
**   * Redistributions of source code must retain the above copyright
**     notice, this list of conditions and the following disclaimer.
**   * Redistributions in binary form must reproduce the above copyright
**     notice, this list of conditions and the following disclaimer in
**     the documentation and/or other materials provided with the
**     distribution.
**   * Neither the name of The Qt Company Ltd nor the names of its
**     contributors may be used to endorse or promote products derived
**     from this software without specific prior written permission.
**
**
** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
** "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
** LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
** A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
** OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
** SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
** LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
** DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
** THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
** (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
** OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE."
**
** $QT_END_LICENSE$
**
****************************************************************************/

/*
    treemodel.cpp

    Provides a simple tree model to show how to create and use hierarchical
    models.
*/

#include "treeitem.h"
#include "treemodel.h"
#include <stdlib.h>
#include <iostream>

TreeModel::TreeModel(std::map<QVariant, QList<QVariant>> &relations_model, QList<QVariant> rootData, QObject *parent)
    : QAbstractItemModel(parent)
{
    int nbRoles;
    //first we set all the roles of the model
    for( nbRoles = 0 ; nbRoles < rootData.size() ; nbRoles++){ //we don't start from 0, it is the parent
        m_roleNameMapping[nbRoles] = rootData.at(nbRoles).toByteArray();
        std::cerr << "this is a role : " << rootData.at(nbRoles).toString().toStdString() << "\n";
    }

    nbRoles --;

    std::map<QVariant,TreeItem*> refersTo;
    QList<QVariant> tempData;
    std::map<QVariant,QList<QVariant>>::iterator it;

    //Then we create the root item and we memorize it
    for(int j = 1; j < nbRoles; j++)    tempData << rootData.at(j);
    rootItem = new TreeItem(tempData);
    refersTo[rootData.at(0)] = rootItem; //Root data has no parents so its first data is its name, not its parent

//    std::cerr << "creation of items ! " << rootItem->data(0).toString().toStdString() << "\n";

    //Now we create and memorize all of the items
    for (it=relations_model.begin(); it!=relations_model.end(); ++it){
             //Build current item
        tempData.clear();
        tempData << it->first;

//        std::cerr << "Creation of item " << it->first.toString().toStdString();
        nbRoles = it->second.size();
        for(int j = 1; j < nbRoles; j++){
//            std::cerr << " : " << (it->second).at(j).toString().toStdString() << ", ";
            tempData << (it->second).at(j);
        }

//        std::cerr << "\n";
        TreeItem* currentItem = new TreeItem(tempData);

            //Put its reference in refersTo
        refersTo[it->first] = currentItem;
    }

    //Eventually, we build the relations between the items
    for (it=relations_model.begin(); it!=relations_model.end(); ++it){
//        std::cerr << "\n" << it->first.toString().toStdString() << " is child of : " << (it->second).at(0).toString().toStdString();
        TreeItem* currentItem = refersTo[it->first];             //get the item matching the name
        refersTo[(it->second).at(0)]->appendChild(currentItem);           //bind the child as the child
//        currentItem->m_parentItem = refersTo[(it->second).at(0)];
//        currentItem->setParentItem(refersTo[(it->second).at(0)]);        //bind the parent as the parent
    }
//    std::cerr << "\n";
}

/**
 * @brief TreeModel::TreeModel the constructor to use
 * @param relations
 * @param data
 * @param rootData
 * @param parent
 */
TreeModel::TreeModel(std::map<QVariant, QList<QVariant>> &relations, std::map<QVariant, QList<QVariant>> &data, QList<QVariant> rootData, QObject * parent){
    for(int nbRoles = 0 ; nbRoles < rootData.size() ; nbRoles++)
        m_roleNameMapping[nbRoles] = rootData.at(nbRoles).toByteArray();

    rootItem = new TreeItem(rootData);
    rootItem = buildData(relations,data,rootData[0],0);
}



TreeModel::~TreeModel()
{
    delete rootItem;
}

int TreeModel::columnCount(const QModelIndex &parent) const
{
//    int returnVal;
    if (parent.isValid())
        return static_cast<TreeItem*>(parent.internalPointer())->columnCount();
    else
        return rootItem->columnCount();
}

QVariant TreeModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    //Get the item corresponding to the index
    TreeItem *item = static_cast<TreeItem*>(index.internalPointer());

    if(m_roleNameMapping.contains(role) && (role >= 0) && (role < item->columnCount()))
        return item->data(role);

    return QVariant();
}

Qt::ItemFlags TreeModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return 0;

    return QAbstractItemModel::flags(index);
}

QVariant TreeModel::headerData(int section, Qt::Orientation orientation,
                               int role) const
{
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole)
    {
        return rootItem->data(section);
    }

    return QVariant();
}

QModelIndex TreeModel::index(int row, int column, const QModelIndex &parent)
            const
{
    if (!hasIndex(row, column, parent))
        return QModelIndex();

    TreeItem *parentItem;

        //If the parent is not valid, the default parent is the root of the tree
    if (!parent.isValid())
        parentItem = rootItem;
    else
        parentItem = static_cast<TreeItem*>(parent.internalPointer());  //data pointer from the model index, refers a TreeItem object

    TreeItem *childItem = parentItem->child(row);       //Build the child item corresponding to the row
    if (childItem)
        return createIndex(row, column, childItem);     //Build the index and return it, with all the necessary data
    else
        return QModelIndex();
}

QModelIndex TreeModel::parent(const QModelIndex &index) const
{
    if (!index.isValid())
        return QModelIndex();

    TreeItem *childItem = static_cast<TreeItem*>(index.internalPointer());
    TreeItem *parentItem = childItem->parentItem();

    if (parentItem == rootItem)
        return QModelIndex();

    return createIndex(parentItem->row(), parentItem->columnCount(), parentItem);
}

int TreeModel::rowCount(const QModelIndex &parent) const
{
    TreeItem *parentItem;
    if (parent.column() > 0)
        return 0;

    if (!parent.isValid()){
//        std::cerr << "Invalid parent for " << rootItem->data(0).toString().toStdString() <<" \n";
        parentItem = rootItem;
    }else
        parentItem = static_cast<TreeItem*>(parent.internalPointer());

//    if(parentItem != rootItem){
//        std::cerr << "The item "<< parentItem->data(0).toString().toStdString()  << " has " << parentItem->childCount() << " children. \n";
//    }

    return parentItem->childCount();
}

QHash<int, QByteArray> TreeModel::roleNames() const
{
    return m_roleNameMapping;
}


TreeItem* TreeModel::buildData(std::map<QVariant, QList<QVariant>> &relations, std::map<QVariant, QList<QVariant>> &data, QVariant current, TreeItem* parent){
    TreeItem* item;
    if(current==rootItem->data(0)){ // parent == 0){ //Current is rootItem
        item = rootItem;
//        std::cerr << "** " << item->data(0).toString().toStdString() << "is the root item\n";
    }else{

        QList<QVariant> item_data = data.at(current);
//        std::cerr << "The item name of " << current.toString().toStdString() << " : " << item_data.at(0).toString().toStdString() << "is empty \n";
        item_data.push_front(current);
//        item_data.replace(0,current);
        item = new TreeItem(item_data,parent);
//          std::cerr << "The item name of " << current.toString().toStdString() << " : " << data.at(current).at(0).toString().toStdString() << "is full \n";
    }
//    std::cerr << "** " << current.toString().toStdString();
//    std::cerr << "** " << item->data(0).toString().toStdString();

    if(relations.find(current) != relations.end()){

        QList<QVariant> children = relations.at(current);
//        std::cerr << " is parent of " << children.size() <<" children : \n";
        for (int i = 0; i < children.size(); i++){
            TreeItem* child = buildData(relations,data,children.at(i),item);
            item->appendChild(child);
//            std::cerr << " ";
        }
    }

//    std::cerr << "****** End "<< current.toString().toStdString() <<" ****** \n";
    return item;
}
