#include "helper.h"

#include <boost/filesystem.hpp>

#include <QCoreApplication>
#include <QString>

namespace piper {

std::string tempDirectoryPath(std::string const& module)
{
    boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
    tmp /= "piper-"+QString::number(QCoreApplication::applicationPid()).toStdString();
    if (!module.empty())
        tmp /= module;
    return tmp.string();
}

}
