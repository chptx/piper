#include "Python.h"

#include "init.h"

#include <QString>
#include <QDir>
#include <QCoreApplication>

#include <sofa/helper/Utils.h>
#include <sofa/simulation/graph/init.h>
#include <sofa/simulation/graph/DAGSimulation.h>
#include <sofa/helper/system/FileRepository.h>

#include <anatomyDB/query.h>

#include "helper.h"
#include "logging.h"

namespace piper {

void init()
{
    // log initialization, by default messages go to the console
    LoggingParameter::instance().addMessageHandler(piper::consoleMessageHandler);

    // create this piper instance temporary path
    tempDirectoryPath("", true);
    pDebug() << "Temporary directory: " << tempDirectoryPath();

    // anatomyDB initialization
    anatomydb::init();

    // python initialization
    Py_Initialize();
    // add piper package path
    QString pythonInit =
            "import sys\n"
            "sys.path.append('" + QCoreApplication::applicationDirPath() + "/../lib/python2.7/site-packages')\n"
            "import locale\n"
            "locale.setlocale(locale.LC_ALL, 'C')\n";
    PyRun_SimpleString(pythonInit.toUtf8());
    pDebug() << "Python initialised";

    // Sofa ressources configuration
    pDebug() << "Sofa prefix: " << sofa::helper::Utils::getSofaPathPrefix();
#ifdef WIN32
        sofa::helper::system::PluginRepository.addFirstPath(sofa::helper::Utils::getSofaPathPrefix()+"/bin"); // plugins distributed with sofa
        sofa::helper::system::PluginRepository.addFirstPath(QCoreApplication::applicationDirPath().toStdString()); // SofaPiper plugin compiled with piper
#else
    sofa::helper::system::PluginRepository.addFirstPath(sofa::helper::Utils::getSofaPathPrefix()+"/lib"); // plugins distributed with sofa
    sofa::helper::system::PluginRepository.addFirstPath(QCoreApplication::applicationDirPath().toStdString()+"/../lib"); // SofaPiper plugin compiled with piper
#endif
    sofa::helper::system::DataRepository.addFirstPath(QCoreApplication::applicationDirPath().toStdString());
}

void cleanup()
{
    pDebug() << "Cleaning up Piper...";
    // Sofa cleanup
    sofa::simulation::setSimulation(nullptr);
    sofa::simulation::graph::cleanup();

    // remove tmp directory
    QDir(QString::fromStdString(piper::tempDirectoryPath())).removeRecursively();
}

}
