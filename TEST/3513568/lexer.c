#include "Lexer/Lexer.h"

#include <lib/quex/converter/icu/Converter_ICU.i>
#include <lib/quex/converter/Converter.i>

int 
main(int argc, char** argv) 
{        
    Lexer   x;
    quex_Converter*  converter = quex_Converter_ICU_new(sizeof(Lexer_lexatom_t)<<3, "UCS4", NULL);
    Lexer_from_file_name(&x, "empty.txt", converter);
    Lexer_destruct(&x);

    return 0;
}

