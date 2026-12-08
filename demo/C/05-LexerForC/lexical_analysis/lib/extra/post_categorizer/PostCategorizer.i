/* -*- C++ -*- vim: set syntax=cpp: */
#ifndef QUEX_INCLUDE_GUARD_LexerForC__EXTRA__POST_CATEGORIZER__POST_CATEGORIZER_I
#define QUEX_INCLUDE_GUARD_LexerForC__EXTRA__POST_CATEGORIZER__POST_CATEGORIZER_I

#include "lexical_analysis/lib/extra/post_categorizer/PostCategorizer"
#include "lexical_analysis/lib/lexeme/basics"
#include "lexical_analysis/lib/lexeme/converter-from-lexeme"
#include "lexical_analysis/lib/quex/MemoryManager"
#include "lexical_analysis/lib/quex/standard_functions"
#include "lexical_analysis/lib/quex/debug_print"
#include "lexical_analysis/lib/quex/asserts"




 void
LexerForC_PostCategorizer__enter(LexerForC_Dictionary*    me, 
                                  const LexerForC_lexatom_t*  EntryName, 
                                  LexerForC_token_id_t        TokenID);
                          
 void          
LexerForC_PostCategorizer__insert(LexerForC_Dictionary*    me, 
                                   const LexerForC_lexatom_t*  EntryName, 
                                   LexerForC_token_id_t        TokenID);
                          
 LexerForC_token_id_t 
LexerForC_PostCategorizer__get_token_id(const LexerForC_Dictionary*  me,
                                         const LexerForC_lexatom_t*      Lexeme);

 void          
LexerForC_PostCategorizer__remove(LexerForC_Dictionary*    me, 
                                   const LexerForC_lexatom_t*  EntryName);
                          
 void          
LexerForC_PostCategorizer__clear(LexerForC_Dictionary* me);
                          
 void          
LexerForC_PostCategorizer__clear_recursively(LexerForC_Dictionary*      me, 
                                              LexerForC_DictionaryNode*  branch);
 int           
LexerForC_PostCategorizer__compare(LexerForC_DictionaryNode*  me, 
                                    LexerForC_lexatom_t           FirstCharacter, 
                                    const LexerForC_lexatom_t*    Remainder);

 LexerForC_DictionaryNode*  
LexerForC_PostCategorizer__allocate_node(const LexerForC_lexatom_t* Remainder);

 void 
LexerForC_PostCategorizer__free_node(LexerForC_DictionaryNode* node);

 LexerForC_DictionaryNode*
LexerForC_PostCategorizer__find(const LexerForC_Dictionary* me, 
                                 const LexerForC_lexatom_t*     EntryName);



  LexerForC_DictionaryNode*  
LexerForC_PostCategorizer__allocate_node(const LexerForC_lexatom_t* Remainder)
{
    const size_t  RemainderL = LexerForC_lexeme_length(Remainder);
    /* Allocate in one beat: base and remainder: 
     *
     *   [Base   |Remainder             ]
     *
     * Then bend the base->name_remainder to the Remainder part of the allocated
     * memory. Note, that this is not very efficient, since one should try to allocate
     * the small node objects and refer to the remainder only when necessary. This
     * would reduce cache misses.                                                      */
    const size_t   BaseSize      = sizeof(LexerForC_DictionaryNode);
    /* Length + 1 == memory size (terminating zero) */
    const size_t   RemainderSize = sizeof(LexerForC_lexatom_t) * (RemainderL + 1);
    uint8_t*       base          = 
                      (uint8_t*)
                      quex_MemoryManager_allocate(BaseSize + RemainderSize, 
                                                     E_MemoryObjectType_POST_CATEGORIZER_NODE);
    ((LexerForC_DictionaryNode*)base)->name_remainder = (const LexerForC_lexatom_t*)(base + BaseSize);
    return (LexerForC_DictionaryNode*)base;
}

  void 
LexerForC_PostCategorizer__free_node(LexerForC_DictionaryNode* node)
{ 
    if( ! node ) return;
    
    quex_MemoryManager_free((void*)node, 
                               E_MemoryObjectType_POST_CATEGORIZER_NODE); 
}

 LexerForC_DictionaryNode* 
LexerForC_DictionaryNode_new(LexerForC_lexatom_t         FirstCharacter,
                              const LexerForC_lexatom_t*  Remainder,
                              LexerForC_token_id_t        TokenID)
{
    LexerForC_DictionaryNode* me = LexerForC_PostCategorizer__allocate_node(Remainder);

    me->name_first_character = FirstCharacter;
    me->name_remainder       = Remainder;
    me->token_id             = TokenID;
    me->lesser               = 0x0;
    me->greater              = 0x0;

    return me;
}

 bool
LexerForC_PostCategorizer_construct(LexerForC_Dictionary* me)
{
    me->root = 0x0;

    me->enter         = LexerForC_PostCategorizer__enter;
    me->remove        = LexerForC_PostCategorizer__remove;
    me->get_token_id  = LexerForC_PostCategorizer__get_token_id;
    me->clear         = LexerForC_PostCategorizer__clear;
    me->print_this    = LexerForC_PostCategorizer_print_this;
    me->destruct_self = LexerForC_PostCategorizer__clear;

    return true;
}

 void
