all: lexer

OSAL_DIR   := ./osal

FLAGS_OSAL := -I$(OSAL_DIR)/build/inc \
			  -I$(OSAL_DIR)/src/os/inc \
              -Wno-int-to-pointer-cast \
		      -Wno-pointer-to-int-cast 

CC := gcc -ggdb -c -I. -Wall -Werror $(FLAGS_OSAL) # -ffunction-sections -fdata-sections # -nodefaultlibs -nostdlib
LD := gcc -ggdb # -nostdlib # -Wl,--gc-sections,--print-gc-sections # 

# Lexer _______________________________________________________________________
#
tiny/tiny.c: tiny.qx
	quex -i tiny.qx -o tiny --language C --no-lib-std --debug-original-paths

lexer: main.o tasks.o auxiliary.o tiny.o libOsalTiny.a
	$(LD) $^ -lpthread -lrt -ldl -o $@ 

%.o: %.c tiny/tiny.c
	$(CC) $< -o $@ 

%.o: tiny/%.c
	$(CC) $< -o $@ 

%.E: %.c
	$(CC) -E $< -o $@ 

# OSAL ________________________________________________________________________
#
osal:
	7z x $(QUEX_PATH)/demo/C/16-OSAL/OSAL-file-io-only.7z osal

OSAL_OBJS := osfileapi.o osfilesys.o osapi.o osloader.o osnetwork.o ostimer.o bsp_voltab.o bsp_start.o

%.o: $(OSAL_DIR)/src/os/posix/%.c
	$(CC) -c $(FLAGS_OSAL) $^ -o $@

%.o: $(OSAL_DIR)/src/bsp/pc-linux/src/%.c
	$(CC) -c $(FLAGS_OSAL) $^ -o $@

libOsalTiny.a: osal $(OSAL_OBJS)
	ar rcs $@ $(OSAL_OBJS)

#______________________________________________________________________________
clean:
	rm -rf lexer tiny/ build *.o *.a osal
