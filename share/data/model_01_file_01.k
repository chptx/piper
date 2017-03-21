$# LS-DYNA Keyword file created by LS-PrePost 4.2 (Beta) - 12Apr2015(09:00)
$# Created on Aug-20-2015 (15:58:39)
*KEYWORD
*CONTROL_MPP_DECOMPOSITION_TRANSFORMATION
$#    type       val   
SZ         100.00000
$use esort=2/4 (4 for printing switched elements)
$     0.000  0.900000         0     0.000 -6.666E-4         0         0         0
$   0.25000         0         0         0         0
$  1.250000         0         0         0         0
$  10.00000         0         0         0         0
*PART
$#                                                                         title
beam_kj_head_C1_joint
$#     pid     secid       mid     eosid      hgid      grav    adpopt      tmid
     60010     60010     60010         0         0         0         0         0
*SECTION_BEAM_TITLE
beam_kj_head_C1_joint
$#   secid    elform      shrf   qr/irid       cst     scoor       nsm   
     60010         6 1.0000000         2         0     0.000     0.000
$#     vol      iner       cid        ca    offset     rrcon     srcon     trcon
 10000.000 1.0000000     60010     0.000     0.000     0.000     0.000     0.000
*MAT_GENERAL_NONLINEAR_6DOF_DISCRETE_BEAM_TITLE
beam_kj_head_C1_joint
$#     mid        ro        kt        kr   unldopt    offset     dampf     iflag
     600101.00000E-6     0.000     0.000         0     0.0000.89999998         0
$#  lcidtr    lcidts    lcidtt    lcidrr    lcidrs    lcidrt      
       531       532       533      5210      5210      5210
$# lcidtur   lcidtus   lcidtut   lcidrur   lcidrus   lcidrut       
         0         0         0         0         0         0
$# lcidtdr   lcidtds   lcidtdt   lcidrdr   lcidrds   lcidrdt       
         0         0         0         0         0         0
$# lcidter   lcidtes   lcidtet   lcidrer   lcidres   lcidret       
         0         0         0         0         0         0
$# utfailr   utfails   utfailt   wtfailr   wtfails   wtfailt       
     0.000     0.000     0.000     0.000     0.000     0.000
$# ucfailr   ucfails   ucfailt   wcfailr   wcfails   wcfailt       
     0.000     0.000     0.000     0.000     0.000     0.000
$#     iur       ius       iut       iwr       iws       iwt   
     0.000     0.000     0.000     0.000     0.000     0.000
*PART
$HMNAME COMPS 7000000LX_BC_L_patella_2D
$HMNAME COMPS 7000000LX_BC_L_patella_2D
$#                                                                         title
LX_BC_L_patella_2D
$#     pid     secid       mid     eosid      hgid      grav    adpopt      tmid
   7000000   7000002   7000014         0   7000000         0         0         0
$HMNAME PROPS 7000002SectShll_7000002
*SECTION_SHELL_TITLE
SectShll_7000002
$#   secid    elform      shrf       nip     propt   qr/irid     icomp     setyp
   7000002        16 1.0000000         2 1.0000000         0         0         1
$#      t1        t2        t3        t4      nloc     marea      idof    edgset
     1.200     1.200     1.200     1.200-1.0000000     0.000     0.000         0
$HMNAME MATS 7000014MATL19_7000014
*MAT_STRAIN_RATE_DEPENDENT_PLASTICITY_TITLE
MATL19_7000014
$#     mid        ro         e        pr        vp  
   70000142.00000E-6 20.0000000.30000001 1.0000000
$#     lc1      etan       lc2       lc3       lc4      tdel      rdef    
   7000004 1.0000000   7000000   7100004   7000005     0.000 1.0000000
*HOURGLASS_TITLE
Plex_default
$#    hgid       ihq        qm       ibq        q1        q2    qb/vdc        qw
   7000000         10.10000000         0     0.000     0.000     0.000     0.000
*PART
$HMNAME COMPS 7000005LX_BT_L_patella_3D
$HMNAME COMPS 7000005LX_BT_L_patella_3D
$#                                                                         title
LX_BT_L_patella_3D
$#     pid     secid       mid     eosid      hgid      grav    adpopt      tmid
   7000005   7000004   7000015         0   7000000         0         0         0
*SECTION_SOLID_TITLE
Trabecular-section
$#   secid    elform       aet   
   7000004         1         1
