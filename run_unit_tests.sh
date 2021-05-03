# PURPOSE: Run all unit tests orchastrated by 'GNU parallel'
#
# AUTHOR: Frank-Rene Schaefer
# LICENSE: MIT
#______________________________________________________________________________
job_n=$1
extra_flag=$2
if [ -z "$job_n" ]; then
    job_n='-1'
fi
bash ./adm/bin/development-setup.sh
hwut make clean

tmp_file=$(mktemp)

# Put large jobs in front (found by 'hwut time')
big_jobs='./TEST ./demo/C/TEST ./demo/Cpp/TEST ./quex/code_base/buffer/TESTS/navigation/TEST ./quex/engine/state_machine/algebra/TESTS/fundamental_laws/TEST ./quex/TESTS/misc/TEST ./quex/engine/state_machine/algebra/TESTS/additional_laws/TEST'
avoided_mutex="./demo/TEST"
echo $big_jobs | tr ' ' '\n' >> $tmp_file
    
regex=$(echo $big_jobs $avoided_mutex | sed -e 's/\./\\./g; s/ /\\|/g;')

find -name TEST -type d | grep -v "$regex" >> $tmp_file

# Instead of using a semaphore with 'demo/*/TEST';
# apply the demo/TEST after all 
echo $avoided_mutex >> $tmp_file

cat $tmp_file | parallel --jobs $job_n "cd {}; hwut $extra_flag" 
rm -f $tmp_file

hwut i > unit_test_results.txt

# And nicely in colors ...
hwut i

