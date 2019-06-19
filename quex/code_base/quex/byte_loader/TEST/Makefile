TESTS := test-FILE.exe \
	     test-FILE-ownership.exe \
	     test-FILE-ownership-cpp.exe \
	     test-POSIX.exe \
	     test-POSIX-ownership.exe \
	     test-POSIX-ownership-cpp.exe \
	     test-Memory.exe \
	     test-Memory-ownership.exe \
	     test-Memory-ownership-cpp.exe \
	     test-stream.exe \
	     test-stream-ownership-cpp.exe \
		 segmented-input.exe

FLAGS_CORE := -ggdb -Wall -Werror \
			  -DQUEX_NAMESPACE_MAIN_CLOSE='' \
			  -DQUEX_NAMESPACE_MAIN_OPEN='' \
			  -DQUEX_OPTION_ASSERTS \
			  -I$(HWUT_PATH)/support/C \
			  -I$(QUEX_PATH)/quex/code_base \
			  -I$(QUEX_PATH)/quex/code_base/TEST \
			  -I$(QUEX_PATH)/quex/code_base/TESTS \
			  -I.

FLAGS      := $(FLAGS_CORE) -DTEST_FILE_SIZE=100 

MORE := basic_functionality.c initial_position.c

all: $(TESTS)

hwut-info:
	@echo $(TESTS)

test-%.exe: test-%.c $(MORE) 
	gcc $(FLAGS) -DQUEX_OPTION_PLAIN_C_EXT -DQUEX_INLINE= $< $(MORE) -o $@

test-%.exe: test-%.cpp $(MORE) 
	g++ $(FLAGS) -DQUEX_INLINE=inline $< $(MORE) -o $@

test-wstream.exe: test-wstream.cpp $(MORE) 
	g++ $(FLAGS_CORE) -DQUEX_INLINE=inline $< $(MORE) -o $@ -DTEST_FILE_GRANULARITY='(sizeof(wchar_t))' -DTEST_FILE_SIZE=36348

segmented-input.exe: segmented-input.c 
	gcc $(FLAGS) -DQUEX_OPTION_PLAIN_C_EXT -DQUEX_INLINE= $< -o $@

dummy.exe: dummy.cpp $(MORE) 
	g++ $< -o $@

clean:
	rm -f *.exe
	rm -f tmp.*
