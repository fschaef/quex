#! /usr/bin/env bash

case $1 in
    --hwut-info)
        echo "Command '\\lexemes' in section 'define';"
        ;;

    *)
        quex -i lexemes-command.qx 
        ;;
esac
