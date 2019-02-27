/* PURPOSE: See comment in file 'basic_functionality.c'                      */
#include <basic_functionality.h>
#include "test_cpp/lib/quex/byte_loader/ByteLoader_stream"
#include "test_cpp/lib/quex/byte_loader/ByteLoader_stream.i"
#include "test_cpp/lib/quex/byte_loader/ByteLoader.i"
#include "test_cpp/lib/quex/MemoryManager.i"
#include <hwut_unit.h>
#include <iostream>

int
main(int argc, char** argv)
{
    quex::ByteLoader*  me;
    hwut_info("quex_ByteLoader): std::fstream;\n"
              "CHOICES: basic, init-pos;");

    hwut_verify(quex::ByteLoader_stream_new_from_file_name("not-existing-file.txt") == (quex::ByteLoader*)0);
    hwut_verify(quex::ByteLoader_stream_new((std::ifstream*)0) == (quex::ByteLoader*)0);
    me = quex::ByteLoader_stream_new_from_file_name("test.txt");

    hwut_if_choice("basic")    verify_basic_functionality(me);
    hwut_if_choice("init-pos") initial_position(me);

    me->delete_self(me);

    return 0;
}

