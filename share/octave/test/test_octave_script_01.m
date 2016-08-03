printf "Hello world ! I was called with these arguments: \n"
arg_list = argv();
for i = 1:nargin
  printf (" %s", arg_list{i});
endfor
printf "\n"
