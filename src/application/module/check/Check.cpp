#include "Check.h"

#include <QDebug>
#include <QTextStream>
#include <QFileInfo>
#include <QProcess>
#include <QCoreApplication>

#include <tinyxml/tinyxml2.h>

#include "common/Context.h"

namespace piper {

using namespace hbm;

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

Check::Check()
{
    connect(&Context::instance(), &Context::modelFileChanged, this, &Check::check);
    check();
}

QString Check::info() const
{
    return m_info;
}

void Check::check()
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
        QString xmlCheck="xmllint";
        QStringList args;
        args << "--noout";
        args << "--valid";
        args << "--dtdvalid" << QCoreApplication::applicationDirPath() + "/piper.dtd";
        args << modelFileInfo.fileName();
        QProcess xmllint;
        xmllint.setWorkingDirectory(modelFileInfo.absolutePath());
        xmllint.setProcessChannelMode(QProcess::MergedChannels);
        // xmllint --noout example_model.xml
        xmllint.start(xmlCheck, args);
        if (!xmllint.waitForStarted()) {
            out << FAILED << "Unable to run model file checker : " << xmlCheck << endl;
        }
        else {
            xmllint.waitForFinished();
            if (xmllint.exitStatus()==QProcess::NormalExit && xmllint.exitCode()==0) {
                out << SUCCESS << "Check model file validity" << endl;
    //            out << xmllint.readAllStandardOutput() << endl;
            }
            else {
                out << FAILED << "Check model file validity" << endl;
                out << xmllint.readAllStandardOutput() << endl;
            }
        }

        tinyxml2::XMLDocument model;
        model.LoadFile(modelFileInfo.absoluteFilePath().toStdString().c_str());
        if (model.Error()) {
            out << FAILED << "Load model file" << endl;
            out << model.ErrorName() << endl;
            out << model.GetErrorStr1() << endl;
            out << model.GetErrorStr2() << endl;
            emit infoChanged();
            return;
        }
        else {
            out << SUCCESS << "Load model file" << endl;
        }

        QFileInfo source(QString::fromStdString(Context::instance().model().metadata().sourcePath()));
        if (source.exists()) {
            std::string format = hbm::FE_FORMAT_str[size_t(Context::instance().model().metadata().sourceFormat())];
            out << SUCCESS << "Source model [" << QString::fromStdString(format) << "]: " << source.filePath() << endl;
        }
        else
            out << FAILED <<  "Source model: " << source.filePath() << " does not exist" << endl;

        // entities
        out << INFO << "Entities: ";
        Metadata::EntityCont const& entities = Context::instance().model().metadata().entities();
        for(Metadata::EntityCont::const_iterator it = entities.begin() ; it != entities.end() ; ++it) {
            out << QString::fromStdString(it->second.name()) << ", ";
        }
        out << endl;

        // landmarks
        out << INFO << "Landmarks: ";

        Metadata::LandmarkCont const& landmarks = Context::instance().model().metadata().landmarks();
        for(Metadata::LandmarkCont::const_iterator it = landmarks.begin() ; it != landmarks.end() ; ++it) {
            out << QString::fromStdString(it->second.name()) << ", ";
        }
        // TODO: check landmarks: sphere 3+nodeId / nodeId exists

    }
    emit infoChanged();
}

}
