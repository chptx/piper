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

// returns the Pelvis JCS for Hip based on ISB recommendations
// inputs: hip joint center (HJC), left/right anterior superior iliac spine, left/right posterior superior iliac spine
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

//compute Femur JCS for Hip
void _Femur_Knee(Frame& frame, Vector3 const& HJC, Vector3 const& FE_L, Vector3 const& FE_M, Side side);
void _Femur_Hip(Frame& frame, Vector3 const& HJC, Vector3 const& FE_L, Vector3 const& FE_M, Side side)
{
    _Femur_Knee(frame, HJC, FE_L,FE_M,side);
    frame.translation()=HJC;
}

REGISTER_FRAME(Left_femur_Hip, [](Frame& frame, LandmarkCont const& landmark){ _Femur_Hip(frame, landmark.get("Head_center_of_left_femur"), landmark.get("Lateral_epicondyle_of_left_femur"), landmark.get("Medial_epicondyle_of_left_femur"), Side::LEFT); });
REGISTER_FRAME(Right_femur_Hip, [](Frame& frame, LandmarkCont const& landmark){ _Femur_Hip(frame, landmark.get("Head_center_of_right_femur"), landmark.get("Lateral_epicondyle_of_right_femur"), landmark.get("Medial_epicondyle_of_right_femur"), Side::RIGHT); });

// returns the Femur JCS for Knee based on ISB recommendations
// inputs: hip joint center (HJC), lateral and medial femoral epicondyles (FE_L,FE_M), and side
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

REGISTER_FRAME(Left_femur_Knee, [](Frame& frame, LandmarkCont const& landmark){ _Femur_Knee(frame, landmark.get("Head_center_of_left_femur"), landmark.get("Lateral_epicondyle_of_left_femur"), landmark.get("Medial_epicondyle_of_left_femur"), Side::LEFT); });
REGISTER_FRAME(Right_femur_Knee, [](Frame& frame, LandmarkCont const& landmark){ _Femur_Knee(frame, landmark.get("Head_center_of_right_femur"), landmark.get("Lateral_epicondyle_of_right_femur"), landmark.get("Medial_epicondyle_of_right_femur"), Side::RIGHT); });

// returns the Tibia JCS for Knee based on ISB recommendations
// inputs: lateral and medial femoral epicondyles (FE_L,FE_M), Tip of the medial and lateral malleolus (MM and LM), The most medial and lateral points on the border of the tibial condyle (MC and LC) and side
void _Tibia_Knee(Frame& frame, Vector3 const& FE_L, Vector3 const& FE_M, Vector3 const& LC, Vector3 const& MC, Vector3 const& LM, Vector3 const& MM, Side side)
{
    frame.translation() = (FE_L+FE_M)*0.5;
    Vector3 IC = (MC+LC)*0.5;
    Vector3 IM = (LM+MM)*0.5;
    // v
    frame.linear().col(1)=IC-IM; frame.linear().col(1).normalize();
    // u
    frame.linear().col(0) = (MC-IM).cross(LC-IM); frame.linear().col(0).normalize();
    if (side!=Side::RIGHT)
        frame.linear().col(0)*=-1;
    // w
    frame.linear().col(2) = frame.linear().col(0).cross(frame.linear().col(1));

    frame.linear().transpose();
}

REGISTER_FRAME(Left_tibia_Knee, [](Frame& frame, LandmarkCont const& l){ _Tibia_Knee(
                frame,
                l.get("Lateral_epicondyle_of_left_femur"),
                l.get("Medial_epicondyle_of_left_femur"),
                l.get("Lateral_point_lateral_condyle_of_left_tibia"),
                l.get("Medial_point_medial_condyle_of_left_tibia"),
                l.get("Tip_lateral_malleolus_of_left_fibula"),
                l.get("Tip_medial_malleolus_of_left_tibia"),
                Side::LEFT); });
REGISTER_FRAME(Right_tibia_Knee, [](Frame& frame, LandmarkCont const& l){ _Tibia_Knee(
                frame,
                l.get("Lateral_epicondyle_of_right_femur"),
                l.get("Medial_epicondyle_of_right_femur"),
                l.get("Lateral_point_lateral_condyle_of_right_tibia"),
                l.get("Medial_point_medial_condyle_of_right_tibia"),
                l.get("Tip_lateral_malleolus_of_right_fibula"),
                l.get("Tip_medial_malleolus_of_right_tibia"),
                Side::RIGHT); });

// returns the Tibia JCS for Ankle based on ISB recommendations
// inputs: Tip of the medial and lateral malleolus (MM and LM), The most medial and lateral points on the border of the tibial condyle (MC and LC) and side (eg. "right")

void _Tibia_Ankle(Frame& frame, Vector3 const& LC, Vector3 const& MC, Vector3 const& LM, Vector3 const& MM, Side side)
{
    frame.translation() = (LM+MM)*0.5;
    Vector3 IC = (MC+LC)*0.5;
    // w
    frame.linear().col(2) = LM-MM; frame.linear().col(2).normalize();
    // u
    frame.linear().col(0) = (IC-LM).cross(IC-MM); frame.linear().col(0).normalize();
    if (side!=Side::RIGHT) {
        frame.linear().col(2)*=-1.;
        frame.linear().col(0)*=-1.;
    }
    // w
    frame.linear().col(1) = frame.linear().col(2).cross(frame.linear().col(0));

    frame.linear().transpose();
}

REGISTER_FRAME(Left_tibia_Ankle, [](Frame& frame, LandmarkCont const& l){ _Tibia_Ankle(
                frame,
                l.get("Lateral_point_lateral_condyle_of_left_tibia"),
                l.get("Medial_point_medial_condyle_of_left_tibia"),
                l.get("Tip_lateral_malleolus_of_left_fibula"),
                l.get("Tip_medial_malleolus_of_left_tibia"),
                Side::LEFT); });
REGISTER_FRAME(Right_tibia_Ankle, [](Frame& frame, LandmarkCont const& l){ _Tibia_Ankle(
                frame,
                l.get("Lateral_point_lateral_condyle_of_right_tibia"),
                l.get("Medial_point_medial_condyle_of_right_tibia"),
                l.get("Tip_lateral_malleolus_of_right_fibula"),
                l.get("Tip_medial_malleolus_of_right_tibia"),
                Side::RIGHT); });

}
