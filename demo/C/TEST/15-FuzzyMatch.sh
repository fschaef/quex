#! /usr/bin/env bash
source ../../TEST/build-and-run.sh

hwut_info $1 \
    "15-FuzzyMatch: Fuzzy match with Levenshtein and Pseudo-Damerau;\n" \
    "CHOICES:  dna_statistics, spelling, vowel_tolerance;\n" 

choice=$1

pushd ../15-FuzzyMatch >& /dev/null

$QUEX_PATH/TEST/call-make.sh clean   $choice 
case $choice in 
    dna_statistics)
        $QUEX_PATH/TEST/valgrindi.sh tmp.txt ./$choice dna-sample.txt
        cat tmp.txt; rm -f tmp.txt
        ;;
    spelling)
        $QUEX_PATH/TEST/valgrindi.sh tmp.txt ./$choice spelling.txt
        cat tmp.txt; rm -f tmp.txt
        ;;
    vowel_tolerance)
        $QUEX_PATH/TEST/valgrindi.sh tmp.txt ./$choice vowel-arabic.txt
        $QUEX_PATH/TEST/valgrindi.sh tmp.txt ./$choice vowel-less-arabic.txt
        cat tmp.txt; rm -f tmp.txt
        ;;
esac

popd >& /dev/null
