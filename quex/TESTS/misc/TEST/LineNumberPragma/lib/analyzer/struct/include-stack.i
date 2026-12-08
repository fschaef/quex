/* -*- C++ -*- vim:set syntax=cpp:
 *
 * INCLUSION: Include lexical analysis of a new input stream.
 *
 * The current state of the lexical analyzer is stored on a stack in a
 * 'memento'. Then, it is initialized for analysis of the new input stream.
 * When the new input stream terminates, the memento is popped from the stack
 * and the according state is re-established. This process of 'nesting
 * analysis' may be used recursively.
 *
 * PUSH: 'include'
 *
 *   -- Takes over any OWNERSHIP! 
 *   -- Include may fail, but it never throws an exception!
 *      Failure is notified by the '.error_code' flag.
 *   -- '.receive()' may always be called, but that function might return
 *      immediately if '.error_code' is not 'NONE'.
 *   -- The destructor can be called safely for any object that has been 
 *      'included'--even if the inclusion failed.
 *
 * FAILURE => Current lexical analyzer object remains as it is!
 *            Overtaken objects are deleted!
 *
 * POP: 'return from include'
 *
 *   -- never fails, never throws exceptions.
 *
 *______________________________________________________________________________
 * INSIGHT: 
 *
 *    The process of 'include_push' consists of two major phases:
 * 
 *    (1) New resources are allocated. In that phases FAILURES MAY OCCUR. 
 *        If errors occur, the lexer is still UNTOUCHED!
 *
 *    (2) All allocation has been done. SUCCESS IS GRANTED. 
 *        Only then, the lexer object is assigned new content.
 * 
 * The *pivot point* of 'success granted' is inside the function 
 * 'include_push_core()'. If it returns != NULL, success is granted.
 * Anything that might fail, *must happen before* the call to this function.
 * The exact 'pivot point' is marked in a comment by '[PIVOT POINT]'.
 *______________________________________________________________________________
 *
 * (C) 2004-2017 Frank-Rene Schaefer
 *____________________________________________________________________________*/
#ifndef  QUEX_INCLUDE_GUARD_LineNumberPragma__ANALYZER__STRUCT__INCLUDE_STACK_I
#define  QUEX_INCLUDE_GUARD_LineNumberPragma__ANALYZER__STRUCT__INCLUDE_STACK_I




inline bool
LineNumberPragma_Memento_construct(LineNumberPragma_Memento* memento,
                             LineNumberPragma* me,
                             const char*         InputNameP);


inline bool
LineNumberPragma_MF_include_push_file_name(LineNumberPragma*     me,
                                  const char*             FileName, 
                                  quex::Converter*   new_converter /* = 0 */)
{
    quex::ByteLoader*  new_byte_loader;

    new_byte_loader = quex::ByteLoader_FILE_new_from_file_name(FileName);
    if( ! new_byte_loader ) {
        LineNumberPragma_MF_error_code_set_if_first(me, E_Error_File_OpenFailed);
        goto ERROR_0;
    }
    else if( ! LineNumberPragma_MF_include_push_ByteLoader(me, FileName, new_byte_loader, new_converter) ) {
        goto ERROR_1;
    }
    return true;

    /* ERROR CASES: Free Resources ___________________________________________*/
ERROR_0:
    quex::Converter_delete(&new_converter);
ERROR_1:
    /* All resource freeing is done in called functions.                      */
    return false;
}


/* USE: byte_loader = quex::ByteLoader_FILE_new(fh, BinaryModeF);
 *      byte_loader = quex::ByteLoader_stream_new(istream_p, BinaryModeF);
 *      byte_loader = quex::ByteLoader_wstream_new(wistream_p, BinaryModeF);
 *      ...
 *      Unit Test's StrangeStreams:
 *      byte_loader = quex::ByteLoader_stream_new(strangestr_p, false);  */
inline bool
LineNumberPragma_MF_include_push_ByteLoader(LineNumberPragma*     me,
                                      const char*             InputName,
                                      quex::ByteLoader*  new_byte_loader,
                                      quex::Converter*   new_converter /* = 0 */)
{
    LineNumberPragma_LexatomLoader* new_filler;

    new_filler = LineNumberPragma_LexatomLoader_new(new_byte_loader, new_converter);
    if( ! new_filler ) {
        LineNumberPragma_MF_error_code_set_if_first(me, E_Error_Allocation_LexatomLoader_Failed);
        goto ERROR_0;
    }
    else if( me->buffer.filler )
    {
        /* Overtake the byte order reversion behavior of including filler.    */                                                
        new_filler->_byte_order_reversion_active_f = \
                              me->buffer.filler->_byte_order_reversion_active_f;
    }

    if( ! LineNumberPragma_MF_include_push_core(me, InputName, (LineNumberPragma_Buffer*)0,
                                          new_filler) ) {
        goto ERROR_1;
    }
    return true;

    /* ERROR CASES: Free Resources ___________________________________________*/
ERROR_1:
    if( new_filler ) {
        new_filler->destruct(new_filler); 
        quex::MemoryManager_free((void*)new_filler, E_MemoryObjectType_BUFFER_FILLER);
    }
    return false;
ERROR_0:
    quex::ByteLoader_delete(&new_byte_loader);
    quex::Converter_delete(&new_converter);
    return false;
}

