import os.path
import inspect
from numpy import *
import math

from SofaPython import Quaternion

import Anatomy.Tools

def computeBoneCS(func, landmarks):
    """ deduce landmarks names from func() argument names and call func() with the positions stored in landmarks
    """
    args={}
    for a in inspect.getargspec(func).args:
        landmarkName = a.replace("_", " ")
        if not landmarks.hasLandmark(landmarkName):
           print "computeBoneCS - missing landmark:", a
        args[a] = landmarks[landmarkName].position
    return func(**args)

# returns the femur coordinate systems based on ISB recommendations
# inputs: hip joint center (HJC), left/right anterior superior iliac spine, left/right posterior superior iliac spine
# output: center+quaternion
def CS_Pelvis_Hip(HJC,r_ASIS,l_ASIS,r_PSIS,l_PSIS):
    m_PSIS = (array(r_PSIS)+array(l_PSIS))*0.5
    w=array(r_ASIS)-array(l_ASIS)
    w/=linalg.norm(w)
    v=cross(array(r_ASIS)-m_PSIS,array(l_ASIS)-m_PSIS)
    v/=linalg.norm(v)
    u=cross(v,w)
    q= Quaternion.from_matrix(array([u,v,w]).transpose())
    return [HJC[0],HJC[1],HJC[2],q[0],q[1],q[2],q[3]]

def CS_Right_Pelvis_Hip(femoral_head_center_R, anterior_superior_iliac_spine_R, anterior_superior_iliac_spine_L, posterior_superior_iliac_spine_R, posterior_superior_iliac_spine_L):
    return CS_Pelvis_Hip(femoral_head_center_R, anterior_superior_iliac_spine_R, anterior_superior_iliac_spine_L, posterior_superior_iliac_spine_R, posterior_superior_iliac_spine_L)

def CS_Left_Pelvis_Hip(femoral_head_center_L, anterior_superior_iliac_spine_R, anterior_superior_iliac_spine_L, posterior_superior_iliac_spine_R, posterior_superior_iliac_spine_L):
    return CS_Pelvis_Hip(femoral_head_center_L, anterior_superior_iliac_spine_R, anterior_superior_iliac_spine_L, posterior_superior_iliac_spine_R, posterior_superior_iliac_spine_L)



# returns the femur coordinate systems based on ISB recommendations
# inputs: hip joint center (HJC), lateral and medial femoral epicondyles (FE_L,FE_M), and side (eg. "right")
# output: center+quaternion
def CS_Femur_Knee(HJC,FE_L,FE_M,side):
    MFE = (array(FE_L)+array(FE_M))*0.5
    v=array(HJC)-MFE
    v/=linalg.norm(v)
    u=cross(array(HJC)-array(FE_L),array(HJC)-array(FE_M))
    u/=linalg.norm(u)
    if side!="right":
        u=-u
    w=cross(u,v)
    q=Quaternion.from_matrix(array([u,v,w]).transpose())
    return [MFE[0],MFE[1],MFE[2],q[0],q[1],q[2],q[3]]

def CS_Femur_Hip(HJC,FE_L,FE_M,side):
    jcs = CS_Femur_Knee(HJC,FE_L,FE_M,side)
    return [HJC[0],HJC[1],HJC[2],jcs[3],jcs[4],jcs[5],jcs[6]]

def CS_Right_Femur_Hip(femoral_head_center_R, lateral_femoral_epicondyles_R, medial_femoral_epicondyles_R):
    return CS_Femur_Hip(femoral_head_center_R, lateral_femoral_epicondyles_R, medial_femoral_epicondyles_R,"right")

def CS_Left_Femur_Hip(femoral_head_center_L, lateral_femoral_epicondyles_L, medial_femoral_epicondyles_L):
    return CS_Femur_Hip(femoral_head_center_L, lateral_femoral_epicondyles_L, medial_femoral_epicondyles_L,"left")

# returns the tibia ankle coordinate system based on Grood & Suntay 83
# inputs: lateral and medial femoral epicondyles (FE_L,FE_M), Tip of the medial and lateral malleolus (MM and LM), The most medial and lateral points on the border of the tibial condyle (MC and LC) and side (eg. "right")
# output: center+quaternion
def CS_Tibia_Knee(FE_L,FE_M,LC,MC,LM,MM,side):
    MFE = (array(FE_L)+array(FE_M))*0.5
    IC = (array(MC)+array(LC))*0.5
    IM = (array(LM)+array(MM))*0.5
    v=IC-IM
    v/=linalg.norm(v)
    u=cross(array(MC)-IM,array(LC)-IM)
    u/=linalg.norm(u)
    if side!="right":
        u=-u
    w=cross(u,v)
    q=Quaternion.from_matrix(array([u,v,w]).transpose())
    return [MFE[0],MFE[1],MFE[2],q[0],q[1],q[2],q[3]]

# returns the tibia ankle coordinate system based on ISB recommendations
# inputs: Tip of the medial and lateral malleolus (MM and LM), The most medial and lateral points on the border of the tibial condyle (MC and LC) and side (eg. "right")
# output: center+quaternion
def CS_Tibia_Ankle(LC,MC,LM,MM,side):
    IC = (array(MC)+array(LC))*0.5
    IM = (array(LM)+array(MM))*0.5
    w=array(LM)-array(MM)
    w/=linalg.norm(w)
    u=cross(IC-array(LM),IC-array(MM))
    u/=linalg.norm(u)
    if side!="right":
        w=-w
        u=-u
    v=cross(w,u)
    q=Quaternion.from_matrix(array([u,v,w]).transpose())
    return [IM[0],IM[1],IM[2],q[0],q[1],q[2],q[3]]

