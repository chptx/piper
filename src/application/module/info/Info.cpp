#include "Info.h"

#include <QDebug>
#include <QTextStream>
#include <QFileInfo>

#include <QProcess>

#include <common/Context.h>

namespace piper {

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
        out << "No Model";
    }
    else {
        QFileInfo modelFileInfo(Context::instance().modelFile().toLocalFile());
        out << "Model: " << modelFileInfo.absoluteFilePath() << "<br/>" << endl;

        QStringList args;
        args << "--noout";
        args << "--dtdvalid" << "model.dtd";
        args << modelFileInfo.fileName();
        QProcess xmllint;
        xmllint.setWorkingDirectory(modelFileInfo.absolutePath());
        xmllint.setProcessChannelMode(QProcess::MergedChannels);
        // xmllint --noout --dtdvalid model.dtd example_model.xml
        xmllint.start("xmllint", args);
        xmllint.waitForFinished();
        if (xmllint.exitStatus()==QProcess::NormalExit && xmllint.exitCode()==0) {
            out << "<font color=\"green\">[SUCCESS]</font> Check model file validity" << "<br/>" << endl;
            out << xmllint.readAllStandardOutput() << "<br/>" << endl;
        }
        else {
            out << "<font color=\"red\">[FAILED]</font> Check model file validity" << "<br/>" << endl;
            out << xmllint.readAllStandardOutput() << "<br/>" << endl;
        }
    }
    emit infoChanged();
}

}
