/* PURPOSE: See comment in file 'basic_functionality.c'                      */
#include <basic_functionality.h>
#include "test_c/lib/quex/byte_loader/ByteLoader_FILE"
#include "test_c/lib/quex/byte_loader/ByteLoader_FILE.i"
#include "test_c/lib/quex/byte_loader/ByteLoader.i"
#include "test_c/lib/quex/MemoryManager.i"
#include <hwut_unit.h>

int
main(int argc, char** argv)
{
    quex_ByteLoader*  me;
    hwut_info("ByteLoader_FILE: Seek, tell, and load;\n"
              "CHOICES: basic, init-pos;");

    hwut_verify(quex_ByteLoader_FILE_new_from_file_name("not-existing-file.txt") == (quex_ByteLoader*)0);
    hwut_verify(quex_ByteLoader_FILE_new(NULL, false) == (quex_ByteLoader*)0);
    me = quex_ByteLoader_FILE_new_from_file_name("test.txt");

    hwut_if_choice("basic")    verify_basic_functionality(me, E_TestFileID_test_txt);
    hwut_if_choice("init-pos") initial_position(me, 100);

    quex_ByteLoader_delete(&me);

    return 0;
}

