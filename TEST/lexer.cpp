#include<fstream>    
#include<iostream> 
extern "C" {
#include<assert.h> 
}

#ifndef    PRINT_TOKEN_FIRST_NUMBER 
#   define PRINT_TOKEN_FIRST_NUMBER 0
#endif

// (*) include lexical analyser header
#include "Simple/Simple"
#if defined(QUEX_OPTION_CONVERTER_ICONV)
#   include <Simple/lib/quex/converter/iconv/Converter_IConv>
#   include <Simple/lib/quex/converter/iconv/Converter_IConv.i>
#elif defined(QUEX_OPTION_CONVERTER_ICU)
#   include <Simple/lib/quex/converter/icu/Converter_ICU>
#   include <Simple/lib/quex/converter/icu/Converter_ICU.i>
#endif

using namespace std;

#ifndef   TEST_EPILOG
#   define TEST_EPILOG \
    printf("| [END] number of token = %li\n", token_n); \
    printf("`------------------------------------------------------------------------------------\n");
#endif

int main(int argc, char** argv) 
{

    assert(argc > 1);

    // (*) create token
    Simple_Token*         token_p = 0;
    long                  token_n = 0;
    //
    // (*) create the lexical analyser
#   if defined(QUEX_OPTION_CONVERTER_ICONV)
    quex::Converter*     converter = quex::Converter_IConv_new(sizeof(Simple_lexatom_t) << 3, "UTF8", NULL);
#   elif defined(QUEX_OPTION_CONVERTER_ICU)
    quex::Converter*     converter = quex::Converter_ICU_new(sizeof(Simple_lexatom_t) << 3, "UTF8", NULL);
#   else
#   define               converter NULL
#   endif
    Simple*              qlex = Simple::from_file_name(argv[1], converter); 

    // (*) loop until the 'termination' token arrives
    do {
        // (*) get next token from the token stream
        qlex->receive(&token_p);

        // (*) print out token information
        cerr.flush();
        if( token_p && token_n >= PRINT_TOKEN_FIRST_NUMBER ) {
#           if defined (QUEX_OPTION_CONVERTER_ICU) || defined (QUEX_OPTION_CONVERTER_ICONV)
            cout << *token_p << endl;
#           else
            cout << (const char*)(token_p->id_name());
            cout << " '";
            cout << (const char*)(token_p->get_text());
            cout << "' " << endl;
#           endif
            cout.flush();
        }
        ++token_n;

        // (*) check against 'termination'
    } while( token_p->id != QUEX_TKN_TERMINATION );

    if( qlex->error_code != E_Error_None ) {
        qlex->print_this();
    }

    TEST_EPILOG

    delete qlex;
}
