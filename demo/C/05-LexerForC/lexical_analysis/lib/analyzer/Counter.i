#ifndef QUEX_INCLUDE_GUARD_LexerForC__ANALYZER__COUNTER_I
#define QUEX_INCLUDE_GUARD_LexerForC__ANALYZER__COUNTER_I

#include "lexical_analysis/lib/definitions"
#include "lexical_analysis/lib/analyzer/asserts"
#include "lexical_analysis/lib/analyzer/Counter"



 bool
LexerForC_Counter_construct(LexerForC_Counter* me)
{
       me->_line_number_at_begin   = (size_t)1;
       me->_line_number_at_end     = (size_t)1;
     me->_column_number_at_begin = (size_t)1;
     me->_column_number_at_end   = (size_t)1;

    
    return true;
}

 void
LexerForC_Counter_resources_absent_mark(LexerForC_Counter* me)
{
     me->_line_number_at_begin               = (size_t)0;
     me->_line_number_at_end                 = (size_t)0;
     me->_column_number_at_begin           = (size_t)0;
     me->_column_number_at_end             = (size_t)0;
    
    
}

 bool
LexerForC_Counter_resources_absent(LexerForC_Counter* me)
{
     if( me->_line_number_at_begin               != (size_t)0) return false;
     if( me->_line_number_at_end                 != (size_t)0) return false;
     if( me->_column_number_at_begin           != (size_t)0) return false;
     if( me->_column_number_at_end             != (size_t)0) return false;
    
    
    return true;
}


 void 
LexerForC_Counter_print_this(LexerForC_Counter* me)
{
    

    QUEX_DEBUG_PRINT("  counter: ");
    if( LexerForC_Counter_resources_absent(me) ) {
        QUEX_DEBUG_PRINT("<unitialized>\n");
        return;
    }
    QUEX_DEBUG_PRINT("{\n");


    QUEX_DEBUG_PRINT1("    _line_number_at_begin:   %i;\n", (int)me->_line_number_at_begin);
    QUEX_DEBUG_PRINT1("    _line_number_at_end:     %i;\n", (int)me->_line_number_at_end);


    QUEX_DEBUG_PRINT1("    _column_number_at_begin: %i;\n", (int)me->_column_number_at_begin);
    QUEX_DEBUG_PRINT1("    _column_number_at_end:   %i;\n", (int)me->_column_number_at_end);


    QUEX_DEBUG_PRINT("  }\n");
}




#ifdef QUEX_OPTION_ASSERTS
 void
LexerForC_Counter_assert_consistency(LexerForC_Counter* me)
{

    /* The line number can never decrease.                                   */ 
    __quex_assert(me->_line_number_at_begin <= me->_line_number_at_end);            
    /* Line number remained the same => column number *must* have increased. */ 
    /* There is not pattern of a length less than 1                          */ 
    if(me->_line_number_at_begin == me->_line_number_at_end ) {                     
        __quex_assert(me->_column_number_at_begin < me->_column_number_at_end);     
    }                                                                                   


    /* If only column numbers are counted, then no assumptions can be made 
     * about increase or decrease. If a newline appears, for example, the 
     * column number may decrease.                                            */
}
#endif



#endif /* QUEX_INCLUDE_GUARD_LexerForC__ANALYZER__COUNTER_I */

