#include "Info.h"

#include <QDebug>
#include <QTextStream>
#include <QFileInfo>
#include <QProcess>

#include "tinyxml/tinyxml2.h"

#include <common/Context.h>

namespace piper {

QTextStream& SUCCESS(QTextStream& out)
{
    return out << "<font color=\"green\">[SUCCESS]</font> ";
}

QTextStream& INFO(QTextStream& out)
{
    return out << "<font color=\"blue\">[INFO]</font> ";
}

QTextStream& FAILED(QTextStream& out)
{
    return out << "<font color=\"red\">[FAILED]</font> ";
}

QTextStream& endl(QTextStream& out)
{
    return out << "<br/>";
}

//QString endl()
//{
//    return "<br/>";
//}

Info::Info()
{
    connect(&Context::instance(), &Context::modelFileChanged, this, &Info::updateInfo);
    updateInfo();
}

QString Info::info() const
{
    return m_info;
}

void Info::updateInfo()
{
    m_info.clear();
    QTextStream out(&m_info, QIODevice::WriteOnly);
    if (Context::instance().modelFile().isEmpty()) {
        out << INFO << "No Model";
    }
    else {
        QFileInfo modelFileInfo(Context::instance().modelFile().toLocalFile());
        out << INFO << "Model: " << modelFileInfo.absoluteFilePath() << endl;

        // DTD validation
        QStringList args;
        args << "--noout";
        args << "--valid";
        args << modelFileInfo.fileName();
        QProcess xmllint;
        xmllint.setWorkingDirectory(modelFileInfo.absolutePath());
        xmllint.setProcessChannelMode(QProcess::MergedChannels);
        // xmllint --noout example_model.xml
        xmllint.start("xmllint", args);
        xmllint.waitForFinished();
        if (xmllint.exitStatus()==QProcess::NormalExit && xmllint.exitCode()==0) {
            out << SUCCESS << "Check model file validity" << "<br/>";
//            out << xmllint.readAllStandardOutput() << "<br/>";
        }
        else {
            out << FAILED << "Check model file validity" << "<br/>";
            out << xmllint.readAllStandardOutput() << "<br/>";
        }

        tinyxml2::XMLDocument model;
        model.LoadFile(modelFileInfo.absoluteFilePath().toStdString().c_str());
        if (model.Error()) {
            out << FAILED << "Load model file" << "<br/>";
            out << model.ErrorName() << "<br/>";
            out << model.GetErrorStr1() << "<br/>";
            out << model.GetErrorStr2() << "<br/>";
            emit infoChanged();
            return;
        }
        else {
            out << SUCCESS << "Load model file" << "<br/>";
        }

        // entities
        out << INFO << "Entities: " << "<br/>";
        tinyxml2::XMLElement* entity = model.FirstChildElement("piper")->FirstChildElement("entity");
        while(entity!=NULL) {
            out << entity->FirstChildElement("name")->GetText() << ", ";
            entity = entity->NextSiblingElement("entity");
        }
        out << "<br/>";

        // landmarks
        out << INFO << "Landmarks: " << "<br/>";
        tinyxml2::XMLElement* landmark = model.FirstChildElement("piper")->FirstChildElement("landmark");
        while(landmark!=NULL) {
            out << landmark->FirstChildElement("name")->GetText() << ", ";
            landmark = landmark->NextSiblingElement("landmark");
        }

    }
    emit infoChanged();
}

}