# returns a patella coordinate system based on 4 landmarks
# inputs: proximal,distal,lateral and medial landmarks, and side (eg. "right")
# output: center+quaternion
def CS_Patella(patD,patP,patL,patM,side):
    center = (array(patD)+array(patP)+array(patL)+array(patM))*0.25
    w=array(patL)-array(patM)
    w/=linalg.norm(w)
    u=cross(array(patM)-array(patD),array(patL)-array(patD))
    u/=linalg.norm(u)
    if side!="right":
        w=-w
        u=-u
    v=cross(w,u)
    q=Quaternion.from_matrix(array([u,v,w]).transpose())
    return [center[0],center[1],center[2],q[0],q[1],q[2],q[3]]

def CS_Scapula(GH, AA, AI, TS, side):
    """ compute the scapula coordinate system based on ISB recommendation
    /!\ change the joint center from AA to GH, seems to be a mistake in the paper
    """
    w = array(AA)-array(TS)
    w/=linalg.norm(w)
    if side!="right":
        w=-w
    u=cross(array(AA)-array(TS), array(AI)-array(TS))
    u/=linalg.norm(u)
    if side!="right":
        u=-u
    v=cross(w,u)
    q=Quaternion.from_matrix(array([u,v,w]).transpose())
    return [GH[0],GH[1],GH[2],q[0],q[1],q[2],q[3]]

def CS_Right_Scapula(humeral_head_center_R, angulus_acromialis_R, scapulae_angulus_inferior_R, trigonum_scapulae_R):
    return CS_Scapula(humeral_head_center_R, angulus_acromialis_R, scapulae_angulus_inferior_R, trigonum_scapulae_R,"right")

def CS_Left_Scapula(humeral_head_center_L, angulus_acromialis_L, scapulae_angulus_inferior_L, trigonum_scapulae_L):
    return CS_Scapula(humeral_head_center_L, angulus_acromialis_L, scapulae_angulus_inferior_L, trigonum_scapulae_L, "left")

def CS_Humerus(GH, EL, EM, US):
    """ compute the humerus coordinate system based on ISB recommendation (2nd option)
    output: center+quaternion
    """
    IE=(array(EL)+array(EM))*0.5
    v=array(GH)-IE
    v/=linalg.norm(v)
    Yf=IE-array(US)
    w=cross(v,Yf)
    w/=linalg.norm(w)
    u=cross(v,w)
    q=Quaternion.from_matrix(array([u,v,w]).transpose())
    return [GH[0],GH[1],GH[2],q[0],q[1],q[2],q[3]]

def CS_Right_Humerus(humeral_head_center_R, lateral_humeral_epicondyle_R, medial_humeral_epicondyle_R, ulnar_styloid_R):
    return CS_Humerus(humeral_head_center_R, lateral_humeral_epicondyle_R, medial_humeral_epicondyle_R, ulnar_styloid_R)
def CS_Left_Humerus(humeral_head_center_L, lateral_humeral_epicondyle_L, medial_humeral_epicondyle_L, ulnar_styloid_L):
    return CS_Humerus(humeral_head_center_L, lateral_humeral_epicondyle_L, medial_humeral_epicondyle_L, ulnar_styloid_L)

def CS_LowerVertebra(PUP, AUP, U_PLP, U_ALP):
    """ compute vertebra coordinate system (not based on ISB)
    landmarks: Posterior/Anterior Lower/Upper Plate
    U_ upper vertebra
    """
    origin = (array(PUP)+array(AUP)+array(U_PLP)+array(U_ALP))*0.25
    u=array(AUP)-array(PUP)
    u/=linalg.norm(u)
    v=array(U_PLP)-array(PUP)
    v/=linalg.norm(v)
    w=cross(u,v)
    q=Quaternion.from_matrix(array([u,v,w]).transpose())
    return [origin[0],origin[1],origin[2],q[0],q[1],q[2],q[3]]

def CS_UpperVertebra(PLP, ALP, L_PUP, L_AUP):
    """ compute vertebra coordinate system (not based on ISB)
    landmarks: Posterior/Anterior Lower/Upper Plate
    L_ lower vertebra
    """
    origin = (array(L_PUP)+array(L_AUP)+array(PLP)+array(ALP))*0.25
    u=array(ALP)-array(PLP)
    u/=linalg.norm(u)
    v=array(PLP)-array(L_PUP)
    v/=linalg.norm(v)
    w=cross(u,v)
    q=Quaternion.from_matrix(array([u,v,w]).transpose())
    return [origin[0],origin[1],origin[2],q[0],q[1],q[2],q[3]]

def CS_Pelvis_Tilt(femoral_head_center_R, femoral_head_center_L, L5_posterior_upper_plate, L5_anterior_upper_plate):
    """Boulay et al., 2006
    """
    origin = (array(femoral_head_center_R)+array(femoral_head_center_L))*0.5
    mid_sacral = (array(L5_posterior_upper_plate)+array(L5_anterior_upper_plate))*0.5
    w=mid_sacral-origin
    w/=linalg.norm(w)
    v=array([0,1,0])
    u=cross(v,w)
    q=Quaternion.from_matrix(array([u,v,w]).transpose())
    return [origin[0],origin[1],origin[2],q[0],q[1],q[2],q[3]]

def CS_Pelvis_World(femoral_head_center_R, femoral_head_center_L):
    """Pelvis reference with world axis
    TODO: medio-lateral axis
    """
    origin = (array(femoral_head_center_R)+array(femoral_head_center_L))*0.5
    return [origin[0],origin[1],origin[2],0,0,0,1]
