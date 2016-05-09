#include "init.h"

#include <QString>
#include <QDir>

#include <sofa/simulation/graph/init.h>
#include <sofa/simulation/graph/DAGSimulation.h>

#include "helper.h"

namespace piper {

void init()
{

}

void cleanup()
{
    // Sofa cleanup
    sofa::simulation::setSimulation(nullptr);
    sofa::simulation::graph::cleanup();

    // remove tmp directory
    QDir(QString::fromStdString(piper::tempDirectoryPath())).removeRecursively();
}

}
