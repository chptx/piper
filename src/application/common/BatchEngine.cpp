#include "BatchEngine.h"

#include <cstdio>

#include <Python.h>

namespace piper {

BatchEngine& BatchEngine::instance() {
    static BatchEngine engine;
    return engine;
}

BatchEngine::BatchEngine()
{
    connect(&m_batchFutureWatcher, SIGNAL(finished()), SLOT(end()));
    // python initialization
//    Py_SetProgramName(argv[0]);
    Py_Initialize();
    // add piper package path
    QString pythonInit =
            "import sys\n"
            "sys.path.append('" +       QCoreApplication::applicationDirPath() + "/../lib/python/dist-packages')\n"
            "print 'Python initialised'"
            ;
    PyRun_SimpleString(pythonInit.toUtf8());
}

void BatchEngine::run(QString script)
{
    qDebug() << "BatchEngine::run: " << script;
    m_batchFutureWatcher.setFuture( QtConcurrent::run(this, &BatchEngine::pyRun, script) );
}

void BatchEngine::pyRun(QString script)
{
    FILE *fp = fopen(script.toUtf8(), "r");
    PyRun_SimpleFile(fp, script.toUtf8());
}

void BatchEngine::end()
{
    qDebug() << "BatchEngine::end()";
    Py_Finalize();
    QCoreApplication::exit();
}

}
