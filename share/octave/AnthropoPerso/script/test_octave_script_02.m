arg_list = argv()
fid = fopen(arg_list{1},'w')
%  TODO check argument type, return an error if not a number
res = "You cant see california without Marlon Brando's eyes"
fprintf(fid,"%s\n", res)
fclose(fid)
