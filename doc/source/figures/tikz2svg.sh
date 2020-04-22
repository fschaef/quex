# Script for Quex; http://quex.sourceforge.net
# Documentation License: Creative Commons BY-NC-ND
# (C) 2020 Frank-Rene Schaefer; 
#_____________________________________________________________________________
if [ "$1" = "clean" ]; then
    rm -f *.aux *.dvi *.log 
    for file in *-source.tex; do
        fileStem=${file%%-source.tex}
        rm -f $fileStem.svg
    done
    for file in *-source-via-pdf.tex; do
        fileStem=${file%%-source-via-pdf.tex}
        rm -f $fileStem.svg
    done
    echo "clean"
    exit
fi

for file in *-source.tex; do
    fileStem=${file%%-source.tex}
    latex    $file                                      >& /dev/null
    dvisvgm  ${file%.*}.dvi -o $fileStem.svg --no-fonts >& /dev/null
    echo "$(ls $file) -> $(ls $fileStem.svg)"
done

# For some files, 'dvisvgm' does not work properly, so: -> pdf -> svg
for file in *-source-via-pdf.tex; do
    fileStem=${file%%-source-via-pdf.tex}
    latex    $file                           >& /dev/null
    dvipdf   ${file%.*}.dvi                  >& /dev/null
    pdf2svg  ${file%.*}.pdf $fileStem.svg    >& /dev/null
    echo "$(ls $file) -> ${file%.*} -> $(ls $fileStem.svg)"
done

rm -f *.aux *.dvi *.log
