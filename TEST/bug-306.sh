#! /usr/bin/env bash
bug=306
if [[ $1 == "--hwut-info" ]]; then
    echo "fschaef: $bug RE: Backslash + Space causes assertion error"
    exit
fi

tmp=`pwd`
cd $bug/ 
quex -i error-1.qx

quex -i error-2.qx
cd $tmp
