#! /usr/bin/env bash
bug=303
if [[ $1 == "--hwut-info" ]]; then
    echo "jdudkiewicz: $bug Quex generates header that includes itself without guard"
    exit
fi

tmp=`pwd`
cd $bug/ 
make all >& tmp.txt
cat tmp.txt | awk '(/[Ww][Aa][Rr][Nn][Ii][Nn][Gg]/ || /[Ee][Rr][Rr][Oo][Rr]/) && ! /ASSERTS/ '
rm tmp.txt

echo "(*) Generated files"
ls zs* | sort

# cleansening
make clean >& /dev/null
cd $tmp
