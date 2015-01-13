$# LS-DYNA Keyword file created by LS-PrePost 4.1 (Beta) - 01Dec2013(10:00)
$# Created on Jan-12-2015 (09:46:38)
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
$# type          val
SZ         100.00000
*CONTROL_OUTPUT
$#   npopt    neecho    nrefup    iaccop     opifs    ipnint    ikedit    iflush
         0         0         1         0     0.000         0       100      5000
$#   iprtf    ierode     tet10    msgmax    ipcurv      gmdt   ip1dblt      eocs
         0         0         2        50         0     0.000         0         0
*CONTROL_SHELL
$#  wrpang     esort     irnxx    istupd    theory       bwc     miter      proj
 30.000000         1        -1         1         2         2         1         0
$# rotascl    intgrd    lamsht    cstyp6    tshell
  1.000000         0         0         1         0         0         0         0
$# psstupd   sidt4tu     cntco    itsflg    irquad
         0         0         0         0         2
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
*END
