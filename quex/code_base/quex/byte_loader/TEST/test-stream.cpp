/* PURPOSE: See comment in file 'basic_functionality.c'                      */
#include <basic_functionality.h>
#include "test_cpp/lib/quex/byte_loader/ByteLoader_stream"
#include "test_cpp/lib/quex/byte_loader/ByteLoader_stream.i"
#include "test_cpp/lib/quex/byte_loader/ByteLoader.i"
#include "test_cpp/lib/quex/MemoryManager.i"
#include "test_cpp/lib/quex/StrangeStream"
#include <hwut_unit.h>
#include <sstream> 
#include <string> 
#include <codecvt> 
#include <locale> 

int
main(int argc, char** argv)
{

    hwut_info("ByteLoader_stream: Seek, tell, and load;\n"
              "CHOICES: stringstream-basic, stringstream-init-pos, fstream-basic, fstream-init-pos, wifstream-basic, wifstream-init-pos, StrangeStream-basic, StrangeStream-init-pos;");

    hwut_if_choice("stringstream-basic") {
        char               tmp_buffer[1024];
        std::ifstream      fstr("test.txt", std::ios::in);
        fstr.read(&tmp_buffer[0], TEST_FILE_SIZE);
        tmp_buffer[TEST_FILE_SIZE] = '\0';
        std::string         sbuffer(tmp_buffer);
        std::istringstream* sstr = new std::istringstream(sbuffer);

        quex::ByteLoader*   me = quex::ByteLoader_stream_new(sstr);
        verify_basic_functionality(me, E_TestFileID_test_txt);

        quex::ByteLoader_delete(&me);
    }
    hwut_if_choice("stringstream-init-pos") {
        char               tmp_buffer[1024];
        std::ifstream      fstr("test.txt", std::ios::in);
        fstr.read(&tmp_buffer[0], TEST_FILE_SIZE);
        tmp_buffer[TEST_FILE_SIZE] = '\0';
        std::string         sbuffer(tmp_buffer);
        std::istringstream* sstr = new std::istringstream(sbuffer);

        quex::ByteLoader*   me = quex::ByteLoader_stream_new(sstr);
        initial_position(me, 100);
        quex::ByteLoader_delete(&me);
    }

    hwut_if_choice("fstream-basic") {
        quex::ByteLoader*   me = quex::ByteLoader_stream_new_from_file_name<char>("test.txt");
        hwut_verify(quex::ByteLoader_stream_new_from_file_name<char>("not-existing-file.txt") == (quex::ByteLoader*)0);
        hwut_verify(quex::ByteLoader_stream_new<std::istream>((std::ifstream*)0) == (quex::ByteLoader*)0);
        verify_basic_functionality(me, E_TestFileID_test_txt);
        quex::ByteLoader_delete(&me);
    }
    hwut_if_choice("fstream-init-pos") { 
        quex::ByteLoader*   me = quex::ByteLoader_stream_new_from_file_name<char>("test.txt");
        hwut_verify(quex::ByteLoader_stream_new_from_file_name<char>("not-existing-file.txt") == (quex::ByteLoader*)0);
        hwut_verify(quex::ByteLoader_stream_new<std::istream>((std::ifstream*)0) == (quex::ByteLoader*)0);
        initial_position(me, 100);
        quex::ByteLoader_delete(&me);
    }
    hwut_if_choice("wifstream-basic") {
        static std::locale  empty;
        std::locale*        locale_p = new std::locale(empty, new std::codecvt_utf8<wchar_t>);
        quex::ByteLoader*   me = quex::ByteLoader_stream_new_from_file_name<wchar_t>("test-utf8.txt", locale_p);
        delete locale_p;

        verify_basic_functionality(me, E_TestFileID_test_utf8_txt_with_wchar_t);
    }
    hwut_if_choice("wifstream-init-pos") { 
        static std::locale  empty;
        std::locale         locale(empty, new std::codecvt_utf8<wchar_t>);
        quex::ByteLoader*   me = quex::ByteLoader_stream_new_from_file_name<wchar_t>("test-utf8.txt", &locale);

        hwut_verify(quex::ByteLoader_stream_new_from_file_name<wchar_t>("not-existing-file.txt") == (quex::ByteLoader*)0);
        hwut_verify(quex::ByteLoader_stream_new((std::wifstream*)0) == (quex::ByteLoader*)0);
        initial_position(me, 9087 * 4);
    }
    hwut_if_choice("StrangeStream-basic") {
        std::ifstream                  fstr("test.txt", std::ios::in);
        StrangeStream<std::ifstream>*  sh = new StrangeStream<std::ifstream>(&fstr);
        quex::ByteLoader*              me = new quex::ByteLoader_stream<StrangeStream<std::ifstream> >(sh, false);

        verify_basic_functionality(me, E_TestFileID_test_txt);
    }
    hwut_if_choice("StrangeStream-init-pos") { 
        std::ifstream                  fstr("test.txt", std::ios::in);
        StrangeStream<std::ifstream>*  sh = new StrangeStream<std::ifstream>(&fstr);
        quex::ByteLoader*              me = new quex::ByteLoader_stream<StrangeStream<std::ifstream> >(sh, false);

        hwut_verify(quex::ByteLoader_stream_new_from_file_name<char>("not-existing-file.txt") == (quex::ByteLoader*)0);
        hwut_verify(quex::ByteLoader_stream_new((std::wifstream*)0) == (quex::ByteLoader*)0);
        initial_position(me, 100);
    }

    return 0;
}

