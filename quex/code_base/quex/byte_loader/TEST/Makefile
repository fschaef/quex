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
	     test-wstream.exe \
	     test-wstream-ownership-cpp.exe \
		 segmented-input.exe

FLAGS    :=  -ggdb -Wall -Werror \
   	         -DTEST_FILE_SIZE=100 \
			 -DQUEX_NAMESPACE_MAIN_CLOSE='' \
			 -DQUEX_NAMESPACE_MAIN_OPEN='' \
			 -DQUEX_OPTION_ASSERTS \
			 -I$(HWUT_PATH)/support/C \
			 -I$(QUEX_PATH)/quex/code_base \
			 -I$(QUEX_PATH)/quex/code_base/TEST \
			 -I$(QUEX_PATH)/quex/code_base/TESTS \
			 -I.

MORE := basic_functionality.c initial_position.c

all: $(TESTS)

hwut-info:
	@echo $(TESTS)

test-%.exe: test-%.c $(MORE) 
	gcc $(FLAGS) -DQUEX_OPTION_PLAIN_C_EXT -DQUEX_INLINE= $< $(MORE) -o $@

test-%.exe: test-%.cpp $(MORE) 
	g++ $(FLAGS) -DQUEX_INLINE=inline $< $(MORE) -o $@

segmented-input.exe: segmented-input.c 
	gcc $(FLAGS) -DQUEX_OPTION_PLAIN_C_EXT -DQUEX_INLINE= $< -o $@

clean:
	rm -f *.exe
	rm -f tmp.*
