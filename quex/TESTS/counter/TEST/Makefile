all: trivial.exe

%.exe: %.qx lexer.c
	quex -i $< --language C -o Lexer
	gcc -I. lexer.c Lexer/Lexer.c -o $@

clean:
	rm -rf *.exe Lexer *~ tmp.* *.sw[op]
