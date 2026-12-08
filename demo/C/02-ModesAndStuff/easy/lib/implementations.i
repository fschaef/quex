/* -*- C++ -*- vim:set syntax=cpp:
 * (C) 2005-2010 Frank-Rene Schaefer
 * ABSOLUTELY NO WARRANTY                      */
#ifndef QUEX_INCLUDE_GUARD_Easy__IMPLEMENTATIONS_I
#define QUEX_INCLUDE_GUARD_Easy__IMPLEMENTATIONS_I

#if ! defined(__cplusplus)

#include "easy/lib/analyzer/asserts.i"
#include "easy/lib/buffer/asserts.i"

#include "easy/Easy-token.c"
#include "easy/lib/token/TokenQueue.i"
#include "easy/lib/token/receiving.i"

#include "easy/lib/analyzer/member/mode-handling.i"
#include "easy/lib/analyzer/member/misc.i"
#include "easy/lib/analyzer/member/navigation.i"

#include "easy/lib/analyzer/struct/constructor.i"
#include "easy/lib/analyzer/struct/include-stack.i"
#include "easy/lib/analyzer/struct/reset.i"

#include "easy/lib/buffer/Buffer.i"
#include "easy/lib/buffer/lexatoms/LexatomLoader.i"

#include "easy/lib/analyzer/Mode.i"

#include "easy/lib/lexeme/basics.i"
#include "easy/lib/analyzer/Counter.i"


#endif

#include "easy/lib/quex/MemoryManager.i"
#include "easy/lib/quex/byte_loader/ByteLoader.i"
#include "easy/lib/quex/byte_loader/ByteLoader_FILE.i"

#include "easy/lib/quex/converter/Converter.i"
#include "easy/lib/lexeme/converter-from-lexeme.i"




Easy_lexatom_t   Easy_LexemeNull = (Easy_lexatom_t)0;




#endif /* QUEX_INCLUDE_GUARD_Easy__IMPLEMENTATIONS_I */
