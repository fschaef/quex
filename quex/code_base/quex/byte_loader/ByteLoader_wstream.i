/* vim: set ft=c:
 * (C) Frank-Rene Schaefer */
#ifndef  QUEX_INCLUDE_GUARD__QUEX__BYTE_LOADER__BYTE_LOADER_WSTREAM_I
#define  QUEX_INCLUDE_GUARD__QUEX__BYTE_LOADER__BYTE_LOADER_WSTREAM_I

#if defined(__cplusplus) && ! defined(QUEX_OPTION_WCHAR_T_DISABLED_EXT)


$$<Cpp>--------------------------------------------------------------------------
#define BASE (*me)
$$-----------------------------------------------------------------------------
$$<C>--------------------------------------------------------------------------
#define BASE me->base
$$-----------------------------------------------------------------------------

#include <locale>
#include <fstream>
#include <sstream>
$$INC: quex/byte_loader/ByteLoader_wstream$$

QUEX_NAMESPACE_QUEX_OPEN

extern QUEX_TYPE_STREAM_POSITION  QUEX_NAME_LIB(ByteLoader_wstream_tell)(QUEX_GNAME_LIB(ByteLoader)* me);
extern QUEX_TYPE_STREAM_POSITION  QUEX_NAME_LIB(ByteLoader_wstream_seek)(QUEX_GNAME_LIB(ByteLoader)* me, 
                                                                         QUEX_TYPE_STREAM_POSITION Pos);
extern size_t                     QUEX_NAME_LIB(ByteLoader_wstream_load)(QUEX_GNAME_LIB(ByteLoader)* me, 
                                                                         void*                  buffer, 
                                                                         const size_t           ByteN, 
                                                                         bool*                  end_of_stream_f);
extern void                       QUEX_NAME_LIB(ByteLoader_wstream_destruct)(QUEX_GNAME_LIB(ByteLoader)* me);
extern void                       QUEX_NAME_LIB(ByteLoader_wstream_print_this)(QUEX_GNAME_LIB(ByteLoader)* me);
extern bool                       QUEX_NAME_LIB(ByteLoader_wstream_compare_handle)(const QUEX_GNAME_LIB(ByteLoader)* alter_ego_A, 
                                                                                   const QUEX_GNAME_LIB(ByteLoader)* alter_ego_B);

$$<Cpp>------------------------------------------------------------------------
QUEX_NAME_LIB(ByteLoader_wstream)::QUEX_NAME_LIB(ByteLoader_wstream)(std::wistream* sh, bool BinaryModeF /* = false */)
{
    (void)QUEX_NAME_LIB(ByteLoader_wstream_construct)(this, sh);
}
QUEX_NAME_LIB(ByteLoader_wstream)::QUEX_NAME_LIB(ByteLoader_wstream)(const char*        FileName,
                                                                     const std::locale* locale /* = nullptr */)
{
    (void)QUEX_NAME_LIB(ByteLoader_wstream_construct_from_file_name)(this, FileName, locale); 
}
$$-----------------------------------------------------------------------------

QUEX_GNAME_LIB(ByteLoader)*
QUEX_NAME_LIB(ByteLoader_wstream_new)(std::wistream* sh, bool BinaryModeF /* = false */)
{
    QUEX_GNAME_LIB(ByteLoader_wstream)* me;

    if( ! sh ) return (QUEX_GNAME_LIB(ByteLoader)*)0;

    me = (QUEX_GNAME_LIB(ByteLoader_wstream)*)QUEX_GNAME_LIB(MemoryManager_allocate)(sizeof(QUEX_GNAME_LIB(ByteLoader_wstream)),
                                                                       E_MemoryObjectType_BYTE_LOADER);
    if( ! me ) {
        return (QUEX_GNAME_LIB(ByteLoader)*)0;
    } 
    else if( ! QUEX_GNAME_LIB(ByteLoader_wstream_construct)(me, sh) ) {
        QUEX_GNAME_LIB(MemoryManager_free)(me, E_MemoryObjectType_BYTE_LOADER);
        return (QUEX_GNAME_LIB(ByteLoader)*)0;
    }
    else {
        BASE.ownership = E_Ownership_LEXICAL_ANALYZER;
        return me;
    }
}

