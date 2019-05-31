/* PURPOSE: See comment in file 'basic_functionality.c'                      */
#include <basic_functionality.h>
#include "test_cpp/lib/quex/byte_loader/ByteLoader_wstream"
#include "test_cpp/lib/quex/byte_loader/ByteLoader_wstream.i"
#include "test_cpp/lib/quex/byte_loader/ByteLoader.i"
#include "test_cpp/lib/quex/MemoryManager.i"
#include <hwut_unit.h>
#include <sstream> 
#include <string> 
#include <locale> 
#include <codecvt> 

int
main(int argc, char** argv)
{
    std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> converter;
    std::codecvt_utf8<wchar_t>                             codecvt;
    static std::locale                                     empty;
    std::locale                                            locale(empty, &codecvt);

    quex::ByteLoader*   me = quex::ByteLoader_wstream_new_from_file_name("test-utf8.txt", &locale);

    hwut_info("ByteLoader_wstream: Seek, tell, and load;\n"
              "CHOICES: stringstream-basic, stringstream-init-pos, fstream-basic, fstream-init-pos;");

    hwut_if_choice("wifstream-basic") {
        verify_basic_functionality(me);
    }
    hwut_if_choice("wifstream-init-pos") { 
        hwut_verify(quex::ByteLoader_wstream_new_from_file_name("not-existing-file.txt") == (quex::ByteLoader*)0);
        hwut_verify(quex::ByteLoader_wstream_new((std::wifstream*)0) == (quex::ByteLoader*)0);
        initial_position(me);
    }

    me->destruct(me);
    quex::MemoryManager_free(me, E_MemoryObjectType_BYTE_LOADER);
    return 0;
}

