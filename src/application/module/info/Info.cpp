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
        out << "Model: " << modelFileInfo.absoluteFilePath() << endl;

        QStringList args;
        args << "--noout";
        args << "--dtdvalid" << "model.dtd";
        args << modelFileInfo.fileName();
        QProcess xmllint;
        xmllint.setWorkingDirectory(modelFileInfo.absolutePath());
        xmllint.setProcessChannelMode(QProcess::MergedChannels);
        xmllint.start("xmllint", args);
        // xmllint --noout --dtdvalid model.dtd example_model.xml
        xmllint.waitForFinished();
        if (xmllint.exitStatus()==QProcess::NormalExit && xmllint.exitCode()==0) {
            out << "[SUCCESS] Check model file validity" << endl;
            out << xmllint.readAllStandardOutput() << endl;
        }
        else {
            out << "[FAILED] Check model file validity" << endl;
            out << xmllint.readAllStandardOutput() << endl;
        }
    }
    emit infoChanged();
}

}
