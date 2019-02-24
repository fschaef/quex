Byte Loaders
============

Loading of new data happens, by default [#f1]_, without user interaction.  When the
lexer runs out of data, it requests more from the lexatom loader. The lexatom
loader, then requests more input from the byte loader. The byte loader
interacts with the input source to get new data. This is shown in figure
:ref:`fig_loading_process`. The raw data is passed to the lexatom loader who
prepares it for the lexer and stores it in the buffer. 

.. _fig_loading_process:


The task of the byte loader is to connect to the low-level interface which
provides data. The required API is specified as a base class/struct
``ByteLoader``. In C, inhertance is implemented by means of a member ``base``
at the beginning of a struct. Since a pointer to an object always points to the
first member, a pointer to a derived struct points to ``base``.  This way,
polymorphism is possible, since a pointer to derived struct may act as a
pointer to a base struct.

The byte loader interface, mainly, implements the functions *tell()* the
delivers current position in the stream to be read, *seek()* that navigates to
a specific position, and *read()* which reads a chunk of data from an input
source. This API is either identical or close to any library interface for data
input/output. An adaption to a customized API is therefore, most likely,
trivial. The set of prepared byte loaders is shown in table
:ref:`tab_byte_loaders`.

.. _tab_byte_loaders:

.. table:: Implementations of prepared ``ByteLoader``s.

   ======================== ============================================
    Struct/Class             Interface
   ======================== ============================================
    ``ByteLoader_FILE``      C Standard I/O.
    ``ByteLoader_POSIX``     POSIX file I/O.
    ``ByteLoader_stream``    C++ Standard I/O for type ``char``.
    ``ByteLoader_wstream``   C++ Standard I/O for type ``wchar_t``.
    ``ByteLoader_Memory``    Fast loading from plain memory.
    ``ByteLoader_Probe``     API for Unit Tests, probes interaction
   ======================== ============================================

The particularities of a byte loader are configured via the constructor.
Naturally, the constructors for each class vary. Some provide 'named
constructors' that mentioned the basis from which the byte loader is built.
Named constructors contain the ``from_`` prefix plus some string that tells
what the argument list describes. A constructor solely initializes a
chunk of memory which has been reserved for a byte loader. A correspondent
allocator (``new`` in C++) additionally allocates memory, before it calls
the constructor. 

Below is a list of constructors and allocators for the byte loaders from table
:ref:`tab_byte_loaders`. The argument ``me`` is a pointer to the particular
byte loader class/struct. All remaining arguments are listed together with their
type. The prefix ``LEXER_`` represents the name prefix of the analyzer

.. function:: LEXER_ByteLoader_FILE_construct(me, FILE* fh)

.. rubric:: Footnotes

   [#f1] Section :ref:`sec_manual_buffer_filling` explains manual buffer
         filling, i.e. where user interaction is required.
