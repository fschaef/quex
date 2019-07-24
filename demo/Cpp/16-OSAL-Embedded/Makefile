all: lexer

FLAGS_OSAL := -Iosal/build/inc \
			  -Iosal/src/os/inc \
              -Wno-int-to-pointer-cast \

CPP := g++ -ggdb -c -I. -Wall -Werror $(FLAGS_OSAL) # -ffunction-sections -fdata-sections # -nodefaultlibs -nostdlib
CC  := gcc -ggdb -c -I. -Wall -Werror -Wno-pointer-to-int-cast $(FLAGS_OSAL) # -ffunction-sections -fdata-sections # -nodefaultlibs -nostdlib
LD  := g++ -ggdb                                    # -nostdlib # -Wl,--gc-sections,--print-gc-sections # 

# Lexer _______________________________________________________________________
#
tiny/tiny.cpp: tiny.qx
	quex -i tiny.qx -o tiny --tiny-stdlib # --debug-original-paths 

lexer: main.o tasks.o auxiliary.o tiny.o libOsalTiny.a
	$(LD) $^ -lpthread -lrt -ldl -o $@ 

%.o: %.cpp osal tiny/tiny.cpp
	$(CPP) $< -o $@ 

%.o: tiny/%.cpp       osal 
	$(CPP) $< -o $@ 

%.E: %.cpp tiny/tiny.cpp osal
	$(CPP) -E $(FLAGS_OSAL) $< -o $@ 

tiny.E: tiny/tiny.cpp osal
	$(CPP) -E $(FLAGS_OSAL) $< -o $@ 

# OSAL ________________________________________________________________________
# (is compiled as 'C' code!)
osal:
	7z x ../../C/16-OSAL-Embedded/osal-mini.7z -o./

OSAL_OBJS := osfileapi.o osfilesys.o osapi.o osloader.o osnetwork.o \
             ostimer.o bsp_voltab.o bsp_start.o

osal/src/os/posix/osfileapi.c:          osal
osal/src/os/posix/osfilesys.c:          osal
osal/src/os/posix/osapi.c:              osal
osal/src/os/posix/osloader.c:           osal
osal/src/os/posix/osnetwork.c:          osal
osal/src/os/posix/ostimer.c:            osal
osal/src/bsp/pc-linux/src/bsp_start.c:  osal
osal/src/bsp/pc-linux/src/bsp_voltab.c: osal

%.o: osal/src/os/posix/%.c 
	$(CC) -c $(FLAGS_OSAL) $< -o $@

%.o: osal/src/bsp/pc-linux/src/%.c 
	$(CC) -c $(FLAGS_OSAL) $< -o $@

libOsalTiny.a: osal $(OSAL_OBJS)
	ar rcs $@ $(OSAL_OBJS)

#______________________________________________________________________________
clean:
	rm -rf lexer build *.o *.a osal *.E tiny
