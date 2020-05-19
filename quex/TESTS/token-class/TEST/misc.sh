#! /usr/bin/env bash
if [[ $1 == "--hwut-info" ]]; then
    echo "Miscellaneous Sample Runs"
    echo "CHOICES:  empty, no-namespace, double-colon, token, errors, no-take-text;"
    exit
fi

if [[ "$1" == "errors" ]]; then
    echo "Missing repetition_n configuration -------------------------"
    echo
    make error-none 2>&1
    echo
    echo "A bad repetition_n configuration -------------------------"
    echo
    make error-bad 2>&1
    exit
fi

quex -i token_type-$1.qx -o Simple --nts

if [[ $1 == "no-namespace" ]]; then
    grep -e QToken Simple/Simple-token
    ## echo "#redo rm"
    rm -rf Simple*
fi
