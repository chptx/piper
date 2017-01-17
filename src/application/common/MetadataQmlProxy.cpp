#include "MetadataQmlProxy.h"

#include "Context.h"

namespace piper {

MetadataQmlProxy::MetadataQmlProxy()
    : m_metadata(&Context::instance().project().model().metadata())
{
    QObject::connect(&Context::instance(), &Context::metadataChanged, this, &MetadataQmlProxy::metadataChanged);
}

QVariantList MetadataQmlProxy::gravity() const
{
    if (!m_metadata->isGravityDefined())
        return QVariantList();
    QVariantList g;
    for (std::size_t i = 0; i<3; ++i)
        g << m_metadata->gravity()[i];
    return g;
}

void MetadataQmlProxy::setGravity(QVariantList const& g)
{
    if (g.size() !=3)
        return;
    hbm::Coord _g;
    for (std::size_t i = 0; i<3; ++i)
        _g[i] = g[i].toDouble();
    m_metadata->setGravity(_g);
}

}
