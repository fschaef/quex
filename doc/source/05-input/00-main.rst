..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

Input
=====

Lexical analysis requires an input stream provided as a sequence of unsigned integer
values, *lexatoms*, that trigger a DFA along its graph. For efficiency,
lexatoms are stored in a piece of memory close to the CPU. These integer
triggers are lined up in sequential memory chunks of equal size [#f1]_.
The container of these chunks, the so called *buffer*, is the object on
which a lexer operates.  The original source of input may be manigfold,
such as a file, some socket connection, or a messaging interface. To handle
different raw-data APIs there is the concept of a *byte loader*. The
raw-data itself might not be suited for direct interpretation. The
preparation of raw-data into lexatoms is accomplished by the *lexatom
loader*. A practical application of a lexatom loader 
converting encoded input into a Unicode data stream. 
Additionally, the buffer can be filled manually, either by pointing to a 
piece of memory, or by adaptors that use the loader infrastructure. 

Byte loaders, lexatom loaders and adaptors may be configured in an arbitrary
manner so that one and the same generated lexer can be fed in a large variety
of input environments. The input infrastructure is, actually, the *only
dependency* of a generated lexer [#f2]_. Any library required, even standard
libraries, solely become necessary for composition of the input process.

The initialization of a lexical analyzer, i.e. the preparation for running an
analysis consists of two operations: input configuration and assignment of the
starting mode of analysis. This process takes place at four occasions, namely:
*construction*, *reset*, *inclusion*, and *return from inclusion*.  The final
subject to be explored in this chapter is *stream navigation*. It is shown how
to easily maneuver the lexer's input position in the context of arbitrary
configurations of byte loaders and lexatom loaders [#f3]_. 

While this chapter explores the opportunities of the flexible input process
design, the default application relying the the standard library remains
trivial. In C, the initialization of the lexer follows the scheme below.

.. code-block:: cpp

     Lexer_from_file_name(&tlex, "example.txt", /* Converter */NULL);

and in C++ by means of the constructor.

.. code-block:: cpp

     Lexer tlex("example.txt", /* Converter */NULL);

.. toctree::

   byte-loaders.rst
   lexatom-loaders.rst
   manual-buffer-filling.rst
   initialization.rst
   stream-navigation.rst
   include-stacks.rst
   raw-memory.rst

..
    intro:
    -- flexibility of input provision
    -- two steps: byte loader, lexatom loader, also direct memory access

    loading process:
    -- base class ByteLoader:
       -- Different access interfaces / OS
    -- base class LexatomLoader:
       -- encodings: engine encoding and conversion
       -- ICU Converter and IConv Converter

    the buffer:
    -- buffer structure
    -- buffer reload procedure
    -- buffer handling (on_buffer_before_change, etc.)

    direct buffer filling:
    -- adaptors: pointing, Feeder and Gavager
    -- applications: messaging interface

    input initialization:
    -- construct, reset, include
    -- include stack

    -- stream navigation

..

.. rubrik:: Footnotes

   [#f1] For example, ASCII characters are usually stored in single bytes. UTF16 
         code units are stored in two-byte wide chunks, and UTF32 in chunks of 
         four bytes.  The homogenous size of input chunks is essential for 
         performance.  With this setup, an input trigger can be provided by 
         dereferencing a pointer. Incrementing the pointer by the value of 
         the chunk size, which is a constant, lets it point to the position of 
         the subsequent trigger.  The addition of a constant is accomplished very 
         efficiently by modern CPUs. 

   [#f2] The only other potential dependency comes through a customized token 
         class definition. The default token class, though, solely depends on 
         the target programming language's features. Excempted from this statement
         are header files that define standard type names for integers (``int16_t``, 
         etc.) and bool values (``true``, ``false``) in C.

   [#f3] The roles of *byte loaders* and *lexatom loaders* are similar to the roles
         of a ``std::basic_streambuf`` (reading bytes) and ``std::basic_istream`` 
         (evaluating format) in the Standard C++ library :cite:`Josuttis2012`.  
         The latter exposes dozens of low-level, almost assembler-level, functions 
         which require in-depth knowledge of the communication between devices and buffers.
         This complexity can be avoided by using Quex's byte loaders and lexatom loaders
         which rely on minimalist APIs with a handful of trivial functions. 
