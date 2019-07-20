unzip  osal-master.zip
mv     osal-master osal
cd     osal
source setvars.sh

pushd  ./src/bsp/pc-linux/make 
    # Ensure that '_HAVE_STDINT_' is set as compile option!
    awk    '! /TARGET_DEFS/ { print; next; } { print $0 " -D_HAVE_STDINT_"; }' compiler-opts.mak  > tmp.txt
    mv     tmp.txt compiler-opts.mak
popd

cd   build
make config
make 

# Remove the '# 233' line number pragmas that redirect the debugger to strange places
for file in $(find -name "*.[ch]"); do grep -v "# [0-9]" $file > $file.tmp; mv $file $file.tmp; done
