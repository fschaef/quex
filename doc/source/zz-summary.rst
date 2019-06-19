

Byte loaders, lexatom loaders and adaptors may be configured in an arbitrary
manner so that one and the same generated lexer can be fed in a large variety
of input environments. The input infrastructure is, actually, the *only
dependency* of a generated lexer [#f2]_. Any library required, even standard
libraries, solely become necessary for composition of the input process.

[#f2] The only other potential dependency comes through a customized token 
     class definition. The default token class, though, solely depends on 
     the target programming language's features. Excempted from this statement
     are header files that define standard type names for integers (``int16_t``, 
     etc.) and bool values (``true``, ``false``) in C.

