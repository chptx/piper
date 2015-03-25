#include "Check.h"

#include <QDebug>
#include <QString>
#include <QTextStream>
#include <QFileInfo>
#include <QProcess>
#include <QCoreApplication>

#include <tinyxml/tinyxml2.h>

#include "common/message.h"
#include "common/Context.h"
#include "common/XMLValidationProcess.h"

namespace piper {

using namespace hbm;

Check::Check()
{
    connect(&Context::instance(), &Context::modelFileChanged, this, &Check::check);
    connect(&Context::instance(), &Context::modelChanged, this, &Check::check);
    check();
}

QString Check::info() const
{
    return m_info;
}

void Check::check()
{
    Context::log() << START << QStringLiteral("Checking model...") << lendl;
    m_info.clear();
    QTextStream out(&m_info, QIODevice::WriteOnly);
    if (Context::instance().modelFile().isEmpty()) {
        out << INFO << "No model file" << endl;
    }
    else {
        QFileInfo modelFileInfo(Context::instance().modelFile().toLocalFile());
        out << INFO << "Model: " << modelFileInfo.absoluteFilePath() << endl;

        // DTD validation
        XMLValidationProcess xmllint(modelFileInfo.absoluteFilePath());
        xmllint.setProcessChannelMode(QProcess::MergedChannels);

        if (!xmllint.canBeStarted()) {
            out << FAILEDMSG << "Unable to run model file checker : " << xmllint.validationProgram() << endl;
            emit infoChanged();
            Context::log() << FAILEDMSG << QStringLiteral("Model not checked") << lendl;
            return;
        }
        else {
            if (xmllint.isValid()) {
                out << SUCCESS << "Check model file validity" << endl;
    //            out << xmllint.readAllStandardOutput() << endl;
            }
            else {
                out << FAILEDMSG << "Check model file validity" << endl;
                out << xmllint.readAllStandardOutput() << endl;
                emit infoChanged();
                Context::log() << DONE << QStringLiteral("Model checked") << lendl;
                return;
            }
        }

        tinyxml2::XMLDocument model;
        model.LoadFile(modelFileInfo.absoluteFilePath().toStdString().c_str());
        if (model.Error()) {
            out << FAILEDMSG << "Load model file" << endl;
           if(model.ErrorName()) out << model.ErrorName() << endl;
            if(model.GetErrorStr1()) out << model.GetErrorStr1() << endl;
            if(model.GetErrorStr2()) out << model.GetErrorStr2() << endl;
            emit infoChanged();
            Context::log() << DONE << QStringLiteral("Model checked") << lendl;
            return;
        }
        else {
            out << SUCCESS << "Load model file" << endl;
        }
    }
    if (!Context::instance().model().empty()) {
        QFileInfo source(QString::fromStdString(Context::instance().model().metadata().sourcePath()));
        if (source.exists()) {
            std::string format = hbm::FE_FORMAT_str[size_t(Context::instance().model().metadata().sourceFormat())];
            out << SUCCESS << "Source model [" << QString::fromStdString(format) << "]: " << source.filePath() << endl;
        }
        else
            out << FAILEDMSG <<  "Source model: " << source.filePath() << " does not exist" << endl;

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
        out << endl;

        // Control points
        out << INFO << "ControlPoints: ";

        Metadata::InteractionControlPointCont const& ctrlPts = Context::instance().model().metadata().interactionControlPoints();
        for(auto it = ctrlPts.begin() ; it != ctrlPts.end() ; ++it) {
            out << "[id : "<<*it->second.getContrPtId().begin() <<", "<< QString(it->second.getControlPointRoleStr().c_str())  << ", "<<it->second.getPoint3dCont().size()<<" points, "<<it->second.getWeight().size()<<" weights], ";
        }
        // TODO: check landmarks: sphere 3+nodeId / nodeId exists
        out << endl;

        // FE model
        out << INFO << "FE model: " << endl;
        FEModel const& fem = Context::instance().model().fem(); //shortcut
        out << "Nb nodes: " << fem.getNbNode()
            << " | elements1D: " << fem.getNbElement1D()
            << " | elements2D: " << fem.getNbElement2D()
            << " | elements3D: " << fem.getNbElement3D()
            << " |" << endl;
        out << "Nb groups of  nodes: " << fem.getNbGroupNode()
            << " | elements1D: " << fem.getNbGroupElements1D()
            << " | elements2D: " << fem.getNbGroupElements2D()
            << " | elements3D: " << fem.getNbGroupElements3D()
            << " | groups: " << fem.getNbGroupGroups()
            << " |" << endl;

    }
    else
        out << INFO << "No model" << endl;

    emit infoChanged();
    Context::log() << DONE << QStringLiteral("Model checked") << lendl;
}

}
