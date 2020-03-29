#! /usr/bin/env bash
#
# PURPOSE: Ensure that all required comments are generated.
#

case $1 in
    --hwut-info)
        echo "Test code comments;"
        echo "HAPPY: [0-9]+;"
        ;;

    *)
        quex --cbm -i comment.qx --odir WithOut 
        quex --cbm -i comment.qx --odir With   \
             --comment-state-machine \
             --comment-mode-patterns \
             --comment-transitions   \
             --debug-exception
        # awk NF => print only non-empty lines
        grep -ve '^# *line' With/Lexer.cpp    | grep -ve '^#include' | awk NF > tmp1.txt
        grep -ve '^# *line' WithOut/Lexer.cpp | grep -ve '^#include' | awk NF > tmp2.txt
        ## wc With/Lexer.cpp WithOut/Lexer.cpp tmp1.txt tmp2.txt
        diff tmp1.txt tmp2.txt | grep '^ *<'
        rm -rf With* tmp1.txt tmp2.txt
        ;;
esac
