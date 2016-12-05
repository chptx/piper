#include "GlobalParameter.h"

#include <QStringList>
#include <QString>
#include <QFile>
#include <QTextStream>
#include <QList>

#include <common/helper.h>
#include <common/logging.h>
#include <common/Context.h>
#include <QtConcurrent/QtConcurrent>
#include "common/XMLValidationProcess.h"

#include <iostream>
#include <string>
#include <iostream>
#include <fstream>
#include <stdio.h>
#include <sstream>

namespace piper 
{
    GlobalParameter::GlobalParameter()
    {
        std::cout << "Output Test" << std::endl;
    }


    void GlobalParameter::init()
    {
        pInfo() << "Hello";
        std::cout << "World" << std::endl;
        //return NULL;
        //QFile file(QCoreApplication::applicationDirPath());
        //std::cout << "Path : " << QCoreApplication::applicationDirPath().toStdString() << std::endl;


        /*
        //Open GlobalParameters Xml File
        //QFile file(context:: +"/anthropoPerso/dataBase/Dataset_Ansur_1989/Reference_ansur_withBMI.csv");
        if (!file.open(QIODevice::ReadOnly)) {
            pInfo() << file.errorString();
        }
        //Go through the database file
        while (!file.atEnd())
        {
            //Read the current line
            QByteArray line = file.readLine();

            QString firstOfLine = QString::fromStdString(line.split(',').first().toStdString());
            QString lastOfLine = QString::fromStdString(line.split(',').last().toStdString());

            if (lastOfLine.contains("Numeric"))
            {
                list.append(firstOfLine);
            }
        }
        return 0;*/
    }

    /*
    bool GlobalParameter::getBool(std::string const& moduleName, std::string const& parameterName)
    {
        QVariant value = m_parameter.value(checkKey(moduleName, parameterName));
        if (!value.canConvert(QMetaType::Bool))
            throw std::runtime_error("GlobalParameter: cannot get parameter as boolean module: "+moduleName+" parameter: "+parameterName);
        return value.toBool();
    }

    unsigned int GlobalParameter::getUInt(std::string const& moduleName, std::string const& parameterName)
    {
        QVariant value = m_parameter.value(checkKey(moduleName, parameterName));
        if (!value.canConvert(QMetaType::UInt))
            throw std::runtime_error("GlobalParameter: cannot get parameter as unsigned int module: "+moduleName+" parameter: "+parameterName);
        return value.toUInt();
    }

    double GlobalParameter::getDouble(std::string const& moduleName, std::string const& parameterName)
    {
        QVariant value = m_parameter.value(checkKey(moduleName, parameterName));
        if (!value.canConvert(QMetaType::Double))
            throw std::runtime_error("GlobalParameter: cannot get parameter as double - module: "+moduleName+" parameter: "+parameterName);
        return value.toDouble();
    }

    void GlobalParameter::parseXml(const tinyxml2::XMLElement* parentElement)
    {
        if (parentElement->FirstChildElement("GlobalParameter")==nullptr)
            return;
        const tinyxml2::XMLElement* xmlValue = parentElement->FirstChildElement("GlobalParameter")->FirstChildElement("parameterValue");
        while(xmlValue!=nullptr) {
            std::string module = xmlValue->Attribute("module");
            std::string parameter = xmlValue->Attribute("parameter");
            if (m_parameter.contains(key(module, parameter))) {
                QVariant value(QByteArray(xmlValue->GetText()));
                set(module, parameter, value);
            }
            // silently ignore the parameter if it does not exist, it is safe, the default value is used
            // but avoid creating ghost parameter
            xmlValue = xmlValue->NextSiblingElement("parameterValue");
        }
    }

    void GlobalParameter::serializeXml(tinyxml2::XMLElement* parentElement) const
    {
        tinyxml2::XMLElement* xmlParameter= parentElement->GetDocument()->NewElement("GlobalParameter");
        parentElement->InsertEndChild(xmlParameter);
        for (QString key : m_parameter.keys()) {
            tinyxml2::XMLElement* xmlValue = xmlParameter->GetDocument()->NewElement("parameterValue");
            QStringList moduleValue = key.split('_');
            xmlValue->SetAttribute("module", moduleValue.at(0).toLatin1().data());
            xmlValue->SetAttribute("parameter", moduleValue.at(1).toLatin1().data());
            xmlValue->SetText(m_parameter.value(key).toByteArray().constData());
            xmlParameter->InsertEndChild(xmlValue);
        }
    }

    QString GlobalParameter::key(std::string const& moduleName, std::string const& parameterName)
    {
        return QString::fromStdString(moduleName)+"_"+QString::fromStdString(parameterName);
    }

    QString GlobalParameter::checkKey(std::string const& moduleName, std::string const& parameterName)
    {
        QString k = key(moduleName, parameterName);
        if (!m_parameter.contains(k))
            throw std::runtime_error("GlobalParameter: unknown parameter module: "+moduleName+" parameter: "+parameterName);
        return k;
    }

    void GlobalParameter::init(std::string const& moduleName, std::string const& parameterName, QVariant value)
    {
        m_parameter.insert(key(moduleName, parameterName), value);
    }
    */
}