inline bool
LineNumberPragma_MF_include_push_memory(LineNumberPragma* me,
                                  const char*         InputName,
                                  LineNumberPragma_lexatom_t*  Memory,
                                  const size_t        MemorySize,
                                  LineNumberPragma_lexatom_t*  EndOfFileP)
/* When memory is provided from extern, the 'external entity' is
 * responsible for filling it. There is no 'file/stream handle', no 'byte
 * loader', and 'no buffer filler'.                                           */
{
    LineNumberPragma_Buffer    new_buffer;

    if( LineNumberPragma_Buffer_has_intersection(&me->buffer, Memory, (ptrdiff_t)MemorySize) ) {
        LineNumberPragma_MF_error_code_set_if_first(me, E_Error_ProvidedExternal_Memory_Intersects);
        goto ERROR_0;
    }
    else if( ! LineNumberPragma_BufferMemory_check_chunk(Memory, MemorySize, EndOfFileP) ) {
        LineNumberPragma_MF_error_code_set_if_first(me, E_Error_ProvidedExternal_Memory_Corrupt);
        goto ERROR_0;
    }
    else if( me->error_code != E_Error_None ) {
        LineNumberPragma_MF_error_code_set_if_first(me, E_Error_IncludePush_OnError);
        goto ERROR_0;
    }

    /* The 'new_buffer' is only copied including the reference to the new 
     * memory. However, the box object 'new_buffer' is left alone.            */
    LineNumberPragma_Buffer_construct(&new_buffer, 
                                (LineNumberPragma_LexatomLoader*)0,
                                Memory, MemorySize, EndOfFileP,
                                QUEX_LineNumberPragma_SETTING_BUFFER_FALLBACK_N,
                                E_Ownership_EXTERNAL,
                                (LineNumberPragma_Buffer*)0);
    new_buffer.event = me->buffer.event;              /* Plain copy suffices. */

    if( ! LineNumberPragma_MF_include_push_core(me, InputName, &new_buffer,
                                          (LineNumberPragma_LexatomLoader*)0) ) {
        goto ERROR_1;
    }
    return true;

    /* ERROR CASES: Free Resources ___________________________________________*/
ERROR_1:
    LineNumberPragma_Buffer_destruct(&new_buffer);
ERROR_0:
    return false;
}

inline bool
LineNumberPragma_MF_include_push_core(LineNumberPragma*       me,
                                const char*               InputNameP,
                                LineNumberPragma_Buffer*        new_buffer,
                                LineNumberPragma_LexatomLoader* new_filler)
{
    char*              new_input_name;
    LineNumberPragma_Memento* memento;
    
    new_input_name = quex::MemoryManager_clone_string(InputNameP);
    if( ! new_input_name ) {
        LineNumberPragma_MF_error_code_set_if_first(me, E_Error_InputName_Set_Failed);
        goto ERROR_0;
    }

    memento = (LineNumberPragma_Memento*)quex::MemoryManager_allocate(
                      sizeof(LineNumberPragma_Memento), E_MemoryObjectType_MEMENTO);
    if( ! memento ) {
        goto ERROR_1;
    }
    else if( ! LineNumberPragma_Memento_construct(memento, me, InputNameP) ) {
        goto ERROR_2;
    }
    else if( ! new_buffer ) {
        /* Buffer pointers are already copied into 'memento->buffer'.
         * Construct the new buffer directly into the current buffer.         */
        if( ! LineNumberPragma_Buffer_nested_construct(&me->buffer, &memento->buffer, 
                                                 new_filler) ) {
            goto ERROR_3;
        }
    }
    else {
        LineNumberPragma_Buffer_shallow_copy(&me->buffer, new_buffer);
    }

    __quex_assert(me->buffer.begin(&me->buffer) != memento->buffer.begin(&memento->buffer));
    LineNumberPragma_Buffer_assert_consistency(&memento->buffer);
    LineNumberPragma_Buffer_assert_consistency(&me->buffer);

     (void)LineNumberPragma_Counter_construct(&me->counter);

    me->__input_name    = new_input_name;
    me->_parent_memento = memento; 
    return true;
 
ERROR_3:
    LineNumberPragma_Buffer_shallow_copy(&me->buffer, &memento->buffer);
ERROR_2:
    quex::MemoryManager_free(memento, E_MemoryObjectType_MEMENTO);
ERROR_1:
    quex::MemoryManager_free(new_input_name, E_MemoryObjectType_MEMENTO);
ERROR_0:
    return false;
}

