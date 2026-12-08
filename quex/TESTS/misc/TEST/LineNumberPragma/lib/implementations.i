/* -*- C++ -*- vim:set syntax=cpp:
 * (C) 2005-2010 Frank-Rene Schaefer
 * ABSOLUTELY NO WARRANTY                      */
#ifndef QUEX_INCLUDE_GUARD_LineNumberPragma__IMPLEMENTATIONS_I
#define QUEX_INCLUDE_GUARD_LineNumberPragma__IMPLEMENTATIONS_I

#if ! defined(__cplusplus)

#include "LineNumberPragma/lib/analyzer/asserts.i"
#include "LineNumberPragma/lib/buffer/asserts.i"

#include "LineNumberPragma/LineNumberPragma-token.i"
#include "LineNumberPragma/lib/token/TokenQueue.i"
#include "LineNumberPragma/lib/token/receiving.i"

#include "LineNumberPragma/lib/analyzer/member/mode-handling.i"
#include "LineNumberPragma/lib/analyzer/member/misc.i"
#include "LineNumberPragma/lib/analyzer/member/navigation.i"

#include "LineNumberPragma/lib/analyzer/struct/constructor.i"
#include "LineNumberPragma/lib/analyzer/struct/include-stack.i"
#include "LineNumberPragma/lib/analyzer/struct/reset.i"

#include "LineNumberPragma/lib/buffer/Buffer.i"
#include "LineNumberPragma/lib/buffer/lexatoms/LexatomLoader.i"

#include "LineNumberPragma/lib/analyzer/Mode.i"

#include "LineNumberPragma/lib/lexeme/basics.i"
#include "LineNumberPragma/lib/analyzer/Counter.i"


#endif

#include "LineNumberPragma/lib/quex/MemoryManager.i"
#include "LineNumberPragma/lib/quex/byte_loader/ByteLoader.i"
#include "LineNumberPragma/lib/quex/byte_loader/ByteLoader_FILE.i"
#include "LineNumberPragma/lib/quex/byte_loader/ByteLoader_stream.i"
#include "LineNumberPragma/lib/quex/converter/Converter.i"
#include "LineNumberPragma/lib/lexeme/converter-from-lexeme.i"




LineNumberPragma_lexatom_t   LineNumberPragma_LexemeNull = (LineNumberPragma_lexatom_t)0;




#endif /* QUEX_INCLUDE_GUARD_LineNumberPragma__IMPLEMENTATIONS_I */
