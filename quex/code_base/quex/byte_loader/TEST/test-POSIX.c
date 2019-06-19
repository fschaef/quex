/* PURPOSE: See comment in file 'basic_functionality.c'                      */
#include <basic_functionality.h>
#include "test_c/lib/quex/byte_loader/ByteLoader_POSIX"
#include "test_c/lib/quex/byte_loader/ByteLoader_POSIX.i"
#include "test_c/lib/quex/byte_loader/ByteLoader.i"
#include "test_c/lib/quex/MemoryManager.i"
#include <hwut_unit.h>

int
main(int argc, char** argv)
{
    quex_ByteLoader*  me;
    hwut_info("ByteLoader_POSIX: Seek, tell, and load;\n"
              "CHOICES: basic, init-pos;");

    hwut_verify(quex_ByteLoader_POSIX_new_from_file_name("not-existing-file.txt") == (quex_ByteLoader*)0);
    hwut_verify(quex_ByteLoader_POSIX_new(-1) == (quex_ByteLoader*)0);
    me = quex_ByteLoader_POSIX_new_from_file_name("test.txt");

    hwut_if_choice("basic")    verify_basic_functionality(me, E_TestFileID_test_txt);
    hwut_if_choice("init-pos") initial_position(me, 100);

    me->destruct(me);
    quex_MemoryManager_free(me, E_MemoryObjectType_BYTE_LOADER);

    return 0;
}

