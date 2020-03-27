#! /usr/bin/env bash

if [[ $1 == "--hwut-info" ]]; then
    echo "Check that 'chr()' is not used."
    echo "HAPPY: py:[0-9]+:;"
    exit
fi

echo "The function 'chr()' has problems with surogates. Not so the alternative"
echo "'quex_chr()'. Make sure, that 'chr' is only used in the implementation of"
echo "the latter."
pushd $QUEX_PATH/quex >& /dev/null
tmp_file=$(mktemp)
grep -sHIne '\bchr(' . -r --exclude-dir "TEST*" --include "*.py" > $tmp_file
bash $QUEX_PATH/TEST/quex_pathify.sh $tmp_file | sort 

rm -f $tmp_file
popd >& /dev/null
