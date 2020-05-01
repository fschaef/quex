#! /usr/bin/env bash
bug=305
if [[ $1 == "--hwut-info" ]]; then
    echo "fschaef: $bug run command fails in special case"
    exit
fi

tmp=`pwd`
cd $bug/ 
bash run.sh
cd $tmp
