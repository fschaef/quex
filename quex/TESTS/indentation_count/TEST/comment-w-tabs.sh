#! /usr/bin/env bash
if [[ $1 == "--hwut-info" ]]; then
    echo "Indentation counting with comments and tabulator;"
    echo "CHOICES: Back, Front, InComment, Potpourri;"
    exit
fi

qx_file=src/comment-w-tabs.qx
txt_file=data/comment-w-tabs-$1.txt
buffer_size=25

if [ "$2" == "FIRST" ] || [ -z "$2"  ]; then 
    quex --cbm -i $qx_file -o Simple --language C --debug-exception |& grep -v warning
    gcc -ggdb \
        -I.                                              \
        Simple/Simple.c                                  \
        lexer2nd.c -o lexer -DPRINT_TOKEN                \
        -DQUEX_OPTION_UT_NO_BLAH_BLAH_EXT                       \
        -DQUEX_SETTING_BUFFER_SIZE_EXT=$buffer_size          \
        -DQUEX_OPTION_ASSERTS_WARNING_MESSAGE_DISABLED_EXT
# -DQUEX_OPTION_DEBUG_SHOW_EXT \
fi

./lexer $txt_file &> tmp.txt

cat tmp.txt

if [ "$3" == "LAST" ] || [ -z "$3" ]; then 
   rm -rf ./Simple* ./lexer tmp.txt
fi

