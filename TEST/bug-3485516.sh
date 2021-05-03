#! /usr/bin/env bash
bug=3485516
if [[ $1 == "--hwut-info" ]]; then
    echo "clemwang: $bug 0.60.1 0.60.1 Exception Handling Disorder"
    echo "CHOICES: normal, only-eof;"
    exit
fi

tmp=`pwd`
cd $bug/ 
case $1 in
  normal) file=uuu.qx;;
  *)      file=uuu-with-eof.qx;;
esac
quex --cbm -i $file -o UuuLexer --token-id-prefix UUU_TKN_ 2>&1
rm -rf UuuLexer
cd $tmp
