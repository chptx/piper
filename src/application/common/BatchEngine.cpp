//#if defined(_MSC_VER) && defined(_DEBUG)
//#undef _DEBUG
//#include <Python.h>
//#define _DEBUG
//#define _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH
//#define _CRT_SECURE_INVALID_PARAMETER(expr)
//#else
#include <Python.h>
//#endif

#include "BatchEngine.h"

#include <cstdio>

namespace piper {

BatchEngine& BatchEngine::instance() {
    static BatchEngine engine;
    return engine;
}

BatchEngine::BatchEngine()
    : m_isBatchMode(false)
{
//    connect(&m_batchFutureWatcher, SIGNAL(finished()), SLOT(end()));
}

void BatchEngine::run(QString script)
{
    m_isBatchMode=true;
    m_batchFutureWatcher.setFuture( QtConcurrent::run(this, &BatchEngine::pyRun, script) );
}

void BatchEngine::pyRun(QString script)
{
    FILE *fp = fopen(script.toUtf8(), "r");
    PyRun_SimpleFile(fp, script.toUtf8());
}

void BatchEngine::end()
{
    QCoreApplication::exit();
}

}