$HMNAME MATS 7000015MATL3_7000015
*MAT_PLASTIC_KINEMATIC_TITLE
MATL3_7000015
$#     mid        ro         e        pr      sigy      etan      beta    
   70000151.10000E-60.600000000.300000010.00700000     0.000     0.000
$#     src       srp        fs        vp  
     0.000     0.000     0.000     0.000
*PART
$HMNAME COMPS 7000027LX_MU_L_femur_1D
$HMNAME COMPS 7000027LX_MU_L_femur_1D
$#                                                                         title
LX_MU_L_femur_1D
$#     pid     secid       mid     eosid      hgid      grav    adpopt      tmid
   7000027   7000000   7990074         0   7000000         0         0         0
$HMNAME PROPS 7000000SectBeam_7000000
*SECTION_BEAM_TITLE
SectBeam_7000000
$#   secid    elform      shrf   qr/irid       cst     scoor       nsm   
   7000000         1 1.0000000         2         1     0.000     0.000
$#     ts1       ts2       tt1       tt2     nsloc     ntloc     
 1.0000000 1.00000000.500000000.50000000     0.000     0.000
$HMNAME MATS 7990074MATL121_7990074
*MAT_GENERAL_NONLINEAR_1DOF_DISCRETE_BEAM_TITLE
MATL121_7990074
$#     mid        ro         k   unldopt    offset     dampf     
   79900741.00000E-6     0.000         0     0.000     0.000
$#   lcidt    lcidtu    lcidtd    lcidte      
   7999074         0         0         0
$#  utfail    ucfail        iu  
     0.000     0.000     0.000
$ add joint as a generalized spring
*DEFINE_COORDINATE_NODES_TITLE
beam_kj_head_C1_joint
$#     cid        n1        n2        n3      flag       dir   
     60010   6000011   6000013   6000014         1X
beam_kj_head_C1_joint_bis
$#     cid        n1        n2        n3      flag       dir   
     60011   6000011   6000014   6000013         1X
*DEFINE_COORDINATE_NODES
$#     cid        n1        n2        n3      flag       dir   
   1992101   7048467   7048788   7048466         0Z
*DEFINE_COORDINATE_SYSTEM_TITLE
coordinate_system
$#     cid        xo        yo        zo        xl        yl        zl  
   1992102 1.0000000 2.0000000 3.0000000     0.000 10.000000     0.000
$#      xp        yp        zp  
 20.000000     0.000     0.000
$HMNAME CURVES 7000004LoadCurve_7000004
$HWCOLOR CURVES 7000004       7
$HMCURVE     3    3 LoadCurve7000004
$HMNAME CURVES 7000005LoadCurve_7000005
$HWCOLOR CURVES 7000005       8
$HMCURVE     1    1 LoadCurve7000005
$HMNAME CURVES 7100004LoadCurve_7100004
$HWCOLOR CURVES 7100004      20
$HMCURVE     1    1 LoadCurve7100004
*DEFINE_CURVE_TITLE
YOUNG'S_TIBIA
$#    lcid      sidr       sfa       sfo      offa      offo    dattyp     lcint
   7000000         0 1.0000000 1.0000000     0.000     0.000         0         0
$#                a1                  o1  
               0.000         17.50000000
       1.000000e-006         18.60000038
       1.000000e-005         19.79999924
       1.000000e-004         20.79999924
          0.00100000         22.60000038
          1.00000000         22.60000038
*DEFINE_CURVE
$#    lcid      sidr       sfa       sfo      offa      offo    dattyp     lcint
   7000004         0 0.6000000 1.0000000     0.000     0.000         0         0
$#                a1                  o1  
               0.000          0.16249999
       1.000000e-006          0.17160000
       1.000000e-005          0.19499999
       1.000000e-004          0.22229999
          0.00100000          0.25740001
          1.00000000          0.25740001
*DEFINE_CURVE
$#    lcid      sidr       sfa       sfo      offa      offo    dattyp     lcint
   7000005         0 1.0000000 1.0000000     0.000     0.000         0         0
$#                a1                  o1  
               0.000          0.01000000
       1.000000e-006          0.01000000
       1.000000e-005          0.01000000
       1.000000e-004          0.01000000
          0.00100000          0.01000000
          1.00000000          0.01000000
*DEFINE_CURVE
$#    lcid      sidr       sfa       sfo      offa      offo    dattyp     lcint
   7100004         0 1.0000000 1.0000000     0.000     0.000         0         0
$#                a1                  o1  
               0.000          0.69999999
       1.000000e-006          0.69999999
       1.000000e-005          0.69999999
       1.000000e-004          0.69999999
          0.00100000          0.69999999
          1.00000000          0.69999999
