#! /usr/bin/env bash
bug=307
if [[ $1 == "--hwut-info" ]]; then
    echo "fschaef: $bug Assertion on define lexeme command"
    exit
fi

tmp=`pwd`
cd $bug/ 

quex -i test.qx --debug-exception

cd $tmp
