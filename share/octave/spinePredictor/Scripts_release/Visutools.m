system = csfile2system(pathToCSFile);
figure()
hold on
systemPlot(system0,20)
view(3)
axis equal
systemPlot(system0,20)

plot3(Q(:,1),Q(:,2),Q(:,3),'LineWidth',2)
plot3(Qt(:,1),Qt(:,2),Qt(:,3),'LineWidth',2)
plot3(Qtransf(:,1),Qtransf(:,2),Qtransf(:,3),'LineWidth',2)