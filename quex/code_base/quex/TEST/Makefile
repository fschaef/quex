INCLUDE := -I. -I../../TESTS/ -I$(HWUT_PATH)

TESTS := test-tiny-stdlib.exe \
         test-tiny-stdlib-malloc.exe \
         test-tiny-stdlib-realloc.exe \
         test-tiny-stdlib-malloc-scenarios.exe

all: $(TESTS)

hwut-info:
	@echo $(TESTS)

%.exe: %.c ut/tiny_stdlib
	gcc -ggdb -Werror -Wall $(INCLUDE) -DQUEXLIB_OPTION_PRINT_POOL_EXT $< malloc_print.c common.c -o $@

ut/tiny_stdlib: ../tiny_stdlib ../tiny_stdlib.i
	python3 ../../TESTS/code_base_instatiation.py \
           --specify TestAnalyzer ut ../tiny_stdlib ../tiny_stdlib.i ../types.h \
           --lang-C --tiny-stdlib
	mkdir  ut/lib/quex -p
	mv     ut/types.h ut/lib/quex/types.h

clean:
	rm -rf *.o *.exe *.tmp *~ ut/*
