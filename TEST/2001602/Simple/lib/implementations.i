/* -*- C++ -*- vim:set syntax=cpp:
 * (C) 2005-2010 Frank-Rene Schaefer
 * ABSOLUTELY NO WARRANTY                      */
#ifndef QUEX_INCLUDE_GUARD_Simple__IMPLEMENTATIONS_I
#define QUEX_INCLUDE_GUARD_Simple__IMPLEMENTATIONS_I

#if ! defined(__cplusplus)

#include "Simple/lib/analyzer/asserts.i"
#include "Simple/lib/buffer/asserts.i"

#include "Simple/Simple-token.i"
#include "Simple/lib/token/TokenQueue.i"
#include "Simple/lib/token/receiving.i"

#include "Simple/lib/analyzer/member/mode-handling.i"
#include "Simple/lib/analyzer/member/misc.i"
#include "Simple/lib/analyzer/member/navigation.i"

#include "Simple/lib/analyzer/struct/constructor.i"
#include "Simple/lib/analyzer/struct/include-stack.i"
#include "Simple/lib/analyzer/struct/reset.i"

#include "Simple/lib/buffer/Buffer.i"
#include "Simple/lib/buffer/lexatoms/LexatomLoader.i"

#include "Simple/lib/analyzer/Mode.i"

#include "Simple/lib/lexeme/basics.i"
#include "Simple/lib/analyzer/Counter.i"


#endif

#include "Simple/lib/quex/MemoryManager.i"
#include "Simple/lib/quex/byte_loader/ByteLoader.i"
#include "Simple/lib/quex/byte_loader/ByteLoader_FILE.i"
#include "Simple/lib/quex/byte_loader/ByteLoader_stream.i"
#include "Simple/lib/quex/converter/Converter.i"
#include "Simple/lib/lexeme/converter-from-lexeme.i"




Simple_lexatom_t   Simple_LexemeNull = (Simple_lexatom_t)0;




#endif /* QUEX_INCLUDE_GUARD_Simple__IMPLEMENTATIONS_I */
