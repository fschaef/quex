/* -*- C++ -*-   vim: set syntax=cpp: 
 * (C) 2004-2017 Frank-Rene Schaefer
 * ABSOLUTELY NO WARRANTY
 */
#ifndef QUEX_INCLUDE_GUARD_LexerForC_Token__TOKEN__TOKEN__GENERATED
#define QUEX_INCLUDE_GUARD_LexerForC_Token__TOKEN__TOKEN__GENERATED

/* For '--token-class-only' the following option may not come directly
 * from the configuration file.                                        */

#   line 2 "/home/fschaef/prj/quex/git/quex/code_base/token/CDefault.qx"


#include <stdio.h>
#include <string.h>

#include <lexical_analysis/lib/quex/types.h>
#include <lexical_analysis/lib/quex/MemoryManager>
#include <lexical_analysis/lib/quex/asserts>
#include <lexical_analysis/lib/quex/standard_functions>

#include <lexical_analysis/lib/lexeme/basics>
#include <lexical_analysis/lib/lexeme/converter-from-lexeme>

struct LexerForC_Token_tag;



extern LexerForC_lexatom_t LexerForC_LexemeNull;
extern const char*       LexerForC_map_token_id_to_name(const LexerForC_token_id_t);



extern const char* LexerForC_Token_get_string(struct LexerForC_Token_tag* me,  
                                              char*                       buffer, 
                                              size_t                      BufferSize); 

#   line 38 "lexical_analysis/LexerForC-token.h"


#include "lexical_analysis/LexerForC-configuration.h"

struct LexerForC_Token_tag;

 void     LexerForC_Token_construct(struct LexerForC_Token_tag*);
 void     LexerForC_Token_copy(struct LexerForC_Token_tag*, 
                                           const struct LexerForC_Token_tag*);
 void     LexerForC_Token_destruct(struct LexerForC_Token_tag*);


 void     LexerForC_Token_take_text(struct LexerForC_Token_tag* me, 
                                                const LexerForC_lexatom_t*    Begin, 
                                                const LexerForC_lexatom_t*    End);


typedef struct QUEX_SETTING_USER_CLASS_DECLARATION_EPILOG_EXT LexerForC_Token_tag {
    LexerForC_token_id_t                               id;
       LexerForC_token_line_n_t    line_n;
     LexerForC_token_column_n_t  column_n;

#   line 35 "/home/fschaef/prj/quex/git/quex/code_base/token/CDefault.qx"
    const LexerForC_lexatom_t* text;
#   line 63 "lexical_analysis/LexerForC-token.h"

#   line 36 "/home/fschaef/prj/quex/git/quex/code_base/token/CDefault.qx"
    size_t                   number;
#   line 67 "lexical_analysis/LexerForC-token.h"



#   line 87 "/home/fschaef/prj/quex/git/quex/code_base/token/CDefault.qx"

   /* Nothing here. */

#   line 75 "lexical_analysis/LexerForC-token.h"

} LexerForC_Token;


#endif /* QUEX_INCLUDE_GUARD_LexerForC__TOKEN__GENERATED */