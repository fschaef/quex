#include <stdio.h>
#include "Lexer/Lexer.h"

int main(int argc, char** argv)
{
    typedef struct { 
        const char* name;
        Lexer_Mode* mode;
    } Modey;

    Modey        modes[] = {
        { "BASE          ", &Lexer_BASE },
        { "DERIVED       ", &Lexer_DERIVED },
        { "SECOND_DERIVED", &Lexer_SECOND_DERIVED },
        { "X             ", &Lexer_X },
    };
    const Modey*  p;
    const Modey*  q;
    const Modey*  End = &modes[4];
    int           count = 0;

    printf("<begin>\n");
    for(p=&modes[0]; p != End ; ++p) {
        for(q=&modes[0]; q != End ; ++q) {
            if( p->mode->has_entry_from(q->mode) ) {
                printf("    %s has ENTRY from %s\n", p->name, q->name);
            }
            if( p->mode->has_exit_to(q->mode) ) {
                printf("    %s has EXIT to %s\n", p->name, q->name);
            }
            ++count;
        }
    }

    printf("<terminated: %i>\n", count);
    return 0;
}

