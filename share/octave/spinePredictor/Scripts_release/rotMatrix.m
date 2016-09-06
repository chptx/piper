function R = rotMatrix(systemOrig,systemTarget)
% Returns a rotation matrix needed to transform systemOrig in systemTarget.
    R = [systemTarget(2,:);systemTarget(3,:);systemTarget(4,:)]'*[systemOrig(2,:);systemOrig(3,:);systemOrig(4,:)];
end