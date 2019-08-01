#! /usr/bin/env bash
source ../../TEST/build-and-run.sh

hwut_info $1 \
    "16-OSAL-Embedded: Lexical analysis in an OSAL environment;\n" \

pushd ../16-OSAL-Embedded >& /dev/null

$QUEX_PATH/TEST/call-make.sh clean lexer

tmp=$(mktemp)
# NOTE: It was not possible to implement memory leak check, due to 
#       some issues with dynamic loading and threads in OSAL.
./lexer > $tmp
sort $tmp
rm $tmp

popd >& /dev/null
