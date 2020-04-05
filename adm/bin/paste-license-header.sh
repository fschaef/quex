# PURPOSE: Insert license header wherever it is missing
#
# (C) Frank-Rene Schaefer (MIT-License)
#______________________________________________________________________________
type=$1

file_header=$(mktemp)

function insert_header { file=$1; file_header=$2
    tmpfile=$(mktemp)
    cat $header >  $tmpfile
    cat $file   >> $tmpfile
    mv  $tmpfile   $file
    echo "added licence header to: $file"
}

case $type in 
   doc)
        cat > $file_header <<"EOF"
..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..
EOF
   ;;
   py|sh|make)
        echo "Hello"
        cat > $file_header <<"EOF"
# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
EOF
        echo "Done"
   ;;
   c)
        cat > $file_header <<"EOF"
/* Project Quex (http://quex.sourceforge.net); License: MIT;
 * (C) 2005-2020 Frank-Rene Schaefer;                                         
 *____________________________________________________________________________*/
EOF
   ;;
esac

case $type in 
    doc)
       files_without_license=$(grep -m3 -oc "BY-NC-ND" . -r --include "*.rst" | grep ':0$' | cut -d: -f1)
    ;;
    py)
       files_without_license=$(grep -m3 -oc "License: MIT;" . -r --include "*.py" | grep ':0$' | cut -d: -f1)
    ;;
    sh)
       files_without_license=$(grep -m3 -oc "License: MIT;" . -r --include "*.sh" | grep ':0$' | cut -d: -f1)
    ;;
    make)
       files_without_license=$(grep -m3 -oc "License: MIT;" . -r --include "Makefile" | grep ':0$' | cut -d: -f1)
    ;;
    c)
       files_without_license=$(grep -m3 -oc "License: MIT;" . -r --include "*.[ci]" | grep ':0$' | cut -d: -f1)
    ;;
esac

for file in $files_without_license; do
    if [[ ! "$file" = *"/__init__.py" ]]; then
        insert_header $file $file_header
    fi
done

rm -f $file_header
