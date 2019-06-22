/* PURPOSE: See comment in file 'basic_functionality.c'                      */
#include <basic_functionality.h>
#include "test_c/lib/quex/byte_loader/ByteLoader_OSAL"
#include "test_c/lib/quex/byte_loader/ByteLoader_OSAL.i"
#include "test_c/lib/quex/byte_loader/ByteLoader.i"
#include "test_c/lib/quex/MemoryManager.i"
#include <hwut_unit.h>
#include <unistd.h>

int
main(int argc, char** argv)
{
    quex_ByteLoader*  me;

    hwut_info("ByteLoader_OSAL: Seek, tell, and load;\n"
              "CHOICES: basic, init-pos;");

    hwut_verify(quex_ByteLoader_OSAL_new_from_file_name("not-existing-file.txt") == (quex_ByteLoader*)0);
    hwut_verify(quex_ByteLoader_OSAL_new(-1) == (quex_ByteLoader*)0);

    hwut_verify(OS_SUCCESS == OS_mkfs(0,"/ramdev0","RAM",512,200));
    hwut_verify(OS_SUCCESS == OS_mount("/ramdev0","/myDrive"));
    me = quex_ByteLoader_OSAL_new_from_file_name("/myDrive/test.txt");

    hwut_if_choice("basic")    verify_basic_functionality(me, E_TestFileID_test_99_txt);
    hwut_if_choice("init-pos") initial_position(me, 100);

    me->destruct(me);
    quex_MemoryManager_free(me, E_MemoryObjectType_BYTE_LOADER);

    return 0;
}