inline bool
LineNumberPragma_Memento_construct(LineNumberPragma_Memento* memento,
                             LineNumberPragma* me,
                             const char*         InputNameP)
{
    /* The 'buffer->_memory.including_buffer' must point to the buffer with
     * its address in the 'memento'. Thus, the including buffer must be copied
     * to the memento first.                                                  */
    LineNumberPragma_Buffer_shallow_copy(&memento->buffer, &me->buffer);

    /* Use placement 'new' for explicit call of constructor. 
     * Necessary in C++: Call to constructor for user defined members.        */
     new ((void*)memento) LineNumberPragma_Memento;

    /* 'memento->__input_name' points to previously allocated memory.         */
    memento->__input_name              = me->__input_name;
    memento->_parent_memento           = me->_parent_memento;
    memento->__current_mode_p          = me->__current_mode_p; 
    memento->current_analyzer_function = me->current_analyzer_function;
#   if defined(QUEX_OPTION_ASSERTS)
    memento->DEBUG_analyzer_function_at_entry = me->DEBUG_analyzer_function_at_entry;
#   endif
     memento->counter         = me->counter; /* Plain copy is ok.  */ 

    /* Deriberately not subject to include handling:
     *    -- Mode stack.
     *    -- Token and token queues.
     *    -- Post categorizer.                                                */

    /* When 'user_memento_pack()' is called, nothing has been done to the 
     * current lexical analyzer object, yet!                                  */
    if( ! LineNumberPragma_user_memento_pack(me, InputNameP, memento) ) {
        LineNumberPragma_MF_error_code_set_if_first(me, E_Error_UserMementoPack_Failed);
        return false;
    }
    return true;
}   

inline bool
LineNumberPragma_MF_include_pop(LineNumberPragma* me)
/* RETURNS: true, if there was a memento that has been restored. 
 *          false, else.                                                     */
{
    LineNumberPragma_Memento* memento;
    
    /* Not included? return 'false' to indicate we're on the top level       */
    if( ! me->_parent_memento ) {
        LineNumberPragma_MF_error_code_set_if_first(me, E_Error_IncludePopOnEmptyStack);
        return false;                             
    }

    memento = me->_parent_memento;
                                                                            
    /* Buffer_destruct() takes care of propper destructor calls for byte-
     * loaders, buffer fillers, and converters.                              */
    __quex_assert(me->buffer.begin(&me->buffer) != memento->buffer.begin(&memento->buffer));
    LineNumberPragma_Buffer_destruct(&me->buffer);                              

    me->_parent_memento = memento->_parent_memento;
    /* memento_unpack():                                                    
     *    => Current mode                                                   
     *           => __current_mode_p                                        
     *              current_analyzer_function                                           
     *              DEBUG_analyzer_function_at_entry                                       
     *    => Line/Column Counters                                           
     *                                                                      
     * Unchanged by memento_unpack():                                       
     *    -- Mode stack                                                     
     *    -- Tokens and token queues.                                       
     *    -- Accumulator.                                                   
     *    -- Post categorizer.                                              
     *    -- File handle by constructor                                      */
                                                                            
    /* Copy Back of content that was stored upon inclusion.                  */

    if( me->__input_name ) {
        quex::MemoryManager_free(me->__input_name, E_MemoryObjectType_BUFFER_MEMORY);
    }
    /* 'memento->__input_name' points to previously allocated memory.        
     * 'me->__input_name' takes ownership again over allocated memory.       */
    me->__input_name                     = memento->__input_name;
    LineNumberPragma_Buffer_shallow_copy(&me->buffer, &memento->buffer);

    me->__current_mode_p                 = memento->__current_mode_p; 
    me->current_analyzer_function        = memento->current_analyzer_function;
#   if defined(QUEX_OPTION_ASSERTS)
    me->DEBUG_analyzer_function_at_entry = memento->DEBUG_analyzer_function_at_entry;
#   endif
     me->counter                = memento->counter;

    LineNumberPragma_user_memento_unpack(me, memento);

    /* Counterpart to placement new: Explicit destructor call.
     * Necessary in C++: Trigger call to destructor for user defined members.*/
     memento->~LineNumberPragma_Memento();

    quex::MemoryManager_free((void*)memento, E_MemoryObjectType_MEMENTO); 

    /* Return to including file succesful                                    */
    return true;
}
     
inline void
LineNumberPragma_MF_include_stack_delete(LineNumberPragma* me)
{
    /* Avoid 'E_Error_IncludePopOnEmptyStack'. Check before.                 */
    if( ! me->_parent_memento ) return;
    while( LineNumberPragma_MF_include_pop(me) );
}

inline bool
LineNumberPragma_MF_include_detect_recursion(LineNumberPragma* me,
                                       const char*         InputName)
{
    LineNumberPragma_Memento* iterator;
    for(iterator = me->_parent_memento; iterator ; 
        iterator = iterator->_parent_memento ) {
        if( std::strcmp(iterator->__input_name, InputName) == 0 ) {
            return true;
        }
    }
    return false;
}



#endif /*  QUEX_INCLUDE_GUARD_LineNumberPragma__ANALYZER__STRUCT__INCLUDE_STACK_I */
