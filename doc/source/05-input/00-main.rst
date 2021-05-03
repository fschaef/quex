..
  Documentation for Quex; http://quex.sourceforge.net
  Documentation License: Creative Commons BY-NC-ND
  (C) 2005-2020 Frank-Rene Schaefer; 
..

.. _sec:input

Input
=====

The lexical analysis process runs on lexatoms, which are represented as
integers, Practically, for the sake of efficiency, they are stored in 
adjacent equal-sized memory cells close to the CPU, called *the buffer* [#f1]_.
This section elaborates on the process of filling the buffer with 
lexatoms.

If the input source is a file, it can be can be specified by its name being
passed to a lexer's constructor.  For this to work, the file must be accessible
via the standard library's file input output API. This does not work for cases,
where input is received over sockets, via an interactive command line, or
directly from memory. In order to access raw input data via an  arbitrary
low level API Quex provides an abstraction layer: the  *byte loaders*.
That is, an instance of the struct (C) or class (C++) ``ByteLoader`` must
provide a set of pointers to functions that implement an expected behavior.

If the integers of incoming bytes do not need further interpretation, such as
when they are encoded in ASCII, they may be filled directly into the buffer.
However, when some type of encoding or encryption is applied, the raw bytes
need to be prepared. To handle such situations, the raw bytes are passed
through customizable converters, managed by *lexatom loaders*.  Lexatom loaders
fill the buffer of a lexer [#f3]_. The chain of loading raw data through a byte
loader, converting it via a lexatom loader, filling the buffer, and the running
lexical analysis on buffer data is depicted in
:numref:`fig:basic-concepts-the-process-input`. Nicely, by default the complete
lexatom loading management happens automatically in the background.

.. _fig:basic-concepts-the-process-input:

.. figure:: ../figures/input-stream-chain.svg
   :align: center

   Input provision from API abstraction to lexatoms.

The lexer, the buffer, the lexatom loader, and the byte loader interact
closely. This makes it possible to navigate on lexatom level in the input
stream. The lexer interacts with the buffer via commands the set the
lexatom-based position for input. The buffer interacts with the lexatom loader
via a traditional API similar to 'tell(), seek(), and read()'. Internally, it
manages translation buffers so that it can fulfill the positioning request of
the lexer. The byte loader also provides an API similar to 'tell(), seek(), and
read()' on byte level. How the particular byte loader interacts with the low-level
which it abstracts is, of course, API specific.

The description of a minimalist application of byte loaders and lexatom laoders
opens the discourse of this chapter.  Then, after explaining the concept of a
lexer's buffer, byte loaders and lexatom loaders are discussed in detail.  It
is then shown how manual buffer loading is implemented as an alternative to
automatic loading.  The input stream of a lexer is only specified at four
occasions, namely *construction*, *reset*, *inclusion*, and *return from
inclusion*.  A dedicated section explains these procedures.  The final subject
is *stream navigation*.  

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
