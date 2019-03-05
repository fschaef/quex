#! /usr/bin/env bash
qx_file=$1
application=${qx_file%.*}.exe
choice=$2

if [[ $choice == "--hwut-info" ]]; then
    head -n2 $qx_file | cut -b4-
    exit
fi

if [ "$3" == "FIRST" ] || [ -z "$3"  ]; then 
    rm -f $application
    make $application >& /dev/null
    echo "##MADE"
fi

# Not 'valgrind', used '-fsanitize=address'
# export LSAN_OPTIONS=verbosity=1:log_threads=1
echo $application $choice
./$application $choice &> tmp.txt

if [[ "$(basename $application) $choice" = "trivial.exe MATCHER" ]]; then
    source $QUEX_PATH/TEST/quex_pathify.sh tmp.txt \
           | awk 'BEGIN { last=""; } !/^#/ && /X/ { print $1 " \"_\" after " last; } ! /X/ { last=$3 " " $4; }'
elif [[ "$(basename $application) $choice" = "trivial.exe INDENTATION" ]]; then
    source $QUEX_PATH/TEST/quex_pathify.sh tmp.txt 
else
    source $QUEX_PATH/TEST/quex_pathify.sh tmp.txt \
           | awk '!/^#/ && /X/ { print $0; } '
fi

if [ "$4" == "LAST" ] || [ -z "$4" ]; then 
    make clean >& /dev/null
fi
