#! /usr/bin/env bash

case $1 in
    --hwut-info)
        echo "Command '\\run' in section 'define';"
        ;;

    *)
        quex -i run-command.qx 
        ;;
esac