*DEFINE_CURVE_TITLE
Lateral-Soleus
$#    lcid      sidr       sfa       sfo      offa      offo    dattyp     lcint
   7999074         0 1.00000000.75000000     0.000     0.000         0         0
$#                a1                  o1  
               0.000               0.000
         35.00000000          1.07110000
         40.00000000          135.759995
*CONSTRAINED_JOINT_REVOLUTE_ID
$#     jid                                                                 title
   1512030                                                                      
$#      n1        n2        n3        n4        n5        n6       rps      damp
   7048792   7048468   7048758   7048433         0         0     0.000     0.000
*CONSTRAINED_JOINT_SPHERICAL_ID
$#     jid                                                                 title
   5200001                                                                      
$#      n1        n2        n3        n4        n5        n6       rps      damp
   7020603   7048794         0         0         0         0     0.000     0.000
*ELEMENT_SOLID
$#   eid     pid      n1      n2      n3      n4      n5      n6      n7      n8
 7020253 700000517048430 7048432 7048433 7048431 7048466 7048468 7048469 7048467
 7020394 7000005 7048470 7048469 7048433 7048434 7048468 7048468 7048432 7048432
 7045559 7000033 7020551 7020553 7020563 7020561 7020597 7020598 7020603 7020602
*ELEMENT_SHELL_THICKNESS
$#   eid     pid      n1      n2      n3      n4      n5      n6      n7      n8
 7000408 7000000 7048756 7048758 7048792 7048792       0       0       0       0
$#         thic1           thic2           thic3           thic4             psi
      0.72311801      0.87681901      0.75433803      0.60484499           0.000
 7000409 7000000 7048754 7048756 7048792 7048790       0       0       0       0
      0.80133200      0.72311801      0.60484499      0.71665698           0.000
 7000410 7000000 7048752 7048754 7048790 7048788       0       0       0       0
      0.67455101      0.80133200      0.71665698      0.70164102           0.000
 7000655 7000000 7048758 7048794 7048792 7048792       0       0       0       0
      0.72311801      0.87681901      0.75433803      0.60484499           0.000
*ELEMENT_BEAM
$#   eid     pid      n1      n2      n3     rt1     rr1     rt2     rr2   local
 7043463 7000027 75135731701907417008123       0       0       0       0       2
60000010   60010 6000011 6000012       0       0       0       0       0       2
*ELEMENT_DISCRETE
$#   eid     pid      n1      n2     vid               s      pf          offset
     123      45 704846917019074       0           0.000       0           0.000
*NODE
$#   nid               x               y               z      tc      rc  
 6000011    -42.63748169   5.900000e-005      578.993530       0       0
 6000012    -42.63748169   5.900000e-005      578.993530       0       0
 6000013    -78.50839233   4.400000e-005      533.018799       0       0
 6000014    -82.39450073      4.44245481      533.897583       0       0
*NODE
$#   nid               x               y               z      tc      rc  
 7048431      413.438995     -155.279999     -115.262001       0       0
 7048432      410.833008     -155.070007     -113.671997       0       0
 7048433      413.708008     -154.751007     -113.862999       0       0
 7048434      412.322998     -154.423004     -113.094002       0       0
 7048466      407.958008     -153.610992     -115.615997       0       0
 7048467      410.596008     -153.335007     -115.828003       0       0
 7048468      409.484985     -152.744003     -114.158997       0       0
 7048469      411.856995     -152.440002     -114.022003       0       0
 7048470      411.346008     -152.132996     -113.508003       0       0
 7048752      411.338989     -130.748993     -121.766998       0       0
 7048754      410.480011     -130.026001     -120.266998       0       0
 7048756      410.118988     -129.108002     -118.445000       0       0
 7048758      410.989014     -128.457001     -116.352997       0       0
 7048788      412.832001     -128.737000     -122.168999       0       0
 7048790      412.235992     -128.113007     -120.795998       0       0
 7048792      412.052002     -127.376999     -119.191002       0       0
 7048794      412.804993     -126.971001     -117.666000       0       0
 7513573      369.841461     -150.912750     -114.314583       0       0
17008123      375.953400     -150.372421     -119.651237       0       0
17019074     24.27890015     -132.057007    -24.12039948       0       0
17048430      410.140991     -155.623001     -115.120003       0       0
*SET_BEAM_TITLE
group1D
$#     sid   
        10
