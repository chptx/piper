arg_list = argv()
fid = fopen(arg_list{1},'w')
%  TODO check argument type, return an error if not a number
res = str2num(arg_list{2}) + str2num(arg_list{3})
fprintf(fid,"%d\n", res)
fclose(fid)
