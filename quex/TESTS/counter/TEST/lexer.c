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
    Lexer_Mode*       mode_p = NULL;

    if( argc > 3 && strcmp(argv[2], "-i") == 0 ) {
        strcpy(file_name, argv[3]);
    } 
    else {
        snprintf(file_name, 256, "./data/trivial-%s.txt", argv[1]);
    }

    Lexer_from_file_name(&qlex, file_name, NULL); 
    FLUSH();


    if     ( strcmp(argv[1], "SKIP_RANGE") == 0 )        mode_p = &Lexer_SKIP_RANGE;
    else if( strcmp(argv[1], "SKIP_NESTED_RANGE") == 0 ) mode_p = &Lexer_SKIP_NESTED_RANGE;
    else if( strcmp(argv[1], "SKIP") == 0 )              mode_p = &Lexer_SKIP;
    else if( strcmp(argv[1], "MATCHER") == 0 )           mode_p = &Lexer_MATCHER;
    else if( strcmp(argv[1], "INDENTATION") == 0 )       mode_p = &Lexer_INDENTATION;
    else {
        printf("Error: no mode '%s';\n", argv[1]);
        exit(-1);
    }

    qlex.set_mode_brutally(&qlex, mode_p);
    fprintf(stdout, "| [START] %s\n", mode_p->name);
    FLUSH();

    printf("Parsing file: '%s'\n", file_name);

    while( qlex.error_code == E_Error_None ) {
        qlex.receive(&qlex, &token_p);
        token_id = token_p->id;
        FLUSH();
        printf("(%i,%i) TOKEN: %s\n", 
               (int)token_p->line_n, (int)token_p->column_n, 
               Lexer_Token_get_string(token_p, buffer, BufferSize));
        FLUSH();
        if( token_id == QUEX_TKN_TERMINATION ) break;
    }

    fprintf(stdout, "| [END]\n");
    FLUSH();

    if( qlex.error_code != E_Error_None ) {
        qlex.print_this(&qlex);
    }

    Lexer_destruct(&qlex);

    return 0;
}
