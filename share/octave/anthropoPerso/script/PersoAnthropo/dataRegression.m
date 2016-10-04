function [labelPRRun,approach,originalDatabase,XUheadings,YUheadings,...
       CUheadings,bin,sourceBin,Q,P,YU_mean,B,E,psig,sigQ,XU]=...
                                               dataRegression(regression)
%
% See also: multipleRegression, saveRegression
%
labelPRRun=regression.label;
approach=regression.approach;
originalDatabase=regression.originalDatabase;
XUheadings=regression.XUheadings;
YUheadings=regression.YUheadings;
CUheadings=regression.CUheadings;
bin=regression.bin;
sourceBin=regression.binSource;
Q=regression.Q;
P=regression.P;
YU_mean=regression.YU_mean;
B=regression.B;
E=regression.E;
psig=regression.psig;
sigQ=regression.sigQ;
XU=regression.XU;
%
%
%