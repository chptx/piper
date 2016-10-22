 
#include "PiperExporter.inl"
#pragma warning(push, 0)
#include <sofa/core/ObjectFactory.h>
#include <sofa/defaulttype/VecTypes.h>
#pragma warning(pop)

namespace sofa {
namespace component {
namespace misc {

using namespace sofa::defaulttype;

SOFA_DECL_CLASS(PiperExporter)

int PiperExporterClass = core::RegisterObject("Export nodes position to the Piper model")
#ifndef SOFA_FLOAT
        .add< PiperExporter<Vec3dTypes> >(true)
#endif
        .add< PiperExporter<Vec3fTypes> >()
        ;
#ifndef SOFA_FLOAT
template class SOFA_SofaPiper_API PiperExporter<Vec3dTypes>;
#endif
template class SOFA_SofaPiper_API PiperExporter<Vec3fTypes>;

} // namespace misc
} // namespace component
} // namespace sofa