LexerForC_PostCategorizer_destruct(LexerForC_Dictionary* me)
{
    LexerForC_PostCategorizer__clear(me);
}

 int
LexerForC_PostCategorizer__compare(LexerForC_DictionaryNode* me, 
                                    LexerForC_lexatom_t          FirstCharacter, 
                                    const LexerForC_lexatom_t*   Remainder)
    /* Returns: '0'   if both strings are the same
       '< 0' string 0 < string 1
       '> 0' string 0 > string 1           */
{
    const LexerForC_lexatom_t* it0 = 0x0;
    const LexerForC_lexatom_t* it1 = 0x0;

    if     ( FirstCharacter > me->name_first_character ) return 1;
    else if( FirstCharacter < me->name_first_character ) return -1;
    else {
        /* Implementation according to: P.J. Plauger, "The Standard C Library", 1992 */
        it0 = Remainder;
        it1 = me->name_remainder;
        for(; *it0 == *it1; ++it0, ++it1) {
            /* Both letters are the same and == 0?
             * => both reach terminall zero without being different. */
            if( *it0 == 0 ) return 0;
        }
        return (int)(*it0) - (int)(*it1);
    }
}

 void
LexerForC_PostCategorizer__enter(LexerForC_Dictionary* me,
                                  const LexerForC_lexatom_t*  EntryName, 
                                  const LexerForC_token_id_t    TokenID)
{
    LexerForC_lexatom_t           FirstCharacter = EntryName[0];
    const LexerForC_lexatom_t*    Remainder = FirstCharacter == 0x0 ? 0x0 : EntryName + 1;
    LexerForC_DictionaryNode*    node      = me->root;
    LexerForC_DictionaryNode*    prev_node = 0x0;
    int                           result = 0;

    if( me->root == 0x0 ) {
        me->root = LexerForC_DictionaryNode_new(FirstCharacter, Remainder, TokenID);
        return;
    }
    while( node != 0x0 ) {
        prev_node = node;
        result    = LexerForC_PostCategorizer__compare(node, FirstCharacter, Remainder);
        if     ( result > 0 ) node = node->greater;
        else if( result < 0 ) node = node->lesser;
        else                  return; /* Node with that name already exists */
    }
    __quex_assert( prev_node != 0x0 );
    __quex_assert( result != 0 );

    if( result > 0 ) 
        prev_node->greater = LexerForC_DictionaryNode_new(FirstCharacter, Remainder, TokenID);
    else 
        prev_node->lesser  = LexerForC_DictionaryNode_new(FirstCharacter, Remainder, TokenID);
}

 void
LexerForC_PostCategorizer__remove(LexerForC_Dictionary*  me,
                                   const LexerForC_lexatom_t*   EntryName)
{
    int                         result = 0;
    LexerForC_lexatom_t           FirstCharacter = EntryName[0];
    const LexerForC_lexatom_t*    Remainder = FirstCharacter == 0x0 ? 0x0 : EntryName + 1;
    LexerForC_DictionaryNode*  node   = 0x0;
    LexerForC_DictionaryNode*  parent = 0x0;
    LexerForC_DictionaryNode*  found  = me->root;

    __quex_assert( found != 0x0 );
    while( 1 + 1 == 2 ) {
        result = LexerForC_PostCategorizer__compare(found, FirstCharacter, Remainder);

        /* result == 0: found's name == EntryName 
         * On 'break': If found == root then parent = 0x0 which triggers a special treatment. */
        if( result == 0 ) break;

        parent = found;

        if     ( result > 0 )  found = found->greater;
        else if( result < 0 ) found = found->lesser;

        if( found == 0x0 ) return; /* Not found name with that name */
    };
    /* Found a node with 'EntryName' */

    /* Remove node and re-order tree */
    if( ! parent ) {
        if( found->lesser ) {
            for(node = found->lesser; node->greater != 0x0; node = node->greater );
            node->greater = found->greater;
            me->root      = found->lesser;
        } else {
            me->root      = found->greater;
        }
    }
    else if( found == parent->lesser ) {
        /* (1) 'found' is the 'lesser' child of the parent:
         *
         *                 (parent's greater tree)
         *                /
         *        (parent)        (greater tree)
         *               \       /
         *                (found)
         *                       \
         *                        (lesser tree)
         *
         *     All subnodes of (greater tree) are greater than all subnodes in (lesser tree).
         *     => (i) mount (lesser tree) to the least node of (greater tree).                
         *     Anything in the subtree of 'found' is lesser than anything in 'parent's 
         *     greater tree.
         *     => (ii) mount (greater tree) to the least node of the (parent's greater tree). */
        /* parent != 0x0, see above */
        if( found->greater ) {
            for(node = found->greater; node->lesser != 0x0; node = node->lesser );
            node->lesser   = found->lesser;
            parent->lesser = found->greater;
        } else {
            parent->lesser = found->lesser;
        }

    } else {
        /* (2) 'found' is the 'greater' child of the parent:
         *
         *     (i)  mount (greater tree) to the greatest node of (greater tree).                  
         *     (ii) mount (lesser tree) to the greatest node of the (parent's lesser tree). */
        /* parent != 0x0, see above */
        if( found->lesser ) {
            for(node = found->lesser; node->greater != 0x0; node = node->greater );
            node->greater   = found->greater;
            parent->greater = found->lesser;
        } else {
            parent->greater = found->greater;
        }
    }
    LexerForC_PostCategorizer__free_node(found);
}

 LexerForC_DictionaryNode*
