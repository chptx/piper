arg_list = argv();

print atg_list;

systemPath = arg_list{1};
srcposture = str2double(arg_list{2});
trgtposture = str2double(arg_list{3});
alpha = str2double(arg_list{4});
outdirusr = arg_list{5};

pkg load io

[systemref, splineref, splineParameters] = initialPositioning_light_wp3(systemPath);
spineTransformationcs_wp3(srcposture, trgtposture, alpha, systemref, splineref, splineParameters, outdirusr);