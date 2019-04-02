#! /usr/bin/env bash
# 
# PURPOSE: Compares Build Results of the C and C++ Demo Applications.
#
# Compare the build results of Makefile-s and CMakeLists.txt-files.
# Both must produce the exact same applications.
#
# (C) Frank-Rene Schaefer
#______________________________________________________________________________
source helper.sh

choices_list=$(cd $(dirname $0)/../C; ls [0-9][0-9]* -d | sort | tr '\n' ',')
hwut_info $1 \
    "Demo Consistency: Same build results Makefile vs. CMakeLists.txt;\n" \
    "CHOICES: $choices_list;\n" \
    "HAPPY: [0-9]+;"

function find_executables {
    for file in $(find  -maxdepth 1 -type f -executable); do
        basename $file
    done | sort -bd | tr '\n' ' '
}

function compare_build_results { local directory=$1
    pushd $directory         >& /dev/null
    make $(find_executables) >& /dev/null
    make all -j 1024         >& /dev/null
    MAKE_results=$(find_executables)

    rm -rf build
    mkdir build  >& /dev/null
    cd build     >& /dev/null
    cmake ..     >& /dev/null
    make -j 1024 >& /dev/null
    CMAKE_results=$(find_executables)
    
    if [[ "$MAKE_results" != "$CMAKE_results" ]]; then
        echo "[FAIL] $directory"
        echo "       ($MAKE_results) <-> ($CMAKE_results)" 
    else
        good=true
        for app in $CMAKE_results; do
            if [[ -z "$(diff $app ../$app)" ]]; then
                echo "   [FAIL] $directory"
                echo "          $app <-> ../$app"
                good=false
            fi
        done
        if [[ "$good" = "true" ]]; then
            echo "   [OK]   $directory ($CMAKE_results)"
        fi
    fi
    popd  >& /dev/null
}

choice=$1
count=0

for language in C Cpp; do
    subdir=$language
    pushd ../$subdir >& /dev/null
    echo "Language: $language"
    make clean >& /dev/null
    compare_build_results $(basename $choice); 
    popd >& /dev/null
done

echo "<terminated $count>"
