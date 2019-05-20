#include <stdio.h>    

#include "Simple/Simple.h"
#include <Simple/lib/quex/converter/iconv/Converter_IConv>
#include <Simple/lib/quex/converter/iconv/Converter_IConv.i>


static void print_token(Simple_Token* token_p);

int 
main(int argc, char** argv) 
{        
    Simple               qlex;
    Simple_Token*        token_p = NULL;
    size_t               number_of_tokens = 0;
    const char*          FileName = (argc == 1) ? "example.txt" : argv[1];
#   if   defined(QUEX_OPTION_CONVERTER_ICONV_EXT)
    Simple_Converter*    converter = Simple_Converter_IConv_new(sizeof(Simple_lexatom_t)<<3, "UTF8", NULL);
#   elif defined(QUEX_OPTION_CONVERTER_ICU_EXT)
    Simple_Converter*    converter = Simple_Converter_ICU_new(sizeof(Simple_lexatom_t)<<3, "UTF8", NULL);
#   else
#   define               converter NULL
#   endif
    Simple_from_file_name(&qlex, FileName, converter); 

#   ifdef QUEX_SETTING_BUFFER_SIZE_EXT
    if(qlex.buffer.size(&qlex.buffer) != QUEX_SETTING_BUFFER_SIZE_EXT) {
        printf("ERROR: Buffer size has not been set according to QUEX_SETTING_BUFFER_SIZE_EXT!\n");
        printf("ERROR: actual size: '%i'; expected size: '%i';\n", (int)qlex.buffer.size(&qlex.buffer), (int)(QUEX_SETTING_BUFFER_SIZE_EXT));
        abort();
    }
#   endif

#   ifndef QUEX_OPTION_UT_NO_BLAH_BLAH_EXT
    printf(",-----------------------------------------------------------------\n");
    printf("| [START]\n");
#   endif

    while( qlex.error_code == E_Error_None ) {
        qlex.receive(&qlex, &token_p);
        if( ! token_p ) break;

        print_token(token_p);

        ++number_of_tokens;

        if( token_p->id == QUEX_TKN_TERMINATION ) break;
    } 

#   ifndef QUEX_OPTION_UT_NO_BLAH_BLAH_EXT
    printf("| [END] number of token = %i\n", (int)number_of_tokens);
    printf("`-----------------------------------------------------------------\n");
#   endif

    if( qlex.error_code != E_Error_None ) {
        qlex.print_this(&qlex);
    }
    Simple_destruct(&qlex);

    return 0;
}

static void
print_token(Simple_Token* token_p)
{
#   ifdef PRINT_TOKEN
    const size_t    BufferSize = 1024;
    char            buffer[1024];
#   endif

#   ifdef PRINT_LINE_COLUMN_NUMBER
    printf("(%i, %i)  \t", (int)token_p->line_n, (int)token_p->column_n);
#   endif

#   ifdef PRINT_TOKEN
    switch( token_p->id ) {
    case QUEX_TKN_INDENT: 
    case QUEX_TKN_DEDENT: 
    case QUEX_TKN_NODENT: 
#ifdef QUEX_OPTION_UT_NO_BLAH_BLAH_EXT
    case QUEX_TKN_TERMINATION: 
        break;
#else
    case QUEX_TKN_TERMINATION: 
#endif
        /* In this case, the token still carries an old lexeme; Printing it
         * would be confusing.                                               */
        printf("%s\n", Simple_map_token_id_to_name(token_p->id));
        break;
    default:
        printf("%s \n", Simple_Token_get_string(token_p, buffer, BufferSize));
        break;
    }
#   else
    printf("%s\n", Simple_token_map_id_to_name(token_p->id));
#   endif
}
