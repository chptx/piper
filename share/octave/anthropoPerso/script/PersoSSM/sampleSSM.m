function Xs=sampleSSM(Xmu,P,Sigma,n)
%
% function Xs=sampleSSM(Xmu,P,Sigma,n)
%
% Generate samples from a (Gaussian) statistical shape model where
%      Xmu is the mean shape, P contains the modes of variance and the
%      magnitude of these modes are described by the standard deviation
%      equal to sigma(j)=sqrt(Lambda(j)) for the j-th mode.
%
% Input: - Xmu: mean of the Statistical shape model.
%            Xmu(i,j) is the j-th coordinate of the i-th landmark;
%         - P: principal components or modes of variance compared to Xmu.
%              P(i,j,k) is the j-th coordinate of the i-th landmark of the
%              k-th mode;
%         - Sigma: Standard deviation magnitude of the components: 
%              sigma_hat(j)=sqrt(Lambda(j));
%         - n: number of desired samples.
% Output: Xs, generated samples of the shapes, based on a Gaussian model
%             for the mode magnitudes:
%             Xs = Xmu + sum_j P(:,:,j) * randn * Sigma(j).
%
% C.Lecomte
% University of Southampton, Oct.2015
% Work funded by the EU FP7 PIPER project
%
% See also: shapeModel, demoSSMRMesh, demoSSMLMK, plotSSM
%

k=size(P,3);
Xs=zeros([size(Xmu),n]);
for i=1:n
    Xs(:,:,i) = Xmu;
    for j=1:k
        Xs(:,:,i) = Xs(:,:,i) + P(:,:,j) * randn * Sigma(j);
    end
end
%
%
%