#! /usr/bin/env bash
bug=306
if [[ $1 == "--hwut-info" ]]; then
    echo "fschaef: $bug RE: Backslash + Space causes assertion error"
    exit
fi

tmp=`pwd`
cd $bug/ 
quex -i error-1.qx
echo
echo "--- Check that nothing else is created."
echo
ls | sort
echo

quex -i error-2.qx

echo
echo "--- Check that nothing else is created."
echo
ls | sort
echo

cd $tmp
