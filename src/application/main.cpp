//#if defined(_MSC_VER) && defined(_DEBUG)
//#undef _DEBUG
//#include <Python.h>
//#define _DEBUG
//#define _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH
//#define _CRT_SECURE_INVALID_PARAMETER(expr)
//#else
#include <Python.h>
//#endif

#include <cstdio>

#include <QtDebug>
#include <QString>
#include <QApplication>
#include <QCommandLineParser>
#include <QtQml>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include <sofa/helper/Utils.h>
#include <sofa/helper/system/FileRepository.h>
#include <sofa/helper/system/PluginManager.h>
#include <sofa/helper/logging/MessageDispatcher.h>
#include <sofa/simulation/graph/init.h>
#include <sofa/simulation/graph/DAGSimulation.h>
#include <SofaComponentCommon/initComponentCommon.h>
#include <SofaComponentBase/initComponentBase.h>
#include <SofaComponentGeneral/initComponentGeneral.h>
#include <SofaComponentAdvanced/initComponentAdvanced.h>
#include <SofaComponentMisc/initComponentMisc.h>
#include <SofaPython/PythonEnvironment.h>
#include <SofaPiper/tools.h>
#include <sofa/gui/BaseGUI.h>


#include "version.h"

#include <common/logging.h>
#include <common/Context.h>
#include <common/helper.h>

#include <anatomyDB/query.h>

#include <module/check/Check.h>
#include <module/kriging/Kriging.h>
#include <module/scalingParameter/ScalingParameter.h>
#include <module/sofaDisplay/SofaDisplay.h>
#include <module/vtkDisplay/QVTKFramebufferObjectItem.h>
#include <module/vtkDisplay/VtkDisplay.h>
#include <module/meshOptimizing/meshOptimizing.h>
#include <module/iitd/iitd.h>
#include <module/iitd/FrameDisplay.h>
#include <module/iitd/EntityDisplay.h>
#include <module/iitd/LandmarksTable.h>
#include <module/bodyDimTargetGen/BodyDimTargetGen.h>
#include <module/iitd/ContourDisplay.h>
#include <module/ansurPersonalizing/ansurPersonalizing.h>
#include "EnvManager.h"
#include "QTargetLoader.h"
#include "pathHelper.h"

using namespace piper;

void applicationCleanUp()
{
    // Sofa cleanup
    sofa::simulation::setSimulation(nullptr);
    sofa::simulation::graph::cleanup();

    // remove tmp directory
    QDir(QString::fromStdString(piper::tempDirectoryPath())).removeRecursively();
}

