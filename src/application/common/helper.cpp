#include "helper.h"

#include <boost/filesystem.hpp>

#include <QCoreApplication>
#include <QString>

#include "logging.h"

namespace piper {

std::string tempDirectoryPath(std::string const& module, bool doCreateNotExisting)
{
    boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
    tmp /= "piper-"+QString::number(QCoreApplication::applicationPid()).toStdString();
    if (!module.empty())
        tmp /= module;
    if (doCreateNotExisting && !boost::filesystem::exists(tmp))
        if (!boost::filesystem::create_directories(tmp))
            pCritical() << "Temporary path could not be created: " << tmp.string();
    return tmp.string();
}

QString octaveScriptDirectoryPath()
{
    return QCoreApplication::applicationDirPath()+"/../share/octave";
}

QString qtHelpFilePath()
{
    return QCoreApplication::applicationDirPath()+"/../share/doc/piper.qhc";
}

}
