#! /usr/bin/env bash
qx_file=$1
choice=$2

file_stem=${qx_file%.*}
application=$file_stem.exe

if [[ $choice == "--hwut-info" ]]; then
    head -n 1 $qx_file
    echo "CHOICES: $(awk 'BEGIN{FS="-"} /---/ { if($1) { print($1); } }' $qx_file | tr '\n' ',');" | sed -e 's/,;/;/g'
    echo "HAPPY: 0x0000|0xFFFF;"
    exit
fi

qx_file_choice=$(mktemp)
awk -v choice=$choice 'BEGIN{flush=0;}  /^---/ {flush=0;} { if( match($0, "^" choice "-") != 0 ) { flush=1; } else if(flush) { print $0; } }' $qx_file > $qx_file_choice
quex -i $qx_file_choice -s 20 --debug-exception

rm $qx_file_choice

