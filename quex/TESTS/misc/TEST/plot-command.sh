#! /usr/bin/env bash

case $1 in
    --hwut-info)
        echo "Command '\\plot' in section 'define';"
        echo "HAPPY: [0-9]+;"
        ;;

    *)
        file_stem_list="X Xh Xd Xc tmp-f tmp-fh tmp-fd tmp-fc"

        for file_stem in $file_stem_list; do
            file=$file_stem.dot
            rm $file
        done

        quex -i plot-command.qx >& /dev/null
        for file_stem in $file_stem_list; do
            file=$file_stem.dot
            echo $(cat $file | grep node | wc | awk '{ print $1; }') "nodes in" $file
        done

        for file_stem in $file_stem_list; do
            file=$file_stem.dot
            rm $file
        done
        ;;
esac
