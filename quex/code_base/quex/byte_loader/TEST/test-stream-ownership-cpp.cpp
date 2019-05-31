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

int
main(int argc, char** argv)
{
    hwut_info("ByteLoader_stream: Memory ownership;\n"
              "CHOICES: stringstream, file-name;");


    hwut_if_choice("stringstream") {
        std::string         sbuffer("hallo");
        std::istringstream  sstr1(sbuffer);
        std::istringstream  sstr2(sbuffer);
        std::istringstream  sstr3(sbuffer);
        std::istringstream  sstr4(sbuffer);
        std::istringstream  sstr5(sbuffer);
        quex::ByteLoader*                           me = quex::ByteLoader_stream_new(&sstr1);
        quex::ByteLoader*                           newed = new quex::ByteLoader_stream<std::istringstream>(sstr2);
        quex::ByteLoader_stream<std::istringstream> local(sstr3);
        uint8_t                                     chunk[sizeof(quex::ByteLoader_stream<std::istringstream>)];
        uint8_t                                     constructed[sizeof(quex::ByteLoader_stream<std::istringstream>)];

        new (&chunk[0]) quex::ByteLoader_stream<std::istringstream> (sstr4);
        quex::ByteLoader_stream_construct((quex::ByteLoader_stream<std::istringstream>*)&constructed[0], &sstr5);

        hwut_verify(quex::ByteLoader_stream_new((std::stringstream*)0) == (quex::ByteLoader*)0);

        check_memory_ownership("from std::stringstream", 
                               me,
                               (quex::ByteLoader_stream<std::istringstream>*)&constructed[0], 
                               newed, &local, 
                               (quex::ByteLoader_stream<std::istringstream>*)&chunk[0]);
        quex::MemoryManager_free(me, E_MemoryObjectType_BYTE_LOADER);
        delete newed;
    }

    hwut_if_choice("file-name") {
        quex::ByteLoader*                           me2nd = quex::ByteLoader_stream_new_from_file_name(__FILE__);
        quex::ByteLoader*                           newed2nd = new quex::ByteLoader_stream<std::ifstream>(__FILE__);
        quex::ByteLoader_stream<std::ifstream>      local2nd(__FILE__);
        uint8_t                                     chunk2nd[sizeof(quex::ByteLoader_stream<std::istringstream>)];
        uint8_t                                     constructed2nd[sizeof(quex::ByteLoader_stream<std::istringstream>)];

        new (&chunk2nd[0]) quex::ByteLoader_stream<std::ifstream> (__FILE__);
        quex::ByteLoader_stream_construct_from_file_name((quex::ByteLoader_stream<std::ifstream>*)&constructed2nd[0], __FILE__);

        hwut_verify(quex::ByteLoader_stream_new_from_file_name((const char*)0) == (quex::ByteLoader*)0);

        check_memory_ownership("from file name", 
                               me2nd,
                               (quex::ByteLoader_stream<std::istringstream>*)&constructed2nd[0], 
                               newed2nd, &local2nd, 
                               (quex::ByteLoader_stream<std::istringstream>*)&chunk2nd[0]);
        quex::MemoryManager_free(me2nd, E_MemoryObjectType_BYTE_LOADER);
        delete newed2nd;
    }
    printf("<terminated: %i>\n", (int)check_memory_count_n);

    return 0;
}

