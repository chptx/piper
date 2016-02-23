#include "helper.h"

#include <boost/filesystem.hpp>

#include <QCoreApplication>
#include <QString>

namespace piper {

std::string tempDirectoryPath()
{
    return (boost::filesystem::temp_directory_path() /
            ("piper-"+QString::number(QCoreApplication::applicationPid()).toStdString())).string();
}

}
