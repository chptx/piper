#include "anatomyDB/types.h"
#include "anatomyDB/FrameFactory.h"

namespace anatomydb {

void _Pelvis_Hip(Frame &frame, Vector3 const& HJC, Vector3 const& r_ASIS, Vector3 const& l_ASIS, Vector3 const& r_PSIS, Vector3 const& l_PSIS)
{
    frame.translation()=HJC;

    Vector3 m_PSIS = (r_PSIS+l_PSIS)*0.5;
    // w
    frame.linear().col(2) =r_ASIS-l_ASIS; frame.linear().col(2).normalize();
    // v
    frame.linear().col(1)=(r_ASIS-m_PSIS).cross(l_ASIS-m_PSIS); frame.linear().col(1).normalize();
    // u
    frame.linear().col(0) = frame.linear().col(1).cross(frame.linear().col(2));

    frame.linear().transpose();
}

REGISTER_FRAME(Pelvis_Right_hip, [](Frame& frame, LandmarkCont const& landmark){ _Pelvis_Hip(frame, landmark.get("Right_acetabular_center"), landmark.get("RASIS"), landmark.get("LASIS"), landmark.get("RPSIS"), landmark.get("LPSIS")); });
REGISTER_FRAME(Pelvis_Left_hip, [](Frame& frame, LandmarkCont const& landmark){ _Pelvis_Hip(frame, landmark.get("Left_acetabular_center"), landmark.get("RASIS"), landmark.get("LASIS"), landmark.get("RPSIS"), landmark.get("LPSIS")); });

}
