/* PURPOSE: 'Testing ByteLoader_POSIX' on memory ownership assignments (in C++)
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
#include "test_cpp/lib/quex/byte_loader/ByteLoader_POSIX"
#include "test_cpp/lib/quex/byte_loader/ByteLoader_POSIX.i"
#include "test_cpp/lib/quex/byte_loader/ByteLoader.i"
#include "test_cpp/lib/quex/MemoryManager.i"
#include <hwut_unit.h>

int
main(int argc, char** argv)
{
    hwut_info("ByteLoader_POSIX: Memory ownership (in C++);\n"
              "CHOICES: file-descriptor, file-name;");

    hwut_if_choice("file-descriptor") {
        int                   fd1 = open(__FILE__, O_RDONLY);
        int                   fd2 = open(__FILE__, O_RDONLY);
        int                   fd3 = open(__FILE__, O_RDONLY);
        int                   fd4 = open(__FILE__, O_RDONLY);
        int                   fd5 = open(__FILE__, O_RDONLY);
        quex::ByteLoader*     me = quex::ByteLoader_POSIX_new(fd1);
        quex::ByteLoader*     newed = new quex::ByteLoader_POSIX(fd2);
        quex::ByteLoader_POSIX local(fd3);
        uint8_t               chunk[sizeof(quex::ByteLoader_POSIX)];
        uint8_t               constructed[sizeof(quex::ByteLoader_POSIX)];

        new (&chunk[0]) quex::ByteLoader_POSIX(fd4);
        quex::ByteLoader_POSIX_construct((quex::ByteLoader_POSIX*)&constructed[0], fd5);

        check_memory_ownership("from POSIX*", 
                               me,
                               (quex::ByteLoader_POSIX*)&constructed[0], 
                               newed, &local, 
                               (quex::ByteLoader_POSIX*)&chunk[0]);
        quex::MemoryManager_free(me, E_MemoryObjectType_BYTE_LOADER);
        delete newed;
    }

    hwut_if_choice("file-name") {
        quex::ByteLoader*     me2nd = quex::ByteLoader_POSIX_new_from_file_name(__FILE__);
        quex::ByteLoader*     newed2nd = new quex::ByteLoader_POSIX(__FILE__);
        quex::ByteLoader_POSIX local2nd(__FILE__);
        uint8_t               chunk2nd[sizeof(quex::ByteLoader_POSIX)];
        uint8_t               constructed2nd[sizeof(quex::ByteLoader_POSIX)];

        new (&chunk2nd[0]) quex::ByteLoader_POSIX(__FILE__);
        quex::ByteLoader_POSIX_construct_from_file_name((quex::ByteLoader_POSIX*)&constructed2nd[0], __FILE__);

        hwut_verify(quex::ByteLoader_POSIX_new_from_file_name((const char*)0) == (quex::ByteLoader*)0);

        check_memory_ownership("from file name", 
                               me2nd,
                               (quex::ByteLoader_POSIX*)&constructed2nd[0], 
                               newed2nd, &local2nd, 
                               (quex::ByteLoader_POSIX*)&chunk2nd[0]);
        quex::MemoryManager_free(me2nd, E_MemoryObjectType_BYTE_LOADER);
        delete newed2nd;
    }
    printf("<terminated: %i>\n", (int)check_memory_count_n);

    return 0;
}

