/* PURPOSE: 'Testing ByteLoader_FILE' on memory ownership assignments (in C++)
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
#include "test_cpp/lib/quex/byte_loader/ByteLoader_FILE"
#include "test_cpp/lib/quex/byte_loader/ByteLoader_FILE.i"
#include "test_cpp/lib/quex/byte_loader/ByteLoader.i"
#include "test_cpp/lib/quex/MemoryManager.i"
#include <hwut_unit.h>

int
main(int argc, char** argv)
{
    hwut_info("ByteLoader_FILE: Memory ownership (in C++);\n"
              "CHOICES: FILE, file-name;");

    hwut_if_choice("FILE") {
        FILE*                 fh = fopen(__FILE__, "rb");
        quex::ByteLoader*     me = quex::ByteLoader_FILE_new(fh, true);
        quex::ByteLoader*     newed = new quex::ByteLoader_FILE(fh, true);
        quex::ByteLoader_FILE local(fh, true);
        uint8_t               chunk[sizeof(quex::ByteLoader_FILE)];
        uint8_t               constructed[sizeof(quex::ByteLoader_FILE)];

        new (&chunk[0]) quex::ByteLoader_FILE(fh, true);
        quex::ByteLoader_FILE_construct((quex::ByteLoader_FILE*)&constructed[0], fh, true);

        hwut_verify(quex::ByteLoader_FILE_new((FILE*)0, true) == (quex::ByteLoader*)0);

        check_memory_ownership("from FILE*", 
                               /* handle_ownership */E_Ownership_EXTERNAL,
                               me,
                               (quex::ByteLoader_FILE*)&constructed[0], 
                               newed, &local, 
                               (quex::ByteLoader_FILE*)&chunk[0]);
    }

    hwut_if_choice("file-name") {
        quex::ByteLoader*     me2nd = quex::ByteLoader_FILE_new_from_file_name(__FILE__);
        quex::ByteLoader*     newed2nd = new quex::ByteLoader_FILE(__FILE__);
        quex::ByteLoader_FILE local2nd(__FILE__);
        uint8_t               chunk2nd[sizeof(quex::ByteLoader_FILE)];
        uint8_t               constructed2nd[sizeof(quex::ByteLoader_FILE)];

        new (&chunk2nd[0]) quex::ByteLoader_FILE(__FILE__);
        quex::ByteLoader_FILE_construct_from_file_name((quex::ByteLoader_FILE*)&constructed2nd[0], __FILE__);

        hwut_verify(quex::ByteLoader_FILE_new_from_file_name((const char*)0) == (quex::ByteLoader*)0);

        check_memory_ownership("from file name", 
                               /* handle_ownership */E_Ownership_LEXICAL_ANALYZER,
                               me2nd,
                               (quex::ByteLoader_FILE*)&constructed2nd[0], 
                               newed2nd, &local2nd, 
                               (quex::ByteLoader_FILE*)&chunk2nd[0]);
    }
    printf("<terminated: %i>\n", (int)check_memory_count_n);

    return 0;
}

