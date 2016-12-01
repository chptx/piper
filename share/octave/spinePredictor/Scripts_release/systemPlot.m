function systemPlot(system,alpha)
% Plot a system=[{O}{X}{Y}{Z}] with a scaling factor alpha.

    c = ['-r';'-g';'-b'];
    for i=1:size(system,1)
        for j=2:4
            X = [system{i}(1,1) system{i}(1,1)+alpha*system{i}(j,1)];
            Y = [system{i}(1,2) system{i}(1,2)+alpha*system{i}(j,2)];
            Z = [system{i}(1,3) system{i}(1,3)+alpha*system{i}(j,3)];
            plot3(X,Y,Z,c(j-1,:),'LineWidth',2);
        end
    end
end