/* PURPOSE: 'Testing ByteLoader_stream' on memory ownership assignments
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
#include "test_cpp/lib/quex/byte_loader/ByteLoader_stream"
#include "test_cpp/lib/quex/byte_loader/ByteLoader_stream.i"
#include "test_cpp/lib/quex/byte_loader/ByteLoader.i"
#include "test_cpp/lib/quex/MemoryManager.i"
#include <hwut_unit.h>
#include <sstream> 
#include <string> 
#include <codecvt> 
#include <locale> 

int
main(int argc, char** argv)
{
    hwut_info("ByteLoader_stream: Memory ownership;\n"
              "CHOICES: wifstream, stringstream, file-name;");


    hwut_if_choice("stringstream") {
        std::string         sbuffer1("hallo");
        std::string         sbuffer2("hallo");
        std::string         sbuffer3("hallo");
        std::string         sbuffer4("hallo");
        std::string         sbuffer5("hallo");
        std::istringstream  sstr1(sbuffer1);
        std::istringstream  sstr2(sbuffer2);
        std::istringstream  sstr3(sbuffer3);
        std::istringstream  sstr4(sbuffer4);
        std::istringstream  sstr5(sbuffer5);
        quex::ByteLoader*                     me = quex::ByteLoader_stream_new(&sstr1);
        quex::ByteLoader*                     newed = new quex::ByteLoader_stream<std::istream>(&sstr2);
        quex::ByteLoader_stream<std::istream> local(&sstr3);
        uint8_t                               chunk[sizeof(quex::ByteLoader_stream<std::istream>)];
        uint8_t                               constructed[sizeof(quex::ByteLoader_stream<std::istream>)];

        new (&chunk[0]) quex::ByteLoader_stream<std::istream> (&sstr4);
        quex::ByteLoader_stream_construct<std::istream>((quex::ByteLoader_stream<std::istream>*)&constructed[0], &sstr5);

        hwut_verify(quex::ByteLoader_stream_new((std::stringstream*)0) == (quex::ByteLoader*)0);

        check_memory_ownership("from std::stringstream", me,
                               (quex::ByteLoader_stream<std::istream>*)&constructed[0], 
                               newed, &local, 
                               (quex::ByteLoader_stream<std::istream>*)&chunk[0]);
        quex::MemoryManager_free(me, E_MemoryObjectType_BYTE_LOADER);
        delete newed;
    }

    hwut_if_choice("wifstream") {
        std::codecvt_utf8<wchar_t>*  codecvt = new std::codecvt_utf8<wchar_t>;
        static std::locale           empty;
        std::locale                  locale(empty, codecvt); // locale takes ownership of 'codecvt'
        std::wifstream*  sh1 = new std::wifstream(); sh1->imbue(locale); sh1->open("test-utf8.txt", std::ios_base::binary | std::ios::in);
        std::wifstream*  sh2 = new std::wifstream(); sh2->imbue(locale); sh2->open("test-utf8.txt", std::ios_base::binary | std::ios::in);
        std::wifstream*  sh3 = new std::wifstream(); sh3->imbue(locale); sh3->open("test-utf8.txt", std::ios_base::binary | std::ios::in);
        std::wifstream*  sh4 = new std::wifstream(); sh4->imbue(locale); sh4->open("test-utf8.txt", std::ios_base::binary | std::ios::in);
        std::wifstream*  sh5 = new std::wifstream(); sh5->imbue(locale); sh5->open("test-utf8.txt", std::ios_base::binary | std::ios::in);
        assert(sh1->is_open()); assert(*sh1);
        quex::ByteLoader*                me = quex::ByteLoader_stream_new<std::wistream>(sh1);
        quex::ByteLoader*                newed = new quex::ByteLoader_stream<std::wistream>(sh2);
        quex::ByteLoader_stream<std::wistream> local(sh3);
        uint8_t                          chunk[sizeof(quex::ByteLoader_stream<std::wistream>)];
        uint8_t                          constructed[sizeof(quex::ByteLoader_stream<std::wistream>)];

        new (&chunk[0]) quex::ByteLoader_stream<std::wistream>(sh4);
        quex::ByteLoader_stream_construct<std::wistream>((quex::ByteLoader_stream<std::wistream>*)&constructed[0], sh5);

        hwut_verify(quex::ByteLoader_stream_new((std::wifstream*)0) == (quex::ByteLoader*)0);

        check_memory_ownership("from std::wifstream", 
                               me,
                               (quex::ByteLoader*)&constructed[0], 
                               newed, &local, 
                               (quex::ByteLoader*)&chunk[0]);
        quex::MemoryManager_free(me, E_MemoryObjectType_BYTE_LOADER);
        delete newed;
    }

    hwut_if_choice("file-name") {
        quex::ByteLoader*              me2nd = quex::ByteLoader_stream_new_from_file_name<char>(__FILE__);
        quex::ByteLoader*              newed2nd = new quex::ByteLoader_stream<std::ifstream>(__FILE__);
        quex::ByteLoader_stream<std::ifstream>  local2nd(__FILE__);
        uint8_t                        chunk2nd[sizeof(quex::ByteLoader_stream<std::istream>)];
        uint8_t                        constructed2nd[sizeof(quex::ByteLoader_stream<std::istream>)];

        new (&chunk2nd[0]) quex::ByteLoader_stream<std::ifstream> (__FILE__);
        quex::ByteLoader_stream_construct_from_file_name<std::ifstream>((quex::ByteLoader_stream<std::ifstream>*)&constructed2nd[0], __FILE__);

        hwut_verify(quex::ByteLoader_stream_new_from_file_name<char>((const char*)0) == (quex::ByteLoader*)0);

        check_memory_ownership("from file name", 
                               me2nd,
                               (quex::ByteLoader_stream<std::istream>*)&constructed2nd[0], 
                               newed2nd, &local2nd, 
                               (quex::ByteLoader_stream<std::istream>*)&chunk2nd[0]);
        quex::MemoryManager_free(me2nd, E_MemoryObjectType_BYTE_LOADER);
        delete newed2nd;
    }
    printf("<terminated: %i>\n", (int)check_memory_count_n);

    return 0;
}

