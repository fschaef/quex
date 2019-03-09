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
extern void verify_basic_functionality(quex::ByteLoader* me);
extern void initial_position(quex::ByteLoader* me);
#else
extern void verify_basic_functionality(quex_ByteLoader* me);
extern void initial_position(quex_ByteLoader* me);
#endif

#endif  /* INCLUDE_GUARD_QUEX_BASIC_FUNCTIONALITY_H */

