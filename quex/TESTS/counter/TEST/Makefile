all: trivial.exe

%.exe: %.qx lexer.c
	quex -i $< --language C -o Lexer
	gcc -ggdb -I. lexer.c Lexer/Lexer.c -o $@ # -DQUEX_OPTION_DEBUG_SHOW_EXT

clean:
	rm -rf *.exe Lexer *~ tmp.* *.sw[op]
