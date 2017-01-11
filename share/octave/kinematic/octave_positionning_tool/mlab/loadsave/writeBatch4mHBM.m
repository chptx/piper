function writeBatch4mHBM(nf_Batch,nf_param,nf_template,nf_Result,nf_target)

Command=['%exepath%\mHBM.exe -p ' nf_param ' -g '  '%templatepath%' nf_template ...
         ' -r ' '%resultpath%' nf_Result ' -s ' '%scanpath%' nf_target, ' -n'];

fid=fopen(nf_Batch,'w');
fprintf(fid,'%s\n','@echo off');
fprintf(fid,'%s\n','if exist "%systemroot%\syswow64\" (');
fprintf(fid,'%s\n','set exepath=x64');
fprintf(fid,'%s\n',') else (');
fprintf(fid,'%s\n','set exepath=x86');
fprintf(fid,'%s\n',')');

fprintf(fid,'%s\n','set scanpath=..\Data\Obj\');
fprintf(fid,'%s\n','set resultpath=..\mHBM\');
fprintf(fid,'%s\n','set templatepath=..\Results\FirstDeformation\');

fprintf(fid,'%s\n',Command);
fprintf(fid,'%s\n','pause');

fclose(fid);
end