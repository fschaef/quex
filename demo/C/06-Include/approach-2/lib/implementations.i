/* -*- C++ -*- vim:set syntax=cpp:
 * (C) 2005-2010 Frank-Rene Schaefer
 * ABSOLUTELY NO WARRANTY                      */
#ifndef QUEX_INCLUDE_GUARD_Easy__IMPLEMENTATIONS_I
#define QUEX_INCLUDE_GUARD_Easy__IMPLEMENTATIONS_I

#if ! defined(__cplusplus)

#include "approach-2/lib/analyzer/asserts.i"
#include "approach-2/lib/buffer/asserts.i"

#include "approach-2/Easy-token.c"
#include "approach-2/lib/token/TokenQueue.i"
#include "approach-2/lib/token/receiving.i"

#include "approach-2/lib/analyzer/member/mode-handling.i"
#include "approach-2/lib/analyzer/member/misc.i"
#include "approach-2/lib/analyzer/member/navigation.i"

#include "approach-2/lib/analyzer/struct/constructor.i"
#include "approach-2/lib/analyzer/struct/include-stack.i"
#include "approach-2/lib/analyzer/struct/reset.i"

#include "approach-2/lib/buffer/Buffer.i"
#include "approach-2/lib/buffer/lexatoms/LexatomLoader.i"

#include "approach-2/lib/analyzer/Mode.i"

#include "approach-2/lib/lexeme/basics.i"
#include "approach-2/lib/analyzer/Counter.i"


#endif

#include "approach-2/lib/quex/MemoryManager.i"
#include "approach-2/lib/quex/byte_loader/ByteLoader.i"
#include "approach-2/lib/quex/byte_loader/ByteLoader_FILE.i"

#include "approach-2/lib/quex/converter/Converter.i"
#include "approach-2/lib/lexeme/converter-from-lexeme.i"




Easy_lexatom_t   Easy_LexemeNull = (Easy_lexatom_t)0;




#endif /* QUEX_INCLUDE_GUARD_Easy__IMPLEMENTATIONS_I */
