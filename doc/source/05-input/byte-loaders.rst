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
a specific position, and *load()* which reads a chunk of data from an input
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
    ``ByteLoader_Probe``     Pass through and probe.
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
byte loader class/struct. All remaining arguments are listed together with
their type. The prefix ``LEXER_`` represents the name prefix of the analyzer
for which it is copied. Constructors end with ``construct`` and return
``void``. Allocators contain ``new`` in their name and return a pointer to the
allocated object, or ``NULL`` in case of failure.

.. describe:: File handles of type ``FILE`` from Standard C ``stdio.h``. 

.. function:: LEXER_ByteLoader_FILE_construct(me, FILE* fh)
.. function:: LEXER_ByteLoader_FILE_new_from_file_name(const char* FileName);
.. function:: LEXER_ByteLoader_FILE_new(FILE* fh, bool BinaryModeF);

   The file handle can be passed directly. For convenience, an allocator
   receives a file name which is then opened to generate a file handle. By
   default, all files are opened or assumed to be in *binary mode*.  If this is
   not the case the last allocator should be used where the ``BinaryMode`` can
   be specified explicitly.

.. describe:: POSIX file descriptors.

.. function:: LEXER_ByteLoader_POSIX_construct(me, int fd);
.. function:: LEXER_ByteLoader_POSIX_new(int fd);
.. function:: LEXER_ByteLoader_POSIX_new_from_file_name(const char*);

               
.. describe:: Plain memory (fast access for massive test runs). 

.. function:: LEXER_ByteLoader_Memory_construct(me, const uint8_t* BeginP, const uint8_t* EndP);
.. function:: LEXER_ByteLoader_Memory_new(const uint8_t*  BeginP, const uint8_t*  EndP);
.. function:: LEXER_ByteLoader_Memory_new_from_file_name(const char* FileName);

   ``BeginP`` points to the location of the first byte of memory. ``EndP``
   points to the first byte behind the last byte of the memory. Any loading
   of content will be satisfied from the given memory chunk. For convenience,
   there is an allocator, that reads content from a file, allocates memory
   for it and fills it the file's content.

``ByteLoader_Probe``
====================

The byte loading process can be probed by means of a ``ByteLoader_Probe``.  For
that, a byte loader ``ByteLoader_XYZ`` to be probed must be replaced by a
``ByteLoader_Probe`` object that comprises a ``ByteLoader_XYZ``. The probing
byte loader satisfies the calls to ``tell()``, ``seek()``, and ``load()`` by
calling the referred byte loader's API. However, a call to any of these
functions triggers the call to customizable callback functions. By means of
these callbacks the byte loading interactions can be monitored and possibly
distorted. These features make it is a useful tool for tracing and
testing of a low-level functionality that completely takes place behind 
the scenes.

.. function:: LEXER_ByteLoader_Probe_construct)(me, ByteLoader* source, void* reference_object);
.. function:: LEXER_ByteLoader_Probe_new)(ByteLoader* source, void* reference_object);

   Create a byte loader that mimics the byte loader ``source``. The ``source``
   byte loader is exclusively owned by the probing byte loader. Optionally,
   a pointer to a reference object may be passed, or ``NULL``. The member
   callback functions can access this object as ``me->reference_object``.

The configurable member function pointers are the following.

.. function:: STREAM_POSITION (*on_tell)(me, STREAM_POSITION Position);

   If set, this function is called upon a call to ``tell()``. 
   ``Position`` carries the value source's ``tell()`` function returned.
   The value returned by this function is the position that is finally
   returned. This might be different from ``Position`` if one desires to
   simulate deviating behavior.

.. function:: STREAM_POSITION (*on_seek)(me, STREAM_POSITION Position);

   This function is called upon a call to ``seek()``. ``Position`` is 
   the position that was requested from the caller of ``seek()``. The
   return value of this function tells what actual position is to be
   seeked in the input stream.
   
.. function:: size_t   (*on_before_load)(me, const size_t ByteN);
   
   When ``load()`` function is called, before the actual load happens. ``ByteN``
   the requested number of bytes. The return value determines the number of
   bytes that will be actually requested.
   
.. function:: size_t  (*on_after_load)(me, void* buffer, const size_t LoadedN, bool* end_of_stream_f);

   When ``load()`` finished, this function is called. ``buffer`` is a pointer
   to the memory region to fill. ``LoadedN`` is the number of bytes which the
   ``load()`` loaded. ``end_of_stream_f`` is ``true`` if an end of stream has
   been detected. This can be modified, if deviation behavior is intended.  The
   return value of this callback is the number that will be reported to have
   been loaded.

The following example traces the byte loading process into a file. First, the
tracing callbacks need to be defined.

.. code-block::cpp

        STREAM_POSITION MyTracer_on_tell(me, STREAM_POSITION Position);
        { 
          FIILE fh = (FILE*)me->reference_object;
          fprintf(fh, "%s: tell() -> %li\n", asciitime(), Position);
          return Position;
        }
        STREAM_POSITION MyTracer_on_seek(me, STREAM_POSITION Position);
        { 
          FIILE fh = (FILE*)me->reference_object;
          fprintf(fh, "%s: seek() %li\n", asciitime(), Position);
          return Position;
        }
        size_t   MyTracer_on_before_load(me, const size_t ByteN);
        { 
          FIILE fh = (FILE*)me->reference_object;
          fprintf(fh, "%s: load() request %li [bytes]\n", asciitime(), ByteN);
          return ByteN;
        }
        size_t  MyTracer_on_after_load(me, void* buffer, const size_t LoadedN, 
                                       bool* end_of_stream_f);
        { 
          FIILE fh = (FILE*)me->reference_object;
          fprintf(fh, "%s: load() loaded %li [bytes]%s\n", asciitime(), LoadedN, 
                  *end_of_stream_f ? " (eof)" : "");
          return ByteN;
        }


.. rubric:: Footnotes

   [#f1] Section :ref:`sec_manual_buffer_filling` explains manual buffer
         filling, i.e. where user interaction is required.
