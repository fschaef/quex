# Script for Quex; http://quex.sourceforge.net
# Documentation License: Creative Commons BY-NC-ND
# (C) 2020 Frank-Rene Schaefer; 
#_____________________________________________________________________________
for file in *-source.tex; do
    fileStem=${file%%-source.tex}
    latex    $file                                            >& /dev/null
    dvisvgm  $fileStem-source.dvi -o $fileStem.svg --no-fonts >& /dev/null
    echo "$(ls $file) -> $(ls $fileStem.svg)"
done

rm *.aux *.dvi *.log
