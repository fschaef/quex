#! /usr/bin/env bash
# PURPOSE: Run an application with valgrind supervision!
#
# At the end of the run the valgrind result is printed.
#______________________________________________________________________________
if [ "$2" = "--hwut-info" ]; then
    ./$@
else
    tmp_file=$(mktemp)
    $QUEX_PATH/TEST/valgrindi.sh $tmp_file $@
    echo
    cat $tmp_file 
fi
