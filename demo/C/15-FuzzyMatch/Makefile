all: vowel_tolerance dna_statistics spelling

vowel_tolerance: vowel_tolerance.c vowel_tolerance.qx
	quex -i vowel_tolerance.qx --encoding utf8 -o TolerantLex --language C
	gcc -I. $< TolerantLex/TolerantLex.c -o $@
	
dna_statistics: dna.c dna.qx
	quex -i dna.qx -o DnaLex --language C
	gcc -I. $< DnaLex/DnaLex.c -o $@ -ggdb

spelling: spelling.c spelling.qx
	quex -i spelling.qx -o SpellLex --language C
	gcc -I. $< SpellLex/SpellLex.c -o $@ -ggdb
	
clean:
	rm -rf tolerant TolerantLex dna_statistics DnaLex spelling SpellLex
