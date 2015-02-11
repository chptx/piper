$# LS-DYNA Keyword file created by LS-PrePost 4.2 (Beta) - 31Dec2014(09:00)
$# Created on Feb-11-2015 (20:25:59)
*KEYWORD
*CONTROL_ACCURACY
$#     osu       inn    pidosu      
         0         4         0
*CONTROL_BULK_VISCOSITY
$#      q1        q2      type     btype     
  1.500000 6.0000E-2        -2         0
*CONTROL_CONTACT
$#  slsfac    rwpnal    islchk    shlthk    penopt    thkchg     orien    enmass
  0.100000  1.000000         2         1         0         0         1         0
$#  usrstr    usrfrc     nsbcs    interm     xpene     ssthk      ecdt   tiedprj
         0         0         0         0  4.000000         0         0         1
$#   sfric     dfric       edc       vfc        th     th_sf    pen_sf      
     0.000     0.000     0.000     0.000     0.000     0.000     0.000
$#  ignore    frceng   skiprwg    outseg   spotstp   spotdel   spothin       
         1         0         0         0         0         0     0.000
$#    isym    nserod    rwgaps    rwgdth     rwksf      icov    swradf    ithoff
         0         0         1     0.000  1.000000         0     0.000         0
$#  shledg    pstiff    ithcnt    tdcnof     ftall    unused    shltrw      
         0         0         0         0         0               0.000
*CONTROL_ENERGY
$#    hgen      rwen    slnten     rylen     
         2         2         2         2
*CONTROL_HOURGLASS
$#     ihq        qh  
         1  0.100000
*CONTROL_MPP_DECOMPOSITION_TRANSFORMATION
$#    type       val   
SZ         100.00000
*CONTROL_OUTPUT
$#   npopt    neecho    nrefup    iaccop     opifs    ipnint    ikedit    iflush
         0         0         1         0     0.000         0       100      5000
$#   iprtf    ierode     tet10    msgmax    ipcurv      gmdt   ip1dblt      eocs
         0         0         2        50         0     0.000         0         0
$#   tolev    newleg    frfreq     minfo    msgflg      
         2         0         1         0         0
*CONTROL_SHELL
$#  wrpang     esort     irnxx    istupd    theory       bwc     miter      proj
 30.000000         1        -1         1         2         2         1         0
$# rotascl    intgrd    lamsht    cstyp6    tshell      
  1.000000         0         0         1         0
$# psstupd   sidt4tu     cntco    itsflg    irquad      
         0         0         0         0         2
$#  nfail1    nfail4   psnfail    keepcs     delfr   drcpsid    drcprm      
         0         0         0         0         0         0  1.000000
*CONTROL_SOLID
$#   esort   fmatrix   niptets    swlocl    psfail   t10jtol       
         4         1         4         2         0     0.000
$#   pm1     pm2     pm3     pm4     pm5     pm6     pm7     pm8     pm9    pm10
       0       0       0       0       0       0       0       0       0       0
$use esort=2/4 (4 for printing switched elements)
*CONTROL_SOLUTION
$#    soln       nlq     isnan     lcint     
         0         0         1         0
*CONTROL_TIMESTEP
$#  dtinit    tssfac      isdo    tslimt     dt2ms      lctm     erode     ms1st
     0.000  0.900000         0     0.000 -3.333E-4         0         0         0
$     0.000  0.900000         0     0.000 -6.666E-4         0         0         0
$#  dt2msf   dt2mslc     imscl    unused    unused     rmscl     
     0.000         0         0                         0.000
*DATABASE_ABSTAT
$#      dt    binary      lcur     ioopt     
  0.100000         3         0         1
*DATABASE_BNDOUT
$#      dt    binary      lcur     ioopt     
  0.100000         3         0         1
*DATABASE_DEFORC
$#      dt    binary      lcur     ioopt     
  0.100000         3         0         1
*DATABASE_GLSTAT
$#      dt    binary      lcur     ioopt     
  0.100000         3         0         1
*DATABASE_JNTFORC
$#      dt    binary      lcur     ioopt     
  0.100000         3         0         1
*DATABASE_MATSUM
$#      dt    binary      lcur     ioopt     
  0.100000         3         0         1
*DATABASE_NODFOR
$#      dt    binary      lcur     ioopt     
  0.100000         3         0         1
*DATABASE_NODOUT
$#      dt    binary      lcur     ioopt   option1   option2       
  0.100000         3         0         1     0.000         0
*DATABASE_RBDOUT
$#      dt    binary      lcur     ioopt     
  0.100000         3         0         1
