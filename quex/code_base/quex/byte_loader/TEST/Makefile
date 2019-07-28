TESTS := test-FILE.exe \
	     test-FILE-ownership.exe \
	     test-FILE-ownership-cpp.exe \
	     test-OSAL.exe \
	     test-OSAL-ownership.exe \
	     test-OSAL-ownership-cpp.exe \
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

OSAL_DIR   := ./osal

FLAGS_OSAL_CPP := $(FLAGS) \
                  -I$(OSAL_DIR)/build/inc \
			      -I$(OSAL_DIR)/src/os/inc \

LINUX_SRCS     := /usr/src/linux-source-4.15.0/linux-source-4.15.0

FLAGS_OSAL     := $(FLAGS_OSAL_CPP) \
                  -Wno-int-to-pointer-cast \
		          -Wno-pointer-to-int-cast 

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

osal:
	7z x $(QUEX_PATH)/demo/C/16-OSAL-Embedded/osal-mini.7z osal

libOsalFile.a: osal
	gcc -c $(FLAGS_OSAL) $(OSAL_DIR)/src/os/posix/osfileapi.c		   -o osfileapi.o
	gcc -c $(FLAGS_OSAL) $(OSAL_DIR)/src/os/posix/osfilesys.c		   -o osfilesys.o
	gcc -c $(FLAGS_OSAL) $(OSAL_DIR)/src/os/posix/osapi.c			   -o osapi.o
	gcc -c $(FLAGS_OSAL) $(OSAL_DIR)/src/os/posix/osloader.c		   -o osloader.o
	gcc -c $(FLAGS_OSAL) $(OSAL_DIR)/src/os/posix/osnetwork.c		   -o osnetwork.o
	gcc -c $(FLAGS_OSAL) $(OSAL_DIR)/src/os/posix/ostimer.c			   -o ostimer.o
	gcc -c $(FLAGS_OSAL) $(OSAL_DIR)/src/bsp/pc-linux/src/bsp_voltab.c -o bsp_voltab.o
	ar rcs libOsalFile.a osfileapi.o osfilesys.o osapi.o osloader.o osnetwork.o ostimer.o bsp_voltab.o

test-OSAL.exe: test-OSAL.c libOsalFile.a $(MORE) 
	gcc $(FLAGS_OSAL) -DQUEX_OPTION_PLAIN_C_EXT -DQUEX_INLINE= $< $(MORE) libOsalFile.a -lpthread -lrt -ldl -o $@ 
test-OSAL-ownership.exe: test-OSAL-ownership.c libOsalFile.a $(MORE) 
	gcc $(FLAGS_OSAL) -DQUEX_OPTION_PLAIN_C_EXT -DQUEX_INLINE= $< $(MORE) libOsalFile.a -lpthread -lrt -ldl -o $@ 
test-OSAL-ownership-cpp.exe: test-OSAL-ownership-cpp.cpp libOsalFile.a $(MORE) 
	g++ $(FLAGS_OSAL_CPP) -DQUEX_OPTION_PLAIN_C_EXT -DQUEX_INLINE= $< $(MORE) libOsalFile.a -lpthread -lrt -ldl -o $@ 

OBJS += bsp_ut_voltab.o bsp_ut.o

dummy.exe: dummy.cpp $(MORE) 
	g++ $< -o $@

clean:
	rm -rf *.exe *.o tmp.* libOsalFile.a osal
