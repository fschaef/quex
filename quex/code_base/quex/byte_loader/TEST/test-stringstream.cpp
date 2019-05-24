/* PURPOSE: See comment in file 'basic_functionality.c'                      */
#include <basic_functionality.h>
#include "test_cpp/lib/quex/byte_loader/ByteLoader_stream"
#include "test_cpp/lib/quex/byte_loader/ByteLoader_stream.i"
#include "test_cpp/lib/quex/byte_loader/ByteLoader.i"
#include "test_cpp/lib/quex/MemoryManager.i"
#include <hwut_unit.h>
#include <sstream> 
#include <string> 

static int  check_memory_count_n = 0;
static void check_memory_ownership_LEXER(quex::ByteLoader* me); 
static void check_memory_ownership_EXTERNAL(quex::ByteLoader* me);
static void check_memory_ownership(quex::ByteLoader* byLexer, 
                                   quex::ByteLoader* byExt1,
                                   quex::ByteLoader* byExt2,
                                   quex::ByteLoader* byExt3,
                                   quex::ByteLoader* byExt4);

int
main(int argc, char** argv)
{
    char               tmp_buffer[1024];
    std::ifstream      fstr("test.txt", std::ios::in);

    hwut_info("QUEX_GNAME_LIB(ByteLoader): std::stringstream;\n"
              "CHOICES: basic, ownership, init-pos;");

    fstr.read(&tmp_buffer[0], TEST_FILE_SIZE);
    tmp_buffer[TEST_FILE_SIZE] = '\0';

    std::string         sbuffer(tmp_buffer);
    std::istringstream  sstr(sbuffer);
    std::istringstream  sstr0;
    quex::ByteLoader*   me = quex::ByteLoader_stream_new(&sstr);

    hwut_if_choice("basic") {
        verify_basic_functionality(me);
    }
    hwut_if_choice("init-pos") {
        initial_position(me);
    }
    hwut_if_choice("ownership") {
        // Construct with 'stream' argument
        {
            quex::ByteLoader*                           newed = new quex::ByteLoader_stream<std::istringstream>(sstr);
            quex::ByteLoader_stream<std::istringstream> local(sstr);
            uint8_t                                     chunk[sizeof(quex::ByteLoader_stream<std::istringstream>)];
            uint8_t                                     constructed[sizeof(quex::ByteLoader_stream<std::istringstream>)];

            new (&chunk[0]) quex::ByteLoader_stream<std::istringstream> (sstr);
            quex::ByteLoader_stream_construct((quex::ByteLoader_stream<std::istringstream>*)&constructed[0], &sstr);

            hwut_verify(quex::ByteLoader_stream_new((std::stringstream*)0) == (quex::ByteLoader*)0);

            check_memory_ownership(me, 
                                   newed, &local, 
                                   (quex::ByteLoader_stream<std::istringstream>*)&constructed[0], 
                                   (quex::ByteLoader_stream<std::istringstream>*)&chunk[0]);
        }

        // Construct with 'file name' argument
        {
            quex::ByteLoader*                           me2nd = quex::ByteLoader_stream_new_from_file_name(__FILE__);
            quex::ByteLoader*                           newed2nd = new quex::ByteLoader_stream<std::ifstream>(__FILE__);
            quex::ByteLoader_stream<std::ifstream>      local2nd(__FILE__);
            uint8_t                                     chunk2nd[sizeof(quex::ByteLoader_stream<std::istringstream>)];
            uint8_t                                     constructed2nd[sizeof(quex::ByteLoader_stream<std::istringstream>)];

            new (&chunk2nd[0]) quex::ByteLoader_stream<std::ifstream> (__FILE__);
            quex::ByteLoader_stream_construct_from_file_name((quex::ByteLoader_stream<std::ifstream>*)&constructed2nd[0], __FILE__);

            hwut_verify(quex::ByteLoader_stream_new_from_file_name((const char*)0) == (quex::ByteLoader*)0);

            check_memory_ownership(me2nd, 
                                   newed2nd, &local2nd, 
                                   (quex::ByteLoader_stream<std::istringstream>*)&constructed2nd[0], 
                                   (quex::ByteLoader_stream<std::istringstream>*)&chunk2nd[0]);
        }
        printf("<terminated: %i>\n", (int)check_memory_count_n);
    }

    return 0;
}

static void 
check_memory_ownership(quex::ByteLoader* byLexer, 
                       quex::ByteLoader* byExt1,
                       quex::ByteLoader* byExt2,
                       quex::ByteLoader* byExt3,
                       quex::ByteLoader* byExt4)
{
    check_memory_ownership_LEXER(byLexer);
    check_memory_ownership_EXTERNAL(byExt1);
    check_memory_ownership_EXTERNAL(byExt2);
    check_memory_ownership_EXTERNAL(byExt3);
    check_memory_ownership_EXTERNAL(byExt4);
}

static void 
check_memory_ownership_LEXER(quex::ByteLoader* me)
{
    quex::ByteLoader* dummy = me;
    hwut_verify(me->ownership == E_Ownership_LEXICAL_ANALYZER);
    quex::ByteLoader_delete(&dummy);
    hwut_verify(me == nullptr);
    // If it was not deleted, a memory whole will be detected by valgrind.

    ++check_memory_count_n;
}

static void 
check_memory_ownership_EXTERNAL(quex::ByteLoader* me)
{
    quex::ByteLoader* dummy = me;
    hwut_verify(me->ownership == E_Ownership_EXTERNAL);
    quex::ByteLoader_delete(&dummy);  // shall not delete
    hwut_verify(dummy == nullptr);
    delete me;              // shall not cause segmentation fault

    ++check_memory_count_n;
}