QUEX_GNAME_LIB(ByteLoader)*    
QUEX_NAME_LIB(ByteLoader_wstream_new_from_file_name)(const char*        FileName, 
                                                     const std::locale* locale /* = nullptr */)
{
    QUEX_GNAME_LIB(ByteLoader_wstream)* me;

    me = (QUEX_GNAME_LIB(ByteLoader_wstream)*)QUEX_GNAME_LIB(MemoryManager_allocate)(sizeof(QUEX_GNAME_LIB(ByteLoader_wstream)),
                                                                     E_MemoryObjectType_BYTE_LOADER);
    if( ! me ) {
        return (QUEX_GNAME_LIB(ByteLoader)*)0;
    }
    else if( ! QUEX_GNAME_LIB(ByteLoader_wstream_construct_from_file_name)(me, FileName, locale) ) {
        QUEX_GNAME_LIB(MemoryManager_free)(me, E_MemoryObjectType_BYTE_LOADER);
        return (QUEX_GNAME_LIB(ByteLoader)*)0;
    }
    else {
        me->ownership = E_Ownership_LEXICAL_ANALYZER;
        return me;
    }
}

bool
QUEX_NAME_LIB(ByteLoader_wstream_construct_from_file_name)(QUEX_GNAME_LIB(ByteLoader_wstream)* me, 
                                                           const char*                         FileName, 
                                                           const std::locale*                  locale /* = nullptr */)
{
    std::wifstream*  sh;
    try {
        sh = new std::wifstream;
    }
    catch (...) { /* '...' because the provided stream may be a wild one.     */
        return false;
    }
    try {
        if( locale ) {
            sh->imbue(*locale);
        }
        sh->open(FileName, std::ios_base::binary | std::ios::in);
    }
    catch (...) { /* '...' because the provided stream may be a wild one.     */
        delete sh;
        return false;
    }

    bool verdict = QUEX_GNAME_LIB(ByteLoader_wstream_construct)(me, sh);
    me->binary_mode_f = true;
    return verdict;
}

bool
QUEX_NAME_LIB(ByteLoader_wstream_construct)(QUEX_GNAME_LIB(ByteLoader_wstream)* me, 
                                            std::wistream*                      sh, 
                                            bool                                BinaryModeF /* = false */)
{
    /* IMPORTANT: input_handle must be set BEFORE call to constructor!
     *            Constructor does call 'tell()'                             */
    me->input_handle = sh;

    if( ! sh ) {
        me->input_handle = nullptr;
        return false;
    }
    else if( ! *sh ) { 
        delete sh;
        me->input_handle = nullptr;
        return false;
    }
    
    /* Set at least the member functions.
     * => The object is functional to a minimum.                             */
    QUEX_GNAME_LIB(ByteLoader_construct)(me, BinaryModeF,
                         QUEX_GNAME_LIB(ByteLoader_wstream_tell),
                         QUEX_GNAME_LIB(ByteLoader_wstream_seek),
                         QUEX_GNAME_LIB(ByteLoader_wstream_load),
                         QUEX_GNAME_LIB(ByteLoader_wstream_destruct),
                         QUEX_GNAME_LIB(ByteLoader_wstream_print_this),
                         QUEX_GNAME_LIB(ByteLoader_wstream_compare_handle));
    me->element_size  = sizeof(wchar_t);

    return true;
}

void
QUEX_NAME_LIB(ByteLoader_wstream_destruct)(QUEX_GNAME_LIB(ByteLoader)* alter_ego)
{
    QUEX_GNAME_LIB(ByteLoader_wstream)* me = (QUEX_GNAME_LIB(ByteLoader_wstream)*)alter_ego;

    if( me->input_handle ) {
        delete me->input_handle;
        me->input_handle = nullptr;
    }
}

/* The 'char_type' of a stream determines the atomic size of elements which are
 * read from the stream. It is unrelated to QUEX_TYPE_LEXATOM which
 * determines the size of a buffer element.                                  */