*DATABASE_RCFORC
$#      dt    binary      lcur     ioopt     
  0.100000         3         0         1
*DATABASE_SBTOUT
$#      dt    binary      lcur     ioopt     
  0.100000         3         0         1
*DATABASE_SECFORC
$#      dt    binary      lcur     ioopt     
  0.100000         3         0         1
*DATABASE_SLEOUT
$#      dt    binary      lcur     ioopt     
  0.100000         3         0         1
*DATABASE_SPCFORC
$#      dt    binary      lcur     ioopt     
  0.100000         3         0         1
*DATABASE_BINARY_D3PLOT
$   0.25000         0         0         0         0
$  1.250000         0         0         0         0
$#      dt      lcdt      beam     npltc    psetid      
  2.500000         0         0         0         0
$  10.00000         0         0         0         0
$#   ioopt     
         0
*PART
$HMNAME COMPS 7000000LX_BC_L_patella_2D
$HWCOLOR COMPS 7000000       3
$#                                                                         title
LX_BC_L_patella_2D
$#     pid     secid       mid     eosid      hgid      grav    adpopt      tmid
   7000000   7000002   7000014         0   7000000         0         0         0
*SECTION_SHELL
$HMNAME PROPS 7000002SectShll_7000002
$#   secid    elform      shrf       nip     propt   qr/irid     icomp     setyp
   7000002        16  1.000000         2  1.000000         0         0         1
$#      t1        t2        t3        t4      nloc     marea      idof    edgset
     0.000     0.000     0.000     0.000 -1.000000     0.000     0.000         0
*MAT_STRAIN_RATE_DEPENDENT_PLASTICITY
$HMNAME MATS 7000014MATL19_7000014
$#     mid        ro         e        pr        vp  
   7000014 2.0000E-6 20.000000  0.300000  1.000000
$#     lc1      etan       lc2       lc3       lc4      tdel      rdef    
   7000004  1.000000   7000000   7100004   7000005     0.000  1.000000
*HOURGLASS_TITLE
Plex_default
$#    hgid       ihq        qm       ibq        q1        q2    qb/vdc        qw
   7000000         1  0.100000         0     0.000     0.000     0.000     0.000
*PART
$HMNAME COMPS 7000005LX_BT_L_patella_3D
$HWCOLOR COMPS 7000005       7
$#                                                                         title
LX_BT_L_patella_3D
$#     pid     secid       mid     eosid      hgid      grav    adpopt      tmid
   7000005   7000004   7000015         0   7000000         0         0         0
*SECTION_SOLID_TITLE
Trabecular-section
$#   secid    elform       aet   
   7000004         1         1
*MAT_PLASTIC_KINEMATIC
$HMNAME MATS 7000015MATL3_7000015
$#     mid        ro         e        pr      sigy      etan      beta    
   7000015 1.1000E-6  0.600000  0.300000 7.0000E-3     0.000     0.000
$#     src       srp        fs        vp  
     0.000     0.000     0.000     0.000
*PART
$HMNAME COMPS 7000027LX_MU_L_femur_1D
$HWCOLOR COMPS 7000027      52
$#                                                                         title
LX_MU_L_femur_1D
$#     pid     secid       mid     eosid      hgid      grav    adpopt      tmid
   7000027   7000000   7990074         0   7000000         0         0         0
*SECTION_BEAM
$HMNAME PROPS 7000000SectBeam_7000000
$#   secid    elform      shrf   qr/irid       cst     scoor       nsm   
   7000000         1  1.000000         2         1     0.000     0.000
$#     ts1       ts2       tt1       tt2     nsloc     ntloc     
  1.000000  1.000000  0.500000  0.500000     0.000     0.000
*MAT_GENERAL_NONLINEAR_1DOF_DISCRETE_BEAM
$HMNAME MATS 7990074MATL121_7990074
$#     mid        ro         k   unldopt    offset     dampf     
   7990074 1.0000E-6     0.000         0     0.000     0.000
$#   lcidt    lcidtu    lcidtd    lcidte      
   7999074         0         0         0
$#  utfail    ucfail        iu  
     0.000     0.000     0.000
*DEFINE_CURVE_TITLE
YOUNG'S_TIBIA
$#    lcid      sidr       sfa       sfo      offa      offo    dattyp      
   7000000         0  1.000000  1.000000     0.000     0.000         0
$#                a1                  o1  
               0.000           17.500000
       1.000000e-006           18.600000
       1.000000e-005           19.799999
       1.000000e-004           20.799999
       1.000000e-003           22.600000
            1.000000           22.600000