LexerForC_PostCategorizer__find(const LexerForC_Dictionary*  me, 
                                 const LexerForC_lexatom_t*      EntryName)
{
    LexerForC_lexatom_t           FirstCharacter = EntryName[0];
    const LexerForC_lexatom_t*    Remainder      = FirstCharacter == 0x0 ? 0x0 : EntryName + 1;
    LexerForC_DictionaryNode*  node           = me->root;

    while( node != 0x0 ) {
        int result = LexerForC_PostCategorizer__compare(node, FirstCharacter, Remainder);

        if     ( result > 0 ) node = node->greater;
        else if( result < 0 ) node = node->lesser;
        else                  return node;
    }
    return 0x0;
}

 void
LexerForC_PostCategorizer__clear_recursively(LexerForC_Dictionary*      me, 
                                             LexerForC_DictionaryNode*  branch)
{
    __quex_assert(branch);

    if( branch->lesser )  LexerForC_PostCategorizer__clear_recursively(me, branch->lesser);
    if( branch->greater ) LexerForC_PostCategorizer__clear_recursively(me, branch->greater);
    LexerForC_PostCategorizer__free_node(branch);
}

 LexerForC_token_id_t 
LexerForC_PostCategorizer__get_token_id(const LexerForC_Dictionary*  me,
                                         const LexerForC_lexatom_t*      Lexeme)
{
    LexerForC_DictionaryNode* found = LexerForC_PostCategorizer__find(me, Lexeme);
    if( ! found ) return  QUEX_TKN_TERMINATION;
    return found->token_id;
}

 void
LexerForC_PostCategorizer__clear(LexerForC_Dictionary* me)
{
    if( ! me->root ) return;
    LexerForC_PostCategorizer__clear_recursively(me, me->root);
    me->root = (LexerForC_DictionaryNode*)0;
}

 void
LexerForC_PostCategorizer_resources_absent_mark(LexerForC_Dictionary* me)
{ 
    me->root = (LexerForC_DictionaryNode*)0;
}

 bool
LexerForC_PostCategorizer_resources_absent(LexerForC_Dictionary* me)
{ 
    return me->root == (LexerForC_DictionaryNode*)0;
}

 void
LexerForC_PostCategorizer__print_tree(LexerForC_DictionaryNode* node, int Depth)
{
    int i = 0;
    if( ! node ) {
        for(i=0; i<Depth; ++i) QUEX_DEBUG_PRINT("        ");
        QUEX_DEBUG_PRINT("[EMPTY]\n");
        return;
    }

    LexerForC_PostCategorizer__print_tree(node->greater, Depth + 1);

    for(i=0; i < Depth + 1; ++i) QUEX_DEBUG_PRINT("        ");
    QUEX_DEBUG_PRINT("/\n");

    for(i=0; i<Depth; ++i) QUEX_DEBUG_PRINT("        ");
    {
        uint8_t                  drain[256];
        uint8_t*                 drain_p     = &drain[0];
        uint8_t*                 remainder_p = (uint8_t*)0; 
        const LexerForC_lexatom_t* source_p     = (LexerForC_lexatom_t*)&node->name_first_character;
        const LexerForC_lexatom_t* source_end_p = &source_p[1];

        /* Convert the first character                                       */
        LexerForC_lexeme_nnzt_to_utf8(&source_p, source_end_p, &drain_p, &drain[256]);

        *drain_p++   = '\0';
        remainder_p  = drain_p;
        source_p     = (LexerForC_lexatom_t*)node->name_remainder;
        source_end_p = &source_p[LexerForC_lexeme_length((LexerForC_lexatom_t*)source_p) + 1];

        /* Convert the remainder                                             */
        LexerForC_lexeme_nnzt_to_utf8(&source_p, source_end_p, &drain_p, &drain[256]);

        QUEX_DEBUG_PRINT3("[%s]%s: %i\n", &drain[0], remainder_p, 
                          (int)node->token_id);
    }

    for(i=0; i<Depth + 1; ++i) QUEX_DEBUG_PRINT("        ");
    QUEX_DEBUG_PRINT("\\\n");

    LexerForC_PostCategorizer__print_tree(node->lesser, Depth + 1);
}

 void
LexerForC_PostCategorizer_print_this(LexerForC_Dictionary* me)
{
    LexerForC_PostCategorizer__print_tree(me->root, 0);
}






#include "lexical_analysis/lib/lexeme/basics.i"

#endif /* QUEX_INCLUDE_GUARD_LexerForC__EXTRA__POST_CATEGORIZER__POST_CATEGORIZER_I */
