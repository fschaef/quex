#! /usr/bin/env bash
bug=304
if [[ $1 == "--hwut-info" ]]; then
    echo "jdudkiewicz: $bug ISO C++17 does not allow 'register' storage class spec"
    exit
fi

tmp=`pwd`
cd $bug/ 
bash run.sh
cd $tmp