QUEX_TYPE_STREAM_POSITION    
QUEX_NAME_LIB(ByteLoader_wstream_tell)(QUEX_GNAME_LIB(ByteLoader)* alter_ego)            
{ 
    QUEX_GNAME_LIB(ByteLoader_wstream)*    me       = (QUEX_GNAME_LIB(ByteLoader_wstream)*)alter_ego;
    const QUEX_TYPE_STREAM_POSITION   CharSize = sizeof(wchar_t);
    std::streampos                    Position = me->input_handle->tellg();

    return (QUEX_TYPE_STREAM_POSITION)(Position * CharSize); 
}

QUEX_TYPE_STREAM_POSITION
QUEX_NAME_LIB(ByteLoader_wstream_seek)(QUEX_GNAME_LIB(ByteLoader)*    alter_ego, 
                                       QUEX_TYPE_STREAM_POSITION Pos) 
{ 
    QUEX_GNAME_LIB(ByteLoader_wstream)* me       = (QUEX_GNAME_LIB(ByteLoader_wstream)*)alter_ego;
    const QUEX_TYPE_STREAM_POSITION     CharSize = sizeof(wchar_t);
    std::streampos                      Target   = (std::streampos)(Pos / CharSize);

    me->input_handle->clear();                    /* Clear any iostate flag. */
    return (QUEX_TYPE_STREAM_POSITION)me->input_handle->seekg(Target); 
}

size_t  
QUEX_NAME_LIB(ByteLoader_wstream_load)(QUEX_GNAME_LIB(ByteLoader)*  alter_ego, 
                                  void*        buffer, 
                                  const size_t ByteN, 
                                  bool*        end_of_stream_f) 
{ 
    QUEX_GNAME_LIB(ByteLoader_wstream)* me       = (QUEX_GNAME_LIB(ByteLoader_wstream)*)alter_ego;
    const QUEX_TYPE_STREAM_POSITION     CharSize = sizeof(wchar_t);
    if( ! ByteN ) return (size_t)0;

    me->input_handle->read((wchar_t*)buffer, (std::streamsize)(ByteN / CharSize)); 

    const size_t loaded_char_n = (size_t)(me->input_handle->gcount());

    *end_of_stream_f = me->input_handle->eof();

    return (size_t)(loaded_char_n * CharSize);
}

bool  
QUEX_NAME_LIB(ByteLoader_wstream_compare_handle)(const QUEX_GNAME_LIB(ByteLoader)* alter_ego_A, 
                                            const QUEX_GNAME_LIB(ByteLoader)* alter_ego_B) 
/* RETURNS: true  -- if A and B point to the same std::wistream object.
 *          false -- else.                                                   */
{ 
    const QUEX_GNAME_LIB(ByteLoader_wstream)* A = (QUEX_GNAME_LIB(ByteLoader_wstream)*)(alter_ego_A);
    const QUEX_GNAME_LIB(ByteLoader_wstream)* B = (QUEX_GNAME_LIB(ByteLoader_wstream)*)(alter_ego_B);

    return A->input_handle == B->input_handle;
}

void
QUEX_NAME_LIB(ByteLoader_wstream_print_this)(QUEX_GNAME_LIB(ByteLoader)* alter_ego)
{
    QUEX_GNAME_LIB(ByteLoader_wstream)*   me = (QUEX_GNAME_LIB(ByteLoader_wstream)*)alter_ego;

    QUEX_DEBUG_PRINT1("        stream:           ((%p));\n", (const void*)me->input_handle);
    QUEX_DEBUG_PRINT("        type:             wistream;\n");
    QUEX_DEBUG_PRINT1("        stream:           ((%p));\n", (const void*)me->input_handle);
    if( me->input_handle ) {
        QUEX_DEBUG_PRINT1("        end_of_stream:    %s;\n", E_Boolean_NAME(me->input_handle->eof()));
    }
}
QUEX_NAMESPACE_QUEX_CLOSE

#endif 
#endif /*  QUEX_INCLUDE_GUARD__QUEX__BYTE_LOADER__BYTE_LOADER_WSTREAM_I         */

