all: tolerant

tolerant: lexer.c diacritics.qx
	quex -i diacritics.qx --encoding utf8 -o TolerantLex --language C
	$(LD) $< diacritic/Tolerant.c -o $@
	
clean:
	rm -rf diacritic 
