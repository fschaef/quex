#include<fstream>    
#include<iostream> 

#include <Simple/Simple>
#if defined(QUEX_OPTION_CONVERTER_ICONV)
#   include <Simple/lib/quex/converter/iconv/Converter_IConv>
#   include <Simple/lib/quex/converter/iconv/Converter_IConv.i>
#elif defined(QUEX_OPTION_CONVERTER_ICU)
#   include <Simple/lib/quex/converter/icu/Converter_ICU>
#   include <Simple/lib/quex/converter/icu/Converter_ICU.i>
#endif
#include <Simple/lib/quex/StrangeStream>

#ifndef    CONVERTER
#   define CONVERTER 0
#endif

using namespace std;

int 
main(int argc, char** argv) 
{        

    // we want to have error outputs in stdout, so that the unit test could see it.
    const char*             file_name = argc < 2 ? "example.txt" : argv[1];

#   ifdef STRANGE_STREAM
    ifstream                istr(file_name);
    StrangeStream<ifstream>* strange_stream = new StrangeStream<ifstream>(&istr);
    quex::ByteLoader*       byte_loader = quex::ByteLoader_stream_new(strange_stream);
#   else
    quex::ByteLoader*       byte_loader = quex::ByteLoader_FILE_new_from_file_name(file_name);
#   endif

#   if defined(QUEX_OPTION_CONVERTER_ICONV)
    quex::Converter*        converter = quex::Converter_IConv_new(sizeof(Simple_lexatom_t) << 3, "UTF8", NULL);
#   elif defined(QUEX_OPTION_CONVERTER_ICU)
    quex::Converter*        converter = quex::Converter_ICU_new(sizeof(Simple_lexatom_t) << 3, "UTF8", NULL);
#   else
#   define                  converter NULL
#   endif
    Simple                  qlex(byte_loader, converter); 
    Simple_Token*           token_p;

    cout << "## An Assert-Abortion might be an intended element of the experiment.\n";
    do {
        qlex.receive(&token_p);

#       ifdef PRINT_LINE_COLUMN
        cout << "(" << token_p->line_n << ", " << token_p->column_n << ")  \t";
#       endif
        if( token_p->id != QUEX_TKN_TERMINATION )
            cout << string(*token_p) << endl;
        else
            cout << "<TERMINATION>\n";
        cout.flush();
    } while( token_p->id != QUEX_TKN_TERMINATION );

    if( qlex.error_code != E_Error_None ) {
        qlex.print_this();
    }
    return 0;
}

