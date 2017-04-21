#include <Python.h>

#include "PythonScript.h"

#include <exception>
#include <iostream>
#include <functional>

#include <QFileInfo>

#include "Context.h"
#include "logging.h"
#include "helper.h"

namespace piper {

PythonScript::PythonScript()
    : m_success(false)
{ }

QUrl PythonScript::pathUrl() const
{
    return QUrl::fromLocalFile(m_scriptPath);
}

void PythonScript::setPathUrl(QUrl scriptPath)
{
    setPath(scriptPath.toLocalFile());
    m_args.clear();
}

QString PythonScript::description() const
{
    QFile file(m_scriptPath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return "";
    QString description;
    QString line;
    if (!file.atEnd())
        line = file.readLine().trimmed();
    while (line.size() > 0 && line.startsWith('#')) {
        description.append(line.midRef(1));
        description.append("\n");
        if (file.atEnd()) break;
        line = file.readLine().trimmed();
    }
    return description;
}

void PythonScript::run(QString scriptPath, QStringList args)
{
    setPath(scriptPath); m_args = args;
    run();
}

void PythonScript::runAsynchronous()
{
    void(*runScriptWrapper)(piper::PythonScript*, void (PythonScript::*)())
        = &piper::wrapClassMethodCall<piper::PythonScript, void (PythonScript::*)()>;

    Context::instance().performAsynchronousOperation(
        std::bind(runScriptWrapper, this, static_cast<void (PythonScript::*)()>(&PythonScript::run)),
        false, false, false, false, false);
}

void PythonScript::run()
{
    if (!QFileInfo::exists(m_scriptPath)) {
        m_success = false;
        throw std::runtime_error("PythonScript: file not found: "+m_scriptPath.toStdString());
    }
    
    pInfo() << START << "running script at " << m_scriptPath << " - arguments (" << m_args.size() <<  "): " << m_args;
    m_success = (0 == piper::runPythonScript(m_scriptPath, m_args));

    if (!m_success)
        throw std::runtime_error("PythonScript: error in script: "+m_scriptPath.toStdString());
    pInfo() << DONE;
}

}
