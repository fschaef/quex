/* PURPOSE: 'Testing ByteLoader_POSIX' on memory ownership assignments (in C)
 *
 * Memory ownership decides whether the lexical analyzer can de-allocate an 
 * object if it is no longer required. Dependent on the construction type,
 * memory ownership shall be different.
 *
 * Only those ByteLoader objects which are constructed by "*_new" functions
 * are supposed to be owned by the lexical analyzer. Further, when a ByteLoader
 * is generated from a file name, the automatically generated file handle must
 * be owned by the lexical analyzer.
 *
 * This test needs to be executed in a 'valgrind-monitored' environment, so that
 * possible memory leaks are observed.
 *
 * AUTHOR: Frank-Rene Schaefer, License MIT.                                  */
#include <basic_functionality.h>
#include "test_c/lib/quex/byte_loader/ByteLoader_POSIX"
#include "test_c/lib/quex/byte_loader/ByteLoader_POSIX.i"
#include "test_c/lib/quex/byte_loader/ByteLoader.i"
#include "test_c/lib/quex/MemoryManager.i"
#include <hwut_unit.h>

int
main(int argc, char** argv)
{
    hwut_info("ByteLoader_POSIX: Memory ownership (in C);\n"
              "CHOICES: file-descriptor, file-name;");

    hwut_if_choice("file-descriptor") {
        int                   fh1 = open(__FILE__, O_RDONLY);
        int                   fh2 = open(__FILE__, O_RDONLY);
        quex_ByteLoader*      me = quex_ByteLoader_POSIX_new(fh1);
        uint8_t               constructed[sizeof(quex_ByteLoader_POSIX)];

        quex_ByteLoader_POSIX_construct((quex_ByteLoader_POSIX*)&constructed[0], fh2);

        check_memory_ownership("from POSIX*", 
                               me, (quex_ByteLoader*)&constructed[0], NULL, NULL, NULL);
        quex_MemoryManager_free(me, E_MemoryObjectType_BYTE_LOADER);
    }

    hwut_if_choice("file-name") {
        quex_ByteLoader*      me2nd = quex_ByteLoader_POSIX_new_from_file_name(__FILE__);
        uint8_t               constructed2nd[sizeof(quex_ByteLoader_POSIX)];

        quex_ByteLoader_POSIX_construct_from_file_name((quex_ByteLoader_POSIX*)&constructed2nd[0], __FILE__);

        hwut_verify(quex_ByteLoader_POSIX_new_from_file_name((const char*)0) == (quex_ByteLoader*)0);

        check_memory_ownership("from file name", 
                               me2nd, (quex_ByteLoader*)&constructed2nd[0], NULL, NULL, NULL);
        quex_MemoryManager_free(me2nd, E_MemoryObjectType_BYTE_LOADER);
    }
    printf("<terminated: %i>\n", (int)check_memory_count_n);

    return 0;
}

