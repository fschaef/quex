# PURPOSE: Building applications for massive seek&tell tests on the Buffer-seek.
#          
# Buffer seeking sets the 'read_p' to a specific character index. It includes
# loading the required content into the buffer's engine. The test depends on
# the size of a character and the fallback number (number of characters left
# in front, to prevent permanent backward loading).
#
# The files in this directory check on different filler types. They do not
# check on different byte-loader types. Byte-loading is extensively tested
# elsewhere.
# 
# QUEX_TYPE_LEXATOM and QUEX_SETTING_BUFFER_FALLBACK_N are controlled
# at compile time. Thus, to variate those two, different test object files 
# must be build from ONE source file. Therefore, for each combination a rule
# exists that produces the object file. Rules follow the scheme:
#
#              %-SIZE-FALLBACK_.exe: %.cpp
#
# with SIZE as sizeof(QUEX_TYPE_LEXATOM) and FALLBACK_ as the value of 
# QUEX_SETTING_BUFFER_FALLBACK_N.
#
# (C) Frank-Rene Schaefer
#______________________________________________________________________________
.SECONDARY:

TESTS := \
	     $(foreach S, 1 2 4, test-Plain-$(S).exe) \
	     $(foreach S, 1 2 4, test-Converter-$(S).exe) \
	     test-Plain-wiostream-wchar_t.exe \
	     $(foreach S, 1 2 4, test-Converter-StrangeStream-$(S).exe)

DEFS := -DQUEX_OPTION_ASSERTS \
	    -DQUEX_SETTING_LEXATOM_LOADER_CONVERTER_BUFFER_SIZE_EXT=7 \
        -DQUEX_SETTING_BUFFER_FILLER_SEEK_TEMP_BUFFER_SIZE_EXT=5 

# -DUNIT_TEST_POSITIONING_TEST_N=128 

INCLUDES   := -I. -I$(HWUT_PATH)/support/C -I../../../../ -I../../../../TESTS

SIZE_1     := -DQUEX_TYPE_LEXATOM_EXT=uint8_t
SIZE_2     := -DQUEX_TYPE_LEXATOM_EXT=uint16_t
SIZE_4     := -DQUEX_TYPE_LEXATOM_EXT=uint32_t
SIZE_WC    := -DQUEX_TYPE_LEXATOM_EXT=wchar_t

CFLAGS := -ggdb -Wall -Werror $(INCLUDES) $(DEFS) basic_functionality.c
# -fsanitize=address 
CC     := gcc $(CFLAGS) -DQUEX_OPTION_PLAIN_C_EXT # -pg -fprofile-arcs
CCP    := g++ $(CFLAGS) 

XLIBS := $(shell pkg-config --libs --cflags icu-uc icu-io) 

all: $(TESTS)

hwut-info:
	@echo $(TESTS)

hwut-end: clean

# RULES _______________________________________________________________________
#

%-wchar_t.exe: %.cpp basic_functionality.c  
	$(CCP) $(SIZE_WC) $< $(XLIBS) -o $@

%-1.exe: %.c basic_functionality.c
	$(CC) $(SIZE_1) $< $(XLIBS) -o $@
%-2.exe: %.c basic_functionality.c
	$(CC) $(SIZE_2) $< $(XLIBS) -o $@
%-4.exe: %.c basic_functionality.c
	$(CC) $(SIZE_4) $< $(XLIBS) -o $@

%-1.exe: %.cpp basic_functionality.c
	$(CCP) $(SIZE_1) $< $(XLIBS) -o $@
%-2.exe: %.cpp basic_functionality.c
	$(CCP) $(SIZE_2) $< $(XLIBS) -o $@
%-4.exe: %.cpp basic_functionality.c
	$(CCP) $(SIZE_4) $< $(XLIBS) -o $@

clean: 
	rm -rf $(TESTS) 
	rm -rf *-gen.[ch]
	rm -rf *-gen.[ch].[ch]   # some unattended build results ...
	rm -rf *.exe
