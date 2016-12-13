#include "Python.h"

#include "init.h"

#include <QString>
#include <QDir>
#include <QCoreApplication>

#pragma warning(push, 0)
#include <sofa/helper/Utils.h>
#include <sofa/helper/system/FileRepository.h>
#include <SofaSimulationGraph/init.h>
#include <SofaSimulationGraph/DAGSimulation.h>
#include <SofaComponentCommon/initComponentCommon.h>
#include <SofaComponentBase/initComponentBase.h>
#include <SofaComponentGeneral/initComponentGeneral.h>
#include <SofaComponentAdvanced/initComponentAdvanced.h>
#include <SofaComponentMisc/initComponentMisc.h>
#include <sofa/helper/system/PluginManager.h>
#pragma warning(pop)

#include <anatomyDB/query.h>

#include "helper.h"
#include "logging.h"
#include "OctaveProcess.h"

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
    sofa::helper::system::DataRepository.addFirstPath(sofa::helper::Utils::getSofaPathPrefix()+"/share/sofa");

    // Octave
    OctaveProcess op;
    if (!op.canBeStarted())
        pWarning() << "Octave cannot be started, some functionnalities are disabled - octave command: " << op.program();
    else {
        pDebug() << "Octave executable: " << op.program();
        pDebug() << "Octave version: " << op.version();
    }
}

void cleanup()
{
    pDebug() << "Cleaning up Piper...";
    // Sofa cleanup
    sofa::simulation::graph::cleanup();

    // Python
    Py_Finalize();

    // remove tmp directory
    QDir(QString::fromStdString(piper::tempDirectoryPath())).removeRecursively();
}

void sofaInit()
{
	sofa::simulation::graph::init();
	sofa::component::initComponentBase();
	sofa::component::initComponentCommon();
	sofa::component::initComponentGeneral();
	sofa::component::initComponentAdvanced();
	sofa::component::initComponentMisc();

	sofa::simulation::setSimulation(new sofa::simulation::graph::DAGSimulation());

	sofa::helper::system::PluginManager::getInstance().loadPlugin("SofaPython");
	sofa::helper::system::PluginManager::getInstance().init();
}

}
