/* -*- C++ -*-   vim: set syntax=cpp: 
 * (C) 2004-2017 Frank-Rene Schaefer
 * ABSOLUTELY NO WARRANTY
 */
#ifndef QUEX_INCLUDE_GUARD_Simple_Token__TOKEN__TOKEN__GENERATED
#define QUEX_INCLUDE_GUARD_Simple_Token__TOKEN__TOKEN__GENERATED

/* For '--token-class-only' the following option may not come directly
 * from the configuration file.                                        */

#   line 2 "/home/fschaef/prj/quex/git/quex/code_base/token/CDefault.qx"


#include <stdio.h>
#include <string.h>

#include <Simple/lib/quex/types.h>
#include <Simple/lib/quex/MemoryManager>
#include <Simple/lib/quex/asserts>
#include <Simple/lib/quex/standard_functions>

#include <Simple/lib/lexeme/basics>
#include <Simple/lib/lexeme/converter-from-lexeme>

struct Simple_Token_tag;



extern Simple_lexatom_t Simple_LexemeNull;
extern const char*       Simple_map_token_id_to_name(const Simple_token_id_t);



extern const char* Simple_Token_get_string(struct Simple_Token_tag* me,  
                                              char*                       buffer, 
                                              size_t                      BufferSize); 

#   line 38 "Simple/Simple-token.h"


#include "Simple/Simple-configuration.h"

struct Simple_Token_tag;

 void     Simple_Token_construct(struct Simple_Token_tag*);
 void     Simple_Token_copy(struct Simple_Token_tag*, 
                                           const struct Simple_Token_tag*);
 void     Simple_Token_destruct(struct Simple_Token_tag*);


 void     Simple_Token_take_text(struct Simple_Token_tag* me, 
                                                const Simple_lexatom_t*    Begin, 
                                                const Simple_lexatom_t*    End);


typedef struct QUEX_SETTING_USER_CLASS_DECLARATION_EPILOG_EXT Simple_Token_tag {
    Simple_token_id_t                               id;
       Simple_token_line_n_t    line_n;
     Simple_token_column_n_t  column_n;

#   line 35 "/home/fschaef/prj/quex/git/quex/code_base/token/CDefault.qx"
    const Simple_lexatom_t* text;
#   line 63 "Simple/Simple-token.h"

#   line 36 "/home/fschaef/prj/quex/git/quex/code_base/token/CDefault.qx"
    size_t                   number;
#   line 67 "Simple/Simple-token.h"



#   line 87 "/home/fschaef/prj/quex/git/quex/code_base/token/CDefault.qx"

   /* Nothing here. */

#   line 75 "Simple/Simple-token.h"

} Simple_Token;


#endif /* QUEX_INCLUDE_GUARD_Simple__TOKEN__GENERATED */