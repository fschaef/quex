..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2019 Frank-Rene Schaefer; 
..

Input
=====

A lexer evaluates a sequence of lexatoms which trigger state transitions in its
DFA in the exact order that they appear.  For efficiency, lexatoms are
represented as integers and stored in a sequence of cells of equal-size in a
piece of memory close to the CPU, namely *the buffer* [#f1]_.  The original
source of input may be manifold. For example, input may come from a file, some
socket connection, or a communication interface. To acquire raw data in
normalized format through a variety of APIs, Quex sets up the concept of a *byte
loader*.  The raw-data is then prepared and stored in the buffer by means of
the *lexatom loader*.  A practical application of a lexatom loader is the
conversion of encoded input into a Unicode data stream. It is through the
design of *byte loaders* and *lexatom loaders* that Quex generated code can be
used on any operating system, any system library, while input can still be
profoundly be prepared before analysis [#f3]_.

After explaining the concept of a lexer's buffer, some first sections deal with
byte loader and lexatom loaders. In particular, the next section explains how
to get 'usual' things done quickly. Manual buffer loading, as an alternative
method is explained in a separate section. The input stream of a lexer is only
provided at four occasions, namely *construction*, *reset*, *inclusion*, and
*return from inclusion*.  A dedicated section explains these procedures.  The
final subject is *stream navigation*. Before all, a small sections explains
how to get things properly running without much background information.

.. toctree::

   01-make-it.rst
   02-buffer.rst
   03-byte-loaders.rst
   04-lexatom-loaders.rst
   05-manual-buffer-filling.rst
   06-purpose-and-repurpose.rst
   07-stream-navigation.rst
   99-summary.rst

..
    the buffer:
    -- buffer structure
    -- buffer reload procedure
    -- buffer handling (on_buffer_before_change, etc.)

..

.. rubric:: Footnotes

.. [#f1] For example, ASCII characters are stored in single bytes. UTF16 
         code units are stored in two-byte wide chunks, and UTF32 in chunks of 
         four bytes.  The homogenous size of input chunks is essential for 
         performance.  In this configuration, a lexatom to trigger a state 
         transition is provided by incrementing a pointer to the next address 
         in memory and dereferencing it. 

.. [#f3] The roles of *byte loaders* and *lexatom loaders* are similar to the roles
         of ``std::basic_streambuf`` (which reads bytes) and ``std::basic_istream`` 
         (which evaluates format) in the Standard C++ library :cite:`Josuttis2012`.  
         The Standard C++ I/O library, though, exposes dozens of low-level, almost 
         assembler-level, functions which require in-depth knowledge of the 
         communication between devices and buffers.  This complexity can be avoided 
         by using Quex's byte loaders and lexatom loaders which rely on minimalist 
         APIs with a handful of trivial functions. 