int main(int argc, char *argv[])
{
    // TODO: this command disable the multithreaded render loop, currently we need this on Linux/OSX because our implementation of the sofa interface is not thread-safe
    qputenv("QSG_RENDER_LOOP", "basic");
    QGuiApplication::setAttribute(Qt::AA_ShareOpenGLContexts);

    QCoreApplication::setOrganizationName(QStringLiteral("Piper"));
    QCoreApplication::setOrganizationDomain(QStringLiteral("www.piper-project.eu/"));
    QCoreApplication::setApplicationName(QStringLiteral("Piper"));
    QCoreApplication::setApplicationVersion(QString("%1.%2").arg(PIPER_VERSION_MAJOR).arg(PIPER_VERSION_MINOR));

    QApplication app(argc, argv);
    QObject::connect(&app, &QCoreApplication::aboutToQuit, applicationCleanUp);

    // log initialization, until the gui is initialized, messages go to the console
    LoggingParameter::instance().addMessageHandler(piper::consoleMessageHandler);

    // command line arguments
    QCommandLineParser argumentParser;
    argumentParser.setApplicationDescription("Piper application");
    argumentParser.addHelpOption();
    argumentParser.addVersionOption();
    QCommandLineOption batchOption(QStringList() << "batch" << "b",
                                   QCoreApplication::translate("main", "Start in batch mode."));
    argumentParser.addOption(batchOption);
    argumentParser.addPositionalArgument("file", "Optionnal project file (.ppj) | In batch mode mandatory python script (.py).","[path]");
    QCommandLineOption verboseOption(QStringList() << "verbose" << "V",
                                     "Make the application more verbose");
    argumentParser.addOption(verboseOption);
    QCommandLineOption veryVerboseOption(QStringList() << "very_verbose" << "VV",
                                         "Make the application even more verbose");
    argumentParser.addOption(veryVerboseOption);
    QCommandLineOption logToFileOption(QStringList() << "log_to_file" << "l",
                                     "Write application log to file");
    argumentParser.addOption(logToFileOption);
    argumentParser.process(app);

    if (argumentParser.isSet(veryVerboseOption)) {
        LoggingParameter::instance().setVerboseLevel(LoggingParameter::VerboseLevel::VERY_VERBOSE);
        // TODO redirect sofa messages to the piper log
    }
    else if (argumentParser.isSet(verboseOption)) {
        LoggingParameter::instance().setVerboseLevel(LoggingParameter::VerboseLevel::VERBOSE);
        sofa::helper::logging::MessageDispatcher::clearHandlers();
    }
    else {
        sofa::helper::logging::MessageDispatcher::clearHandlers();
    }
    if (argumentParser.isSet(logToFileOption)) {
        LoggingParameter::instance().addMessageHandler(piper::logFileMessageHandler);
    }

    // anatomyDB initialization
    anatomydb::init();

    // python initialization
    Py_SetProgramName(argv[0]);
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

    if (argumentParser.isSet(batchOption)) {
        /*
         * batch mode
         */
        if (argumentParser.positionalArguments().size()!=1) {
            argumentParser.showHelp(-1);
        }

        // Sofa initialization
        sofa::simulation::graph::init();
        sofa::component::initComponentBase();
        sofa::component::initComponentCommon();
        sofa::component::initComponentGeneral();
        sofa::component::initComponentAdvanced();
        sofa::component::initComponentMisc();

        sofa::simulation::setSimulation(new sofa::simulation::graph::DAGSimulation());

        sofa::helper::system::PluginManager::getInstance().loadPlugin("SofaPython");
        sofa::helper::system::PluginManager::getInstance().init();

        pInfo() << INFO << "Piper " << PIPER_VERSION_MAJOR << "." << PIPER_VERSION_MINOR << " started";

        QString scriptFile = argumentParser.positionalArguments().first();
        // set current application directory to the path containing the script
        // this is what the user expects, in the script path to external files are given relative to the script location
        QDir::setCurrent(QFileInfo(scriptFile).absoluteDir().absolutePath());
        FILE *fp = fopen(scriptFile.toUtf8(), "r");
        int errorCode = PyRun_SimpleFileExFlags(fp, scriptFile.toUtf8(), true, nullptr);

        // Sofa cleanup
        sofa::simulation::setSimulation(nullptr);
        sofa::simulation::graph::cleanup();

        std::exit(errorCode);
    }
    else {
        /*
         * interactive mode
         */

        // sofa initialization
        sofaPiper::setProject(Context::instance().project());

        // load Sofa GUI plugin
#ifdef WIN32
        app.addLibraryPath(QString::fromStdString(sofa::helper::Utils::getSofaPathPrefix()+"/bin"));
#else
        app.addLibraryPath(QString::fromStdString(sofa::helper::Utils::getSofaPathPrefix()+"/lib"));
#endif
        QString pluginPath("SofaQtQuickGUI");
    #ifdef _DEBUG
        pluginPath.append("_d");
    #endif
        QPluginLoader pluginLoader(pluginPath);
        // first call to instance() initializes the plugin
        if(0 == pluginLoader.instance())
            qFatal("plugin %s has not been found: %s", pluginPath.toStdString().c_str(), pluginLoader.errorString().toStdString().c_str());
        sofa::helper::system::PluginManager::s_gui_postfix = "qtquickgui";

        QQmlApplicationEngine engine;
		bool htmlDocFound;
		//Get the html user doc file
		//ifstream ifile(QGuiApplication::applicationDirPath().toStdString() + "/../../userManual/html/index.html");
		ifstream ifile(QGuiApplication::applicationDirPath().toStdString() +"/../share/doc/piper/html/index.html");

		//If he exists, Set htmlDocFound to true, else set htmlDocFound to false
		if (ifile){
			htmlDocFound = true;
		}
		else{
			htmlDocFound = false;
		}
		//Set htmlDocFound as a context variable, give it a value and send it to main.qml
		engine.rootContext()->setContextProperty("htmlDocFound", htmlDocFound);
	    engine.addImportPath("qrc:/");

        // register modules
        qmlRegisterType<piper::QTargetLoader>("piper.QTargetLoader",1,0,"QTargetLoader");
        qmlRegisterType<piper::Check>("piper.Check",1,0,"Check");
        qmlRegisterType<piper::SofaDisplay>("piper.SofaDisplay",1,0,"SofaDisplay");
        qmlRegisterType<piper::scalingparameter::ScalingParameter>("piper.ScalingParameter",1,0,"ScalingParameter");
		qRegisterMetaType<piper::scalingparameter::TableParameterModel*>("TableParameterModel*");
        qmlRegisterType<piper::kriging::Kriging>("piper.Kriging",1,0,"Kriging");
        qmlRegisterType<piper::AnsurPersonalizing::AnsurPersonalizing>("piper.AnsurPersonalizing", 1, 0, "AnsurPersonalizing");

        qmlRegisterType<QVTKFrameBufferObjectItem>("VtkQuick", 1, 0, "VtkRenderWindow");
        qmlRegisterType<piper::VtkDisplay>("piper.VtkDisplay",1,0,"VtkDisplay");

        qmlRegisterType<piper::BodyDimTargetGen::BodyDimTargetGen>("piper.BodyDimTargetGen", 1, 0, "BodyDimTargetGen");
		qmlRegisterType<piper::iit::iitd>("piper.iitd",1,0,"Iitd");
		qmlRegisterType<piper::Webbed::FrameDisplay>("piper.Webbed",1,0,"Webbed");
        qmlRegisterType<piper::envmanager::EnvManager>("piper.EnvManager",1,0,"EnvManager");
		qRegisterMetaType<piper::envmanager::TableEnvModel*>("TableEnvModel*");
        qmlRegisterType<piper::meshoptimizing::MeshOptimizing>("piper.meshOptimizing", 1, 0, "MeshOptimizing");
        qRegisterMetaType<piper::meshoptimizing::TableQualityModel*>("TableQualityModel*");
        qRegisterMetaType<piper::meshoptimizing::TableQualityModelVTK*>("TableQualityModelVTK*");
        qRegisterMetaType<piper::meshoptimizing::TableQualityModelMES*>("TableQualityModelMES*");
		qRegisterMetaType<piper::meshoptimizing::TableQualityModelSurfSmooth*>("TableQualityModelSurfSmooth*");
		qRegisterMetaType<piper::VtkDisplay*>("VtkDisplay*");

		qRegisterMetaType<piper::Webbed::TableFrameDisplayModel*>("TableFrameDisplayModel*");
		qmlRegisterType<piper::Web::EntityDisplay>("piper.Web",1,0,"Web");
		qRegisterMetaType<piper::Web::TableEntityDisplayModel*>("TableEntityDisplayModel*");
		qmlRegisterType<piper::Contour::ContourDisplay>("piper.Contour",1,0,"Contour");
		qRegisterMetaType<piper::Contour::ContourDisplay*>("TableContourDisplayModel*");
		qmlRegisterType<piper::Contour::ContourPointsDisplay>("piper.ContourPoints", 1, 0, "ContourPoints");
		qRegisterMetaType<piper::Contour::ContourPointsDisplay*>("TableContourPointsDisplayModel*");
		qmlRegisterType<piper::iit::LandmarksTable>("piper.LandmarksTable", 1, 0, "LandmarksTable");
		qRegisterMetaType<piper::iit::LandmarksTable*>("TableLandmarkDisplayModel*");

		engine.rootContext()->setContextProperty("context", &Context::instance());
        engine.rootContext()->setContextProperty("moduleParameter", &Context::instance().project().moduleParameter().parameter());

        engine.load(QUrl(QStringLiteral("qrc:/qml/main.qml")));

        // once the gui is loaded, messages can be sent to the log panel
        LoggingParameter::instance().removeMessageHandler(piper::consoleMessageHandler);
        LoggingParameter::instance().addMessageHandler(piper::logPanelMessageHandler);
        pInfo() << INFO << "Piper " << PIPER_VERSION_MAJOR << "." << PIPER_VERSION_MINOR << " started";
        if (argumentParser.isSet(logToFileOption))
            pInfo() << INFO << "Logging to file " << LoggingParameter::instance().logFilePath();


        VtkDisplay::qmlEngine = &engine; // TODO find a better way to share the engine

        if (!argumentParser.positionalArguments().empty())
            Context::instance().openProject(QUrl::fromLocalFile(argumentParser.positionalArguments().first()));

        return app.exec();
    }
}
