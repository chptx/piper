#include "sofaDisplay.h"

#include <QDebug>
#include <QTextStream>
#include <QFileInfo>
#include <QProcess>
#include <QCoreApplication>

#include <tinyxml/tinyxml2.h>
#include "common/Context.h"
#include "hbm/Metadata.h"
#include <QQmlProperty>
#include <QMetaObject>
#include <QVariant>

namespace piper {

using namespace hbm;


SofaDisplay::SofaDisplay():itEntities(0)
{
}

QString SofaDisplay::test(QObject* sofaScene){
    std::cerr<<std::endl<<"helloSOFADISPLAY"<<std::endl<<std::endl;

  /*   if(sofaScene!=nullptr){
                QVariant returnedValue;
                QString msg="@/origin.activated";
                       QString msg3="@/origin.dt";
                QVariant invValue;

                std::cerr <<std::endl<<"OOeeeeeeeeOEEE "<< QQmlProperty::read(sofaScene, "source").toString().toStdString()<<std::endl;
                
                QMetaObject::invokeMethod(sofaScene, "onDataValue",Q_RETURN_ARG(QVariant, returnedValue),Q_ARG(QString, msg));
                std::cerr <<std::endl<<"OOeeeeeeeeOEEE2 "<< std::endl<<returnedValue.toString().toStdString()<<std::endl;
                invValue=QVariant::fromValue(!returnedValue.toBool());
                std::cerr<<"test "<<returnedValue.toBool()<<" testtInv  "<<invValue.toString().toStdString()<<std::endl;
                QMetaObject::invokeMethod(sofaScene, "onSetDataValue",Q_ARG(QString, msg),Q_ARG(QVariant, invValue));
                QMetaObject::invokeMethod(sofaScene, "onDataValue",Q_RETURN_ARG(QVariant, returnedValue),Q_ARG(QString, msg));
                std::cerr <<std::endl<<"OOeeeeeeeeOEEE3 "<< std::endl<<returnedValue.toString().toStdString()<<std::endl;
            }
*/
    if (!Context::instance().model().empty()) {

        Metadata::EntityCont const& entities = Context::instance().model().metadata().entities();
        int newItEntities=0;

                   

        for(Metadata::EntityCont::const_reverse_iterator it = entities.rbegin() ; it != entities.rend() ; ++it,++newItEntities) {
            if(newItEntities==itEntities){

             if(sofaScene!=nullptr){
                QVariant returnedValue;
                QString msg="@/"+QString::fromStdString(it->second.name())+".activated";
                       QString msg3="@/origin.dt";
                QVariant invValue;

                std::cerr <<std::endl<<"OOeeeeeeeeOEEE "<< QQmlProperty::read(sofaScene, "source").toString().toStdString()<<std::endl;
                
                QMetaObject::invokeMethod(sofaScene, "onDataValue",Q_RETURN_ARG(QVariant, returnedValue),Q_ARG(QString, msg));
                std::cerr <<std::endl<<"OOeeeeeeeeOEEE2 "<< std::endl<<returnedValue.toString().toStdString()<<std::endl;
                invValue=QVariant::fromValue(!returnedValue.toBool());
                std::cerr<<"test "<<returnedValue.toBool()<<" testtInv  "<<invValue.toString().toStdString()<<std::endl;
                QMetaObject::invokeMethod(sofaScene, "onSetDataValue",Q_ARG(QString, msg),Q_ARG(QVariant, invValue));
                QMetaObject::invokeMethod(sofaScene, "onDataValue",Q_RETURN_ARG(QVariant, returnedValue),Q_ARG(QString, msg));
                std::cerr <<std::endl<<"OOeeeeeeeeOEEE3 "<< std::endl<<returnedValue.toString().toStdString()<<std::endl;
            }
            
            std::cerr << QString::fromStdString(it->second.name()).toStdString() << ", ";
      
            itEntities++;
            return QString::fromStdString(it->second.name());
        }
        }
    }
return QString();
}

 QStringList * SofaDisplay::SofaEntities(QObject* sofaScene){
    _sofaEntities.clear();

    if (!Context::instance().model().empty()) {
        Metadata::EntityCont const& entities = Context::instance().model().metadata().entities();

         for(Metadata::EntityCont::const_reverse_iterator it = entities.rbegin() ; it != entities.rend() ; ++it) {
             
         }
    }



     return &_sofaEntities;
 }
    


}
