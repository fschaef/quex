#! /usr/bin/env bash
bug=3030640
if [[ $1 == "--hwut-info" ]]; then
    echo "ymarkovitch: $bug 0.50.1 Adding .hpp extension to generated headers"
    echo "CHOICES: pp, ++, xx, cc, PlainC, PlainCpp, ErrorC, ErrorCpp;"
    exit
fi

tmp=`pwd`
cd $bug/ 

case $1 in
  PlainC)
    quex -i simple.qx --language C --debug-exception -o Simple
    CC=gcc
    ext=c
    ;;
  ErrorC)
    quex -i simple.qx --language C --fes foo -o Simple # --debug-exception
    CC=
    ;;
  PlainCpp)
    quex -i simple.qx -o Simple
    CC=g++
    ext=cpp
    ;;
  ErrorCpp)
    quex -i simple.qx --fes foo -o Simple
    CC=
    ;;
  *)
    quex -i simple.qx --fes $1 -o Simple --debug-exception
    CC=g++
    ;;
esac

# Display the generated files
echo "-- generated files:"
cd Simple
ls Simple* | sort
cd ..

case $1 in
pp) ext=cpp; cp Simple/Simple.hpp Simple/Simple;;
++) ext=c++; cp Simple/Simple.h++ Simple/Simple;;
xx) ext=cxx; cp Simple/Simple.hxx Simple/Simple;;
cc) ext=cc;  cp Simple/Simple.hh Simple/Simple;;
esac

# Make sure it compiles without (linking) errors

case $CC in
   gcc) gcc -I. ../lexer.c Simple/Simple.c -o lexer; echo "--compiling/linking:"; ls lexer; rm -f lexer;;
   g++) g++ -I. ../lexer.cpp Simple/Simple.$ext -o lexer; echo "-- compiling/linking:"; ls lexer; rm -f lexer;;
esac


rm -rf Simple*

cd $tmp
