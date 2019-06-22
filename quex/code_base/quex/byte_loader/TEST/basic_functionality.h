#ifndef INCLUDE_GUARD_QUEX_BASIC_FUNCTIONALITY_H
#define INCLUDE_GUARD_QUEX_BASIC_FUNCTIONALITY_H

typedef long TestAnalyzer_stream_position_t;
#define  QUEX_NAME(X) TestAnalyzer_ ## X
#ifdef   __cplusplus
#include "test_cpp/lib/quex/byte_loader/ByteLoader"
#include "test_cpp/lib/quex/operations"
#else
#include "test_c/lib/quex/byte_loader/ByteLoader"
#include "test_c/lib/quex/operations"
#endif

#ifdef __cplusplus
#define quex_ByteLoader        quex::ByteLoader
#define quex_ByteLoader_delete quex::ByteLoader_delete
#endif

typedef enum {
    E_TestFileID_test_txt,
    E_TestFileID_test_99_txt,
    E_TestFileID_test_utf8_txt_with_wchar_t,
} E_TestFileID;

extern void verify_basic_functionality(quex_ByteLoader* me, E_TestFileID);
extern void initial_position(quex_ByteLoader* me, QUEX_TYPE_STREAM_POSITION test_file_size);
extern void check_memory_ownership(const char*      Name, 
                                   quex_ByteLoader* byLexer, 
                                   quex_ByteLoader* byExt1,
                                   quex_ByteLoader* byExt2,
                                   quex_ByteLoader* byExt3,
                                   quex_ByteLoader* byExt4);

extern int  check_memory_count_n;

#endif  /* INCLUDE_GUARD_QUEX_BASIC_FUNCTIONALITY_H */

