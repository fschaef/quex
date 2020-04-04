#! /usr/bin/env bash
bug=1908092
if [[ $1 == "--hwut-info" ]]; then
    echo "sphericalcow: $bug 0.23.5 uses --token-class without --token-class-file"
    exit
fi

tmp=`pwd`
cd $bug/ 
echo "(1) without --token-class-file"
quex --cbm -i error.qx -o Simple 

echo "(2) --token-class-file with --token-class"
quex --cbm -i error.qx -o Simple --token-class-file Otto --token-class Deutschland::Otto

echo "(3) --token-class-file without --token-class"
quex --cbm -i something.qx -o Simple --token-class-file Otto-token --token-id-type uint8_t

echo "(4) --token-class-file without argument"
quex --cbm -i error.qx -o Simple --token-class-file 

echo "(5) --token-class-file without stamping"
quex --cbm -i something.qx -o Simple --token-class-file Otto-token --token-id-type uint8_t --token-class Otto

echo "(6) --token-class-file with line_n"
quex --cbm -i something.qx -o Simple --token-class-file Otto-token --token-id-type uint8_t --token-class Otto --token-line-n-type uint32_t

echo "(7) --token-class-file with column_n"
quex --cbm -i something.qx -o Simple --token-class-file Otto-token --token-id-type uint8_t --token-class Otto --token-column-n-type uint32_t

# cleansening
rm -rf Simple  Simple.cpp Simple-token_ids Simplism
cd $tmp
