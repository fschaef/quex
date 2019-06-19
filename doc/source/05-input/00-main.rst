..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

Input
=====

A lexer evaluates a sequence of lexatoms which trigger state transitions in its
DFA in the exact order that they appear.  For efficiency, lexatoms
are represented as integers and stored in a sequence of cells of equal-size in
a piece of memory close to the CPU, namely *the buffer* [#f1]_.  The original source
of input may be manigfold. It may be, for example, a file, some socket
connection, or a communication interface. To aquire raw data in normalized format
through a variety of APIs, there is the concept of a *byte loader*.  The
raw-data is then prepared and stored in the buffer by means of the *lexatom
loader*.  A practical application of a lexatom loader is the conversion of
encoded input into a Unicode data stream. It is through the design of *byte
loaders* and *lexatom loaders* that Quex generated code can be used on any
operating system, any system library, while input can still be profoundly 
be prepared before analysis [#f3]_.

The first sections deal with byte loader and lexatom loaders. In particular,
the next section explains how to get 'usual' things done quickly. Manual
buffer loading, as an alternative method is explained in a separate
section. The input stream of a lexer is only provided at four occassions,
namely *construction*, *reset*, *inclusion*, and *return from inclusion*.
A dedicated section explains these procedures.
The final subject to be explored in this chapter is *stream navigation*. It is
shown how to ``tell()`` and ``seek()`` the lexer's input position on a lexatom
level in arbitrary configurations of byte loaders and lexatom loader. 

Figure :ref:`fig_loading_process` shows the process of buffer loading.  When
the lexer runs out of data, it requests more from the lexatom loader. The
lexatom loader, then requests more input from the byte loader. The byte loader
interacts with the input source to get new data. The raw data is, finally,
passed to the lexatom loader who prepares it for the lexer and stores
it in the buffer. 

.. _fig_loading_process:


.. toctree::

   00-make-it.rst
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

   [#f3] The roles of *byte loaders* and *lexatom loaders* are similar to the roles
         of ``std::basic_streambuf`` (which reads bytes) and ``std::basic_istream`` 
         (which evaluates format) in the Standard C++ library :cite:`Josuttis2012`.  
         The Standard C++ I/O library, though, exposes dozens of low-level, almost 
         assembler-level, functions which require in-depth knowledge of the 
         communication between devices and buffers.  This complexity can be avoided 
         by using Quex's byte loaders and lexatom loaders which rely on minimalist 
         APIs with a handful of trivial functions. 
