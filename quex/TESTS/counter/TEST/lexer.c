#include<string.h>
#include<stdio.h>

#include "Lexer/Lexer.h"

#define FLUSH() do { fflush(stdout); fflush(stderr); } while(0)

int 
main(int argc, char** argv) 
{        
    const size_t      BufferSize = 1024;
    char              buffer[1024];
    Lexer_Token*      token_p = 0x0;
    Lexer_token_id_t  token_id = 0;
    char              file_name[256];
    Lexer             qlex;

    snprintf(file_name, (size_t)256, "./data/%s.txt", (const char*)argv[1]);
    /* printf("%s\n", file_name); */
    Lexer_from_file_name(&qlex, file_name, NULL); 
    FLUSH();

    fprintf(stderr, "| [START]\n");
    FLUSH();

    if( qlex.error_code == E_Error_None ) {
        do {
            qlex.receive(&qlex, &token_p);
            token_id = token_p->id;
            FLUSH();
            printf("(%i,%i) TOKEN: %s\n", 
                   (int)token_p->line_n, (int)token_p->column_n, 
                   Lexer_Token_get_string(token_p, buffer, BufferSize));
            FLUSH();
        } while( token_id != QUEX_TKN_TERMINATION );
    }

    fprintf(stderr, "| [END]\n");
    FLUSH();

    if( qlex.error_code != E_Error_None ) {
        qlex.print_this(&qlex);
    }

    Lexer_destruct(&qlex);

    return 0;
}
