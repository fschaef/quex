/* PURPOSE: 'Testing ByteLoader_wstream' on memory ownership assignments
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
#include "test_cpp/lib/quex/byte_loader/ByteLoader_wstream"
#include "test_cpp/lib/quex/byte_loader/ByteLoader_wstream.i"
#include "test_cpp/lib/quex/byte_loader/ByteLoader.i"
#include "test_cpp/lib/quex/MemoryManager.i"
#include <hwut_unit.h>
#include <fstream> 
#include <string> 
#include <locale> 
#include <codecvt> 

int
main(int argc, char** argv)
{
    hwut_info("ByteLoader_wstream: Memory ownership;\n"
              "CHOICES: file-handle, file-name;");

    std::codecvt_utf8<wchar_t>*  codecvt = new std::codecvt_utf8<wchar_t>;
    static std::locale           empty;
    std::locale                  locale(empty, codecvt); // locale takes ownership of 'codecvt'

    hwut_if_choice("file-handle") {

        std::wifstream  sh1; sh1.imbue(locale); sh1.open("test-utf8.txt", std::ios_base::binary | std::ios::in);
        std::wifstream  sh2; sh2.imbue(locale); sh2.open("test-utf8.txt", std::ios_base::binary | std::ios::in);
        std::wifstream  sh3; sh3.imbue(locale); sh3.open("test-utf8.txt", std::ios_base::binary | std::ios::in);
        std::wifstream  sh4; sh4.imbue(locale); sh4.open("test-utf8.txt", std::ios_base::binary | std::ios::in);
        std::wifstream  sh5; sh5.imbue(locale); sh5.open("test-utf8.txt", std::ios_base::binary | std::ios::in);
        assert(sh1.is_open()); assert(sh1);
        quex::ByteLoader*        me = quex::ByteLoader_wstream_new(&sh1);
        quex::ByteLoader*        newed = new quex::ByteLoader_wstream(&sh2);
        quex::ByteLoader_wstream local(&sh3);
        uint8_t                  chunk[sizeof(quex::ByteLoader_wstream)];
        uint8_t                  constructed[sizeof(quex::ByteLoader_wstream)];

        new (&chunk[0]) quex::ByteLoader_wstream(&sh4);
        quex::ByteLoader_wstream_construct((quex::ByteLoader_wstream*)&constructed[0], &sh5);

        hwut_verify(quex::ByteLoader_wstream_new((std::wifstream*)0) == (quex::ByteLoader*)0);

        check_memory_ownership("from std::stringwstream", 
                               me,
                               (quex::ByteLoader_wstream*)&constructed[0], 
                               newed, &local, 
                               (quex::ByteLoader_wstream*)&chunk[0]);
        quex::MemoryManager_free(me, E_MemoryObjectType_BYTE_LOADER);
        delete newed;
    }

    hwut_if_choice("file-name") {
        // 'locale' s ownership shall be treated!
        quex::ByteLoader*        me2nd = quex::ByteLoader_wstream_new_from_file_name(__FILE__);
        quex::ByteLoader*        newed2nd = new quex::ByteLoader_wstream(__FILE__);
        quex::ByteLoader_wstream local2nd(__FILE__);
        uint8_t                  chunk2nd[sizeof(quex::ByteLoader_wstream)];
        uint8_t                  constructed2nd[sizeof(quex::ByteLoader_wstream)];

        new (&chunk2nd[0]) quex::ByteLoader_wstream(__FILE__);
        quex::ByteLoader_wstream_construct_from_file_name((quex::ByteLoader_wstream*)&constructed2nd[0], __FILE__, 
                                                          &locale);

        hwut_verify(quex::ByteLoader_wstream_new_from_file_name((const char*)0) == (quex::ByteLoader*)0);

        check_memory_ownership("from file name", 
                               me2nd,
                               (quex::ByteLoader*)&constructed2nd[0], 
                               newed2nd,          &local2nd, 
                               (quex::ByteLoader*)&chunk2nd[0]);
        quex::MemoryManager_free(me2nd, E_MemoryObjectType_BYTE_LOADER);
        delete newed2nd;
    }
    printf("<terminated: %i>\n", (int)check_memory_count_n);

    return 0;
}

