#include "anatomyDB/types.h"
#include "anatomyDB/FrameFactory.h"

namespace anatomydb {

//compute vertebra coordinate system (not based on ISB)
//landmarks: Posterior/Anterior Lower/Upper Plate
//U_ upper vertebra
void _LowerVertebra(Frame &frame, Vector3 const& PUP, Vector3 const& AUP, Vector3 const& U_PLP, Vector3 const& U_ALP)
{
    frame.translation() = (PUP+AUP+U_PLP+U_ALP)*0.25;
    // u
    frame.linear().col(0) = AUP-PUP; frame.linear().col(0).normalize();
    // v
    frame.linear().col(1) = U_PLP-PUP; frame.linear().col(1).normalize();
    // w
    frame.linear().col(2) = frame.linear().col(0).cross(frame.linear().col(1));

    frame.linear().transpose();
}

//compute vertebra coordinate system (not based on ISB)
//landmarks: Posterior/Anterior Lower/Upper Plate
//L_ lower vertebra
void _UpperVertebra(Frame &frame, Vector3 const& PLP, Vector3 const& ALP, Vector3 const& L_PUP, Vector3 const& L_AUP)
{
    frame.translation() = (L_PUP+L_AUP+PLP+ALP)*0.25;
    // u
    frame.linear().col(0) = ALP-PLP; frame.linear().col(0).normalize();
    // v
    frame.linear().col(1) = PLP-L_PUP; frame.linear().col(1).normalize();
    // w
    frame.linear().col(2) = frame.linear().col(0).cross(frame.linear().col(1));

    frame.linear().transpose();
}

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

void _Femur_Knee(Frame& frame, Vector3 const& HJC, Vector3 const& FE_L, Vector3 const& FE_M, Side side)
{
    Vector3 MFE = (FE_L+FE_M)*0.5;
    frame.translation()=MFE;
    // v
    frame.linear().col(1)=HJC-MFE; frame.linear().col(1).normalize();
    // u
    frame.linear().col(0) = (HJC-FE_L).cross(HJC-FE_M); frame.linear().col(0).normalize();
    if (side!=Side::RIGHT)
        frame.linear().col(0)*=-1;
    // w
    frame.linear().col(2) = frame.linear().col(0).cross(frame.linear().col(1));

    frame.linear().transpose();
}

//REGISTER_FRAME(Left_femur_Hip, [](Frame& frame, LandmarkCont const& landmark){ _Femur_Knee(frame, landmark.get("Left_acetabular_center"), landmark.get("FE_L"), landmark.get("FE_M"), Side::LEFT); });
//REGISTER_FRAME(Right_femur_Hip, [](Frame& frame, LandmarkCont const& landmark){ _Femur_Knee(frame, landmark.get("Right_acetabular_center"), landmark.get("FE_L"), landmark.get("FE_M"), Side::RIGHT); });


void _Femur_Hip(Frame& frame, Vector3 const& HJC, Vector3 const& FE_L, Vector3 const& FE_M, Side side)
{
    _Femur_Knee(frame, HJC, FE_L,FE_M,side);
    frame.translation()=HJC;
}

REGISTER_FRAME(Left_femur_Hip, [](Frame& frame, LandmarkCont const& landmark){ _Femur_Knee(frame, landmark.get("Left_acetabular_center"), landmark.get("lateral_femoral_epicondyles_L"), landmark.get("medial_femoral_epicondyles_L"), Side::LEFT); });
REGISTER_FRAME(Right_femur_Hip, [](Frame& frame, LandmarkCont const& landmark){ _Femur_Knee(frame, landmark.get("Left_acetabular_center"), landmark.get("lateral_femoral_epicondyles_R"), landmark.get("medial_femoral_epicondyles_R"), Side::RIGHT); });





}
