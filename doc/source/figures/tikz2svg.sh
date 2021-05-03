# Script for Quex; http://quex.sourceforge.net
# Documentation License: Creative Commons BY-NC-ND
# (C) 2020 Frank-Rene Schaefer; 
#_____________________________________________________________________________
if [ "$1" = "clean" ]; then
    rm -f *.aux *.dvi *.log 
    for file in *-source.tex; do
        output=${file%%-source.tex}.svg
        rm -f $output
    done
    for file in *-source-via-pdf.tex; do
        output=${file%%-source-via-pdf.tex}.svg
        rm -f $output
    done
    echo "clean"
    exit
fi

function create_via_dvi_svg { local file=$1; local output_file=$2;
    ls $file

    latex    $file                                      >& /dev/null
    ls ${file%.*}.dvi

    dvisvgm  ${file%.*}.dvi -o $output_file --no-fonts >& /dev/null
    ls $output_file
    echo "[DONE]       $output_file"
}

function create_via_dvi_pdf_svg { local file=$1; local output_file=$2;
    ls $file

    latex    $file                        >& /dev/null
    ls ${file%.*}.dvi

    dvipdf   ${file%.*}.dvi               >& /dev/null
    ls ${file%.*}.pdf

    pdf2svg  ${file%.*}.pdf $output_file  >& /dev/null
    ls $output_file
    echo "[DONE]       $output_file"
}

for file in *-source.tex; do
    output=${file%%-source.tex}.svg

    if [ ! -f "$output" -o "$output" -ot "$file" ]; then
        create_via_dvi_svg $file $output
    else
        echo "[UP-TO-DATE] $output"
    fi
done

# For some files, 'dvisvgm' does not work properly, so: -> pdf -> svg
for file in *-source-via-pdf.tex; do
    output=${file%%-source-via-pdf.tex}.svg

    if [ ! -f "$output" -o "$output" -ot "$file" ]; then
        create_via_dvi_pdf_svg $file $output
    else
        echo "[UP-TO-DATE] $output"
    fi
done

rm -f *.aux *.dvi *.log
