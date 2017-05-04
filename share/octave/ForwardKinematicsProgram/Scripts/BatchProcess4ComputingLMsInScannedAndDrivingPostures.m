sbj={'CCTs635', '687', '693', '695', '709', '712'};
for i_sbj = 1:length(sbj)
    CreatePersonalizedPiperModel(sbj{i_sbj})
    RepositionSkeletonByDK(sbj{i_sbj})
end