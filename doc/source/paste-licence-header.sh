# PURPOSE: Insert documentation header wherever it is missing.
#
# (C) Frank-Rene Schaefer (MIT-License)
#______________________________________________________________________________

function insert_header_text { original_file=$1;
cat << \
________________________________________________________
..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

________________________________________________________

cat $original_file
}

function insert_header { file=$1;
    cp      $file $file--copy4insertHeader.rst
    insert_header_text $file--copy4insertHeader.rst > $file
    echo "added licence header to: $file"
    rm -f $file--copy4insertHeader.rst
}

files_without_license=$(grep -oc "BY-NC-ND" . -r --include "*.rst" | grep ':0$' | cut -d: -f1)
for file in $files_without_license; do
    insert_header $file
done
