/* -*- C++ -*-   vim: set syntax=cpp: 
 * (C) 2004-2017 Frank-Rene Schaefer
 * ABSOLUTELY NO WARRANTY
 */
#ifndef QUEX_INCLUDE_GUARD_Easy_Token__TOKEN__TOKEN__GENERATED
#define QUEX_INCLUDE_GUARD_Easy_Token__TOKEN__TOKEN__GENERATED

/* For '--token-class-only' the following option may not come directly
 * from the configuration file.                                        */

#   line 2 "/home/fschaef/prj/quex/git/quex/code_base/token/CDefault.qx"


#include <stdio.h>
#include <string.h>

#include <approach-2/lib/quex/types.h>
#include <approach-2/lib/quex/MemoryManager>
#include <approach-2/lib/quex/asserts>
#include <approach-2/lib/quex/standard_functions>

#include <approach-2/lib/lexeme/basics>
#include <approach-2/lib/lexeme/converter-from-lexeme>

struct Easy_Token_tag;



extern Easy_lexatom_t Easy_LexemeNull;
extern const char*       Easy_map_token_id_to_name(const Easy_token_id_t);



extern const char* Easy_Token_get_string(struct Easy_Token_tag* me,  
                                              char*                       buffer, 
                                              size_t                      BufferSize); 

#   line 38 "approach-2/Easy-token.h"


#include "approach-2/Easy-configuration.h"

struct Easy_Token_tag;

 void     Easy_Token_construct(struct Easy_Token_tag*);
 void     Easy_Token_copy(struct Easy_Token_tag*, 
                                           const struct Easy_Token_tag*);
 void     Easy_Token_destruct(struct Easy_Token_tag*);


 void     Easy_Token_take_text(struct Easy_Token_tag* me, 
                                                const Easy_lexatom_t*    Begin, 
                                                const Easy_lexatom_t*    End);


typedef struct QUEX_SETTING_USER_CLASS_DECLARATION_EPILOG_EXT Easy_Token_tag {
    Easy_token_id_t                               id;
       Easy_token_line_n_t    line_n;
     Easy_token_column_n_t  column_n;

#   line 35 "/home/fschaef/prj/quex/git/quex/code_base/token/CDefault.qx"
    const Easy_lexatom_t* text;
#   line 63 "approach-2/Easy-token.h"

#   line 36 "/home/fschaef/prj/quex/git/quex/code_base/token/CDefault.qx"
    size_t                   number;
#   line 67 "approach-2/Easy-token.h"



#   line 87 "/home/fschaef/prj/quex/git/quex/code_base/token/CDefault.qx"

   /* Nothing here. */

#   line 75 "approach-2/Easy-token.h"

} Easy_Token;


#endif /* QUEX_INCLUDE_GUARD_Easy__TOKEN__GENERATED */