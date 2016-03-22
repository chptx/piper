#include "anatomyDB/computeFrameISB.h"

#include "anatomyDB/FrameFactory.h"

namespace anatomydb {
namespace isb {

void _Pelvis_Hip(Frame &frame, Vector3 const& HJC, Vector3 const& r_ASIS, Vector3 const& l_ASIS, Vector3 const& r_PSIS, Vector3 const& l_PSIS)
{
    Vector3 m_PSIS = (r_PSIS+l_PSIS)*0.5;
    frame.linear().col(2) =r_ASIS-l_ASIS; frame.linear().col(2).normalize();
    frame.linear().col(1)=(r_ASIS-m_PSIS).cross(l_ASIS-m_PSIS); frame.linear().col(1).normalize();

//    Vector3 u=v.cross(w);
    frame.linear().col(0) = frame.linear().col(1).cross(frame.linear().col(2));
    frame.translation()=HJC;
}

void Pelvis_Right_hip(Frame &frame)
{
    FrameFactory & ff = FrameFactory::instance();
//    _Pelvis_Hip(frame,
//                ff.landmark(),
//                );
}

void Pelvis_Left_hip(Frame &frame)
{
    FrameFactory & ff = FrameFactory::instance();
}

REGISTER_FRAME(Pelvis_Right_hip);
REGISTER_FRAME(Pelvis_Left_hip);

}
}