$#      k1        k2        k3        k4        k5        k6        k7        k8
   7043463         0         0         0         0         0         0         0
*SET_NODE_LIST_TITLE
groupNode
$#     sid       da1       da2       da3       da4    solver      
         1     0.000     0.000     0.000     0.000MECH
$#    nid1      nid2      nid3      nid4      nid5      nid6      nid7      nid8
  17048430   7048431   7048432   7048433   7048434   7048466   7048467   7048468
   7048469   7048470         0         0         0         0         0         0
*SET_SHELL_LIST_TITLE
group2D
$#     sid       da1       da2       da3       da4   
        11     0.000     0.000     0.000     0.000
$#    eid1      eid2      eid3      eid4      eid5      eid6      eid7      eid8
   7000408   7000410         0         0         0         0         0         0
*SET_SHELL_LIST_TITLE
group2D
$#     sid       da1       da2       da3       da4   
       111     0.000     0.000     0.000     0.000
$#    eid1      eid2      eid3      eid4      eid5      eid6      eid7      eid8
   7000409         0         0         0         0         0         0         0
*SET_SOLID_TITLE
group3D
$#     sid    solver      
         1MECH
$#      k1        k2        k3        k4        k5        k6        k7        k8
   7020253         0         0         0         0         0         0         0
*SECTION_SHELL_TITLE
SectShll_7000002
$#   secid    elform      shrf       nip     propt   qr/irid     icomp     setyp
   7000022        16 1.0000000         2 1.0000000         0         0         1
$#      t1        t2        t3        t4      nloc     marea      idof    edgset
       0.0       0.0       0.0     1.200-1.0000000     0.000     0.000         0
*MAT_ELASTIC_FLUID_TITLE
$#
test_MAT_ELASTIC_FLUID_TITLE
$#     mid        ro         e        pr        da        db         k 
      15020.50000E-6       0.0       0.0       0.0       0.0       1.5
$#      vc        cp  
       0.2       0.0
*MAT_GENERAL_VISCOELASTIC_TITLE
$#
test_MAT_GENERAL_VISCOELASTIC_TITLE
$#     mid        ro      bulk       pcf        ef      tref         a         b
      15061.22000E-6      0.15       0.0       0.0       0.0       0.0       0.0
$#    lcid        nt    bstart     tramp     lcidk       ntk   bstartk    trampk
         0         0       0.0       0.0         0         0       0.0       0.0
$#      gi     betai        ki    betaki      
    0.1234       0.0       0.0       0.0
$#      gi     betai        ki    betaki      
   0.00321     0.012       0.0       0.0
$#      gi     betai        ki    betaki      
   0.00123    0.0124       0.0       0.0
*MAT_FABRIC_TITLE
$#
test_MAT_FABRIC_TITLE
$#     mid        ro        ea        eb        ec      prba      prca      prcb
      15081.25600E-6    0.1234       0.0       0.0      0.54       0.0       0.0
$#     gab       gbc       gca       cse        el       prl    lratio      damp
       0.0       0.0       0.0       1.0   0.85412      0.56       0.1      0.03
$#    aopt       flc       fac       ela      lnrc      form     fvopt    tsrfac
       0.0       0.0       0.0       0.0       0.0         0       0.0       0.0
$#      xp        yp        zp        a1        a2        a3        xd        xl
       0.0       0.0       0.0       0.0       0.0       0.0       0.0       0.0
$#      v1        v2        v3        d1        d2        d3      beta    isrefg
       0.0       0.0       0.0       0.0       0.0       0.0       0.0         0
*MAT_VISCOELASTIC_TITLE
test_MAT_VISCOELASTIC_TITLE
$#     mid        ro      bulk        g0        gi      beta    
      41571.10000E-6   0.01234   0.001394.30000E-4      0.21
*MAT_PIECEWISE_LINEAR_PLASTICITY_TITLE
test_MAT_PIECEWISE_LINEAR_PLASTICITY_TITLE
$#     mid        ro         e        pr      sigy      etan      fail      tdel
      71031.70000E-6       5.0       0.2      0.12       0.0     0.012       0.0
$#       c         p      lcss      lcsr        vp       lcf   
       0.0       0.0      7103         0       0.0         0
$#    eps1      eps2      eps3      eps4      eps5      eps6      eps7      eps8
       0.0       0.0       0.0       0.0       0.0       0.0       0.0       0.0
$#     es1       es2       es3       es4       es5       es6       es7       es8
       0.0       0.0       0.0       0.0       0.0       0.0       0.0       0.0
*END
