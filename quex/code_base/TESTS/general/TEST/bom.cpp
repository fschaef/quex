#include <cstdio>
#include <iostream>
#include <fstream>
#define QUEX_NAME(X) (X)
#include "test_cpp/lib/quex/bom"
#include "test_cpp/lib/quex/bom.i"
#include <test_cpp/lib/quex/byte_loader/ByteLoader_stream>
#include <test_cpp/lib/quex/byte_loader/ByteLoader_stream.i>
#include <test_cpp/lib/quex/byte_loader/ByteLoader.i>
#include <test_cpp/lib/quex/MemoryManager.i>
#include <support/C/hwut_unit.h>


int
main(int argc, char** argv)
{
    const char* file_names[] = { "data/bocu1.txt", 
                                 "data/gb18030.txt",
                                 "data/scsu.txt",
                                 "data/utf16be.txt",
                                 "data/utf16le.txt",
                                 "data/utf32be.txt",
                                 "data/utf32le.txt",
                                 "data/utf7.txt",
                                 "data/utf8.txt",
                                 0x0,
    };
    const char**    iterator;
    E_ByteOrderMark bom = QUEX_BOM_NONE;
    quex::ByteLoader* bl;

    hwut_info("BOM Snap: ifstream\n");

    for(iterator = file_names; *iterator != 0x0; ++iterator ) {
        std::ifstream*  istr = new std::ifstream(*iterator);
        bl             = quex::ByteLoader_stream_new(istr, true);

        bom = quex::bom_snap(bl);

        printf("%s\n", *iterator);
        printf("   CODEC: %s\n", quex::bom_name(bom));
        printf("   BYTES: ");

        while( ! istr->eof() )
        {
            printf("%02X.", (int)istr->get());
        }
        printf("\n");

        quex::ByteLoader_delete(&bl);
    }
}
