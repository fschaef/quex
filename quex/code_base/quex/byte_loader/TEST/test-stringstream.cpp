/* PURPOSE: See comment in file 'basic_functionality.c'                      */
#include <basic_functionality.h>
#include "test_cpp/lib/quex/byte_loader/ByteLoader_stream"
#include "test_cpp/lib/quex/byte_loader/ByteLoader_stream.i"
#include "test_cpp/lib/quex/byte_loader/ByteLoader.i"
#include "test_cpp/lib/quex/MemoryManager.i"
#include <hwut_unit.h>
#include <sstream> 
#include <string> 

static void
check_memory_ownership(quex::ByteLoader* ownedByLexer, 
                       quex::ByteLoader* ownedExternally1,
                       quex::ByteLoader* ownedExternally2,
                       quex::ByteLoader* ownedExternally3);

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
    quex::ByteLoader*   me    = quex::ByteLoader_stream_new(&sstr);

    hwut_if_choice("basic") {
        verify_basic_functionality(me);
    }
    hwut_if_choice("init-pos") {
        initial_position(me);
    }
    hwut_if_choice("ownership") {
        std::istringstream  sstr1;
        quex::ByteLoader*   test1 = new quex::ByteLoader_stream(sstr0);
        std::istringstream  sstr2;
        quex::ByteLoader    test2(&sstr1);
        uint8_t             chunk[sizeof(quex::ByteLoader_stream)];
        std::istringstream  sstr3;

        // Also, ...
        hwut_verify(quex::ByteLoader_stream_new((std::stringstream*)0) == (quex::ByteLoader*)0);

        new (&chunk) quex::ByteLoader_stream (sstr3);
        check_memory_ownership(me, test1, test2, (quex::ByteLoader*)chunk);
    }

    return 0;
}

static void
check_memory_ownership(quex::ByteLoader* ownedByLexer, 
                       quex::ByteLoader* ownedExternally1,
                       quex::ByteLoader* ownedExternally2,
                       quex::ByteLoader* ownedExternally3)
{
    hwut_verify(ownedByLexer->ownership  == E_Ownership_LEXICAL_ANALYZER);
    hwut_verify(ownedByLexer1->ownership == E_Ownership_LEXICAL_ANALYZER);
    hwut_verify(ownedByLexer2->ownership == E_Ownership_LEXICAL_ANALYZER);
    hwut_verify(ownedByLexer3->ownership == E_Ownership_LEXICAL_ANALYZER);

    QUEX_GNAME_LIB(ByteLoader_delete)(&me);
    hwut_verify(me == nullptr);

    quex::ByteLoader* backup = test1;
    QUEX_GNAME_LIB(ByteLoader_delete)(&test1); // shall not delete test1
    hwut_verify(test1 == nullptr);
    delete test1;                              // shall not cause segmentation fault

    quex::ByteLoader* backup = test2;
    QUEX_GNAME_LIB(ByteLoader_delete)(&test2); // shall not delete test2
    hwut_verify(test2 == nullptr);
    delete test2;                              // shall not cause segmentation fault

    quex::ByteLoader* backup = test3;
    QUEX_GNAME_LIB(ByteLoader_delete)(test2); // shall not delete test2
}

