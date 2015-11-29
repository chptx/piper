#include <Python.h>

#include <QString>
#include <QApplication>
#include <QCommandLineParser>
#include <QtQml>
#include <QQmlApplicationEngine>
#include <QQmlContext>


#include <sofa/helper/system/FileRepository.h>
#include <sofa/helper/system/PluginManager.h>
#include <sofa/include/applications/plugins/SofaPython/PythonEnvironment.h>
#include <sofa/gui/BaseGUI.h>
//#include <SofaQtQuickGUI/Tools.h>

#include "version.h"

#include <common/message.h>
#include <common/Context.h>
#include <common/BatchEngine.h>

#include <module/check/Check.h>
#include <module/kriging/Kriging.h>
#include <module/scalingParameter/ScalingParameter.h>
#include <module/sofaDisplay/SofaDisplay.h>
#include <module/iitd/iitd.h>
#include <module/iitd/FrameDisplay.h>
#include <module/iitd/EntityDisplay.h>
#include <module/iitd/ContourDisplay.h>
#include "pathHelper.h"

using namespace piper;

int main(int argc, char *argv[])
{
    // TODO: this command disable the multithreaded render loop, currently we need this on Linux/OSX because our implementation of the sofa interface is not thread-safe
    qputenv("QML_BAD_GUI_RENDER_LOOP", "1");

    QCoreApplication::setOrganizationName(QStringLiteral("Piper"));
    QCoreApplication::setOrganizationDomain(QStringLiteral("www.piper-project.eu/"));
    QCoreApplication::setApplicationName(QStringLiteral("Piper"));
    QCoreApplication::setApplicationVersion(QString("%1.%2").arg(PIPER_VERSION_MAJOR).arg(PIPER_VERSION_MINOR));

    QApplication app(argc, argv);
    app.addLibraryPath(QCoreApplication::applicationDirPath() + "/../lib/");

    // python initialization //ThomasD : why?
    Py_SetProgramName(argv[0]);
    Py_Initialize();
    // add piper package path
    QString pythonInit =
            "import sys\n"
            "sys.path.append('" + QCoreApplication::applicationDirPath() + "/../lib/python/dist-packages')\n"
            "import locale\n"
            "locale.setlocale(locale.LC_ALL, 'C')\n"
            "print 'Python initialised'";

    PyRun_SimpleString(pythonInit.toUtf8());

    QCommandLineParser argumentParser;
    argumentParser.setApplicationDescription("Piper application");
    argumentParser.addHelpOption();
    argumentParser.addVersionOption();
    QCommandLineOption batchOption(QStringList() << "batch",
                                   QCoreApplication::translate("main", "Start in batch mode"),
                                   QCoreApplication::translate("main", "script"));
    argumentParser.addOption(batchOption);

    argumentParser.process(app);

    if (argumentParser.isSet(batchOption)) {
        // batch mode

        // TODO: take care of log in batch mode
        // execute the script
        BatchEngine::instance().run(argumentParser.value(batchOption));
		return app.exec();
    }
    else {
        // interactive mode

        // plugin initialization
#ifdef WIN32
        QString pluginPath("SofaQtQuickGUI_");
        pluginPath.append(SOFA_VERSION_NUM);
        pluginPath.append(SOFA_BUILD_SUFFIX);
        QPluginLoader pluginLoader(pluginPath);
#else
       	QString pluginPath("SofaQtQuickGUI");
        pluginPath.append(SOFA_BUILD_SUFFIX);
        QPluginLoader pluginLoader(pluginPath);
#endif

        // first call to instance() initialize the plugin
        if(0 == pluginLoader.instance())
            qCritical() << "SofaQtQuickGUI plugin has not been found! "<<pluginLoader.errorString();

#ifdef WIN32
        const std::string pluginDir = "./";
        const std::string pythonDir = "../lib/python/dist-packages/sofa/";
#else
        const std::string pluginDir = "../lib";
        const std::string pythonDir = "../lib/python/dist-packages/sofa/";
#endif
        sofa::simulation::PythonEnvironment::addPythonModulePathsForPlugins(QCoreApplication::applicationDirPath().toStdString() + "/" + pythonDir+"/applications/plugins");
        sofa::simulation::PythonEnvironment::addPythonModulePathsForPlugins(QCoreApplication::applicationDirPath().toStdString() + "/" + pythonDir+"/applications-dev/plugins");
        sofa::simulation::PythonEnvironment::addPythonModulePath(QCoreApplication::applicationDirPath().toStdString() + "/" + pythonDir+"../piper");
        sofa::simulation::PythonEnvironment::addPythonModulePath(QCoreApplication::applicationDirPath().toStdString() + "/" + pluginDir);

        sofa::helper::system::PluginRepository.addFirstPath(QCoreApplication::applicationDirPath().toStdString() + "/" + pluginDir);
        sofa::helper::system::PluginRepository.addFirstPath(QCoreApplication::applicationDirPath().toStdString() + "/" + pythonDir);

        sofa::helper::system::PluginRepository.addFirstPath(QCoreApplication::applicationDirPath().toStdString()); // really necessary ?
        sofa::helper::system::DataRepository.addFirstPath(QCoreApplication::applicationDirPath().toStdString());

        sofa::helper::system::PluginManager::s_gui_postfix = "qtquickgui";

        QQmlApplicationEngine engine;
        engine.addImportPath("qrc:/");
//        engine.addImportPath(QCoreApplication::applicationDirPath() + "/../lib/sofa/qml");

        // register modules
        qmlRegisterType<piper::Check>("piper.Check",1,0,"Check");
        qmlRegisterType<piper::SofaDisplay>("piper.SofaDisplay",1,0,"SofaDisplay");
        qmlRegisterType<piper::scalingparameter::ScalingParameter>("piper.ScalingParameter",1,0,"ScalingParameter");
		qRegisterMetaType<piper::scalingparameter::TableParameterModel*>("TableParameterModel*");
        qmlRegisterType<piper::kriging::Kriging>("piper.Kriging",1,0,"Kriging");
		qmlRegisterType<piper::iit::iitd>("piper.iitd",1,0,"Iitd");
		qmlRegisterType<piper::Webbed::FrameDisplay>("piper.Webbed",1,0,"Webbed");
		qRegisterMetaType<piper::Webbed::TableFrameDisplayModel*>("TableFrameDisplayModel*");
		qmlRegisterType<piper::Web::EntityDisplay>("piper.Web",1,0,"Web");
		qRegisterMetaType<piper::Web::TableEntityDisplayModel*>("TableEntityDisplayModel*");
		qmlRegisterType<piper::Contour::ContourDisplay>("piper.Contour",1,0,"Contour");
		qRegisterMetaType<piper::Contour::ContourDisplay*>("TableContourDisplayModel*");
		qmlRegisterType<piper::Contour::ContourPointsDisplay>("piper.ContourPoints", 1, 0, "ContourPoints");
		qRegisterMetaType<piper::Contour::ContourPointsDisplay*>("TableContourPointsDisplayModel*");

		engine.rootContext()->setContextProperty("context", &Context::instance());

        Context::log() << INFO << "Piper " << PIPER_VERSION_MAJOR << "." << PIPER_VERSION_MINOR << " started" << lendl;

        engine.load(QUrl(QStringLiteral("qrc:/qml/main.qml")));

        return app.exec();
    }
}