*DEFINE_CURVE
$HMNAME CURVES 7000004LoadCurve_7000004
$HWCOLOR CURVES 7000004       7
$HMCURVE     3    3 LoadCurve7000004
$#    lcid      sidr       sfa       sfo      offa      offo    dattyp      
   7000004         0  1.000000  1.000000     0.000     0.000         0
$#                a1                  o1  
               0.000            0.162500
       1.000000e-006            0.171600
       1.000000e-005            0.195000
       1.000000e-004            0.222300
       1.000000e-003            0.257400
            1.000000            0.257400
*DEFINE_CURVE
$HMNAME CURVES 7000005LoadCurve_7000005
$HWCOLOR CURVES 7000005       8
$HMCURVE     1    1 LoadCurve7000005
$#    lcid      sidr       sfa       sfo      offa      offo    dattyp      
   7000005         0  1.000000  1.000000     0.000     0.000         0
$#                a1                  o1  
               0.000       1.000000e-002
       1.000000e-006       1.000000e-002
       1.000000e-005       1.000000e-002
       1.000000e-004       1.000000e-002
       1.000000e-003       1.000000e-002
            1.000000       1.000000e-002
*DEFINE_CURVE
$HMNAME CURVES 7100004LoadCurve_7100004
$HWCOLOR CURVES 7100004      20
$HMCURVE     1    1 LoadCurve7100004
$#    lcid      sidr       sfa       sfo      offa      offo    dattyp      
   7100004         0  1.000000  1.000000     0.000     0.000         0
$#                a1                  o1  
               0.000            0.700000
       1.000000e-006            0.700000
       1.000000e-005            0.700000
       1.000000e-004            0.700000
       1.000000e-003            0.700000
            1.000000            0.700000
*DEFINE_CURVE_TITLE
Lateral-Soleus
$#    lcid      sidr       sfa       sfo      offa      offo    dattyp      
   7999074         0  1.000000  0.750000     0.000     0.000         0
$#                a1                  o1  
               0.000               0.000
           35.000000            1.071100
           40.000000          135.759995
*SET_BEAM_TITLE
group1D
$#     sid   
         1
$#      k1        k2        k3        k4        k5        k6        k7        k8
   7043463         0         0         0         0         0         0         0
*SET_NODE_LIST_TITLE
groupNode
$#     sid       da1       da2       da3       da4    solver      
         1     0.000     0.000     0.000     0.000MECH
$#    nid1      nid2      nid3      nid4      nid5      nid6      nid7      nid8
   7048430   7048431   7048432   7048433   7048434   7048466   7048467   7048468
   7048469   7048470         0         0         0         0         0         0
*SET_SHELL_LIST_TITLE
group2D
$#     sid       da1       da2       da3       da4   
         1     0.000     0.000     0.000     0.000
$#    eid1      eid2      eid3      eid4      eid5      eid6      eid7      eid8
   7000408   7000409   7000410   7000655         0         0         0         0
*SET_SOLID_TITLE
group3D
$#     sid    solver      
         1MECH
$#      k1        k2        k3        k4        k5        k6        k7        k8
   7020253   7020394         0         0         0         0         0         0
*ELEMENT_SOLID
$#   eid     pid      n1      n2      n3      n4      n5      n6      n7      n8
 7020253 7000005 7048430 7048432 7048433 7048431 7048466 7048468 7048469 7048467
 7020394 7000005 7048470 7048469 7048433 7048434 7048468 7048468 7048432 7048432
*ELEMENT_SHELL_THICKNESS
$#   eid     pid      n1      n2      n3      n4      n5      n6      n7      n8
 7000408 7000000 7048756 7048758 7048792 7048792       0       0       0       0
$#         thic1           thic2           thic3           thic4             psi
        0.723118        0.876819        0.754338        0.604845           0.000
 7000409 7000000 7048754 7048756 7048792 7048790       0       0       0       0
        0.801332        0.723118        0.604845        0.716657           0.000
 7000410 7000000 7048752 7048754 7048790 7048788       0       0       0       0
        0.674551        0.801332        0.716657        0.701641           0.000
 7000655 7000000 7048758 7048794 7048792 7048792       0       0       0       0
        0.723118        0.876819        0.754338        0.604845           0.000
*ELEMENT_BEAM
$#   eid     pid      n1      n2      n3     rt1     rr1     rt2     rr2   local
 7043463 7000027 7513573 7019074 7008123       0       0       0       0       2
*NODE
$#   nid               x               y               z      tc      rc  
 7008123      375.953400     -150.372421     -119.651237       0       0
 7019074       24.278900     -132.057007      -24.120399       0       0
 7048430      410.140991     -155.623001     -115.120003       0       0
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
*END
