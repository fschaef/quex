Byte Loaders
============

Loading of new data happens, by default [#f1]_, without user interaction.  When
the lexer runs out of data, it requests more from the lexatom loader. The
lexatom loader, then requests more input from the byte loader. The byte loader
interacts with the input source to get new data. This is shown in figure
:ref:`fig_loading_process`. The raw data is, finally, passed to the lexatom
loader who prepares it for the lexer and stores it in the buffer. 

.. _fig_loading_process:


The task of the byte loader is to connect to the low-level interface which
provides data. The required API is specified as a base class/struct
``ByteLoader``. 

.. note:: Inheritance in C

    In C, inhertance is implemented by means of a member ``base`` at the
    beginning of a struct. Since a pointer to an object always points to the
    first member, a pointer to a derived struct points to ``base``.  This way,
    polymorphism is possible, since a pointer to derived struct may act as a
    pointer to a base struct.

    TODO: Figure

A byte loader provides data in the form of a byte stream. The position of a
byte in the stream is denoted as an integer, where zero indicates the first
position. If a byte at position *i* is followed by another byte, then the
latter is associated with position *i+1*. This very essential feature seems
trivial. However, in the context of general I/O libraries its implementation
required extra effort [#f0]_. In analogy to C-arrays, a byte's *position* may also be
called a byte's *index*.

The byte loader interface, mainly, implements the functions *tell()* 
which delivers the intex of the next byte to be loaded from the stream.
*seek()* sets a specific load position. *load()* loads a consecutive 
sequence of bytes from the stream starting at the byte with the current byte index. 
The set of byte loaders delivered along with Quex, is shown in table
:ref:`tab_byte_loaders`. Their according APIs are either identical or close to
the 'tell-seek-load' scheme. Implementations of a ``ByteLoader`` derivate
are, therefore, trivial and creating a new customized derivate is likely to be
straightforward.

.. _tab_byte_loaders:

.. table:: Implementations of prepared ``ByteLoader``s.

   ======================== ============================================
    Struct/Class             Interface
   ======================== ============================================
    ``ByteLoader_FILE``      C Standard I/O.
    ``ByteLoader_POSIX``     POSIX file I/O.
    ``ByteLoader_OSAL``      OSAL file I/O.
    ``ByteLoader_LinuxVFS``  Linux Kernel Modulel file I/O.
    ``ByteLoader_stream``    C++ Standard I/O for type ``char``.
    ``ByteLoader_wstream``   C++ Standard I/O for type ``wchar_t``.
    ``ByteLoader_Memory``    Fast loading from plain memory.
    ``ByteLoader_Probe``     Pass through and probe.
   ======================== ============================================

Byte loaders may be allocated and constructed in different ways. Each byte
loader provides a couple of functions with a ``_new`` keyword in their name.
These functions *allocate memory and initialize* objects which are supposed to
be *owned* by the lexical analyzer. In particular in environments where the
lexer runs on nested included files, it is the lexer who can make the best
decision about the time when the object is to be released. Any other
method of allocation or initialization leaves the ownership with the user.

When memory is allready provided, constructors may be used. In C++, byte
loaders may have a set of constructors with varrying argument lists.  Named
constructor functions, to be used mainly in C, contain the ``_construct``
keyword in their name.  A constructor *solely initializes* a chunk of memory
which has been previously allocated. 

Byte loaders can also be created via the C++ ``new`` operator, or as
local variables with the class's constructors, or by placement new, or a
call to a ``ByteLoader``'s ``*_construct`` function. However, in that case,
the ownership over the byte loader's ownership is not with the lexer. The
user needs to take care of it.

.. warning::

   Whenever an input handle of some kind is provided, the byte loader takes
   ownership over it.  It is the byte loader that decides when to close the
   file and when to delete the handle. Consequently, it is not possible to pass
   a pointer to a local variable, such as a ``std::ifstream`` in C++, to a byte
   loader constructor. It would be destructed and deallocated twice: once when
   the lexer destroys the object and second when the variable runs out of
   scope.

   The ``ByteLoader_Probe`` takes another byte loader to be monitored. This
   monitored byte loader is considered a 'handle' and destroyed along with 
   a destructor call. 
   
   The ``ByteLoader_Memory`` behaves differently! It does not dare to
   deallocate the memory which has been pointed to from extern. The memory 
   remains in the user's ownership.

.. note::

   A byte loader created with the ``_new`` functions should normally be passed
   to a lexer which would decide about its deletion. When a byte loader is not
   passed to a lexer and, therefore, needs to be delete manually the following
   function may be applied in C++:

   .. code-block::cpp
      quex::ByteLoader_delete(ByteLoader** me);

    Respectively in C:

   .. code-block::cpp
      quex_ByteLoader_delete(ByteLoader** me);

   The function sets the pointer to zero, as soon as the byte loader is deleted.
   If the byte loader pointer is already zero, nothing happens. A typical case
   is the stepwise construction of components of a lexer. When a failure prevents
   the construction of a lexer, but the byte loader has already been created,
   the deletion must be accomplished outside the lexer.

Below is a list of constructors and allocators for the byte loaders from table
:ref:`tab_byte_loaders`. The argument ``me`` is a pointer to the particular
byte loader class/struct. All remaining arguments are listed together with
their type. The prefix ``LEXER_`` represents the name prefix of the analyzer
for which it is copied. Constructors end with ``construct`` and return
``void``. Allocators contain ``new`` in their name and return a pointer to the
allocated object, or ``NULL`` in case of failure.

.. describe:: File handles of type ``FILE`` from Standard C ``stdio.h``. 

.. function:: quex_ByteLoader_FILE_construct(me, FILE* fh)
.. function:: quex_ByteLoader_FILE_construct_from_file_name(me, FILE* fh)
.. function:: quex_ByteLoader_FILE_new(FILE* fh, bool BinaryModeF);
.. function:: quex_ByteLoader_FILE_new_from_file_name(const char* FileName);

   The file handle can be passed directly. For convenience, an allocator
   receives a file name which is then opened to generate a file handle. By
   default, all files are opened or assumed to be in *binary mode*.  If this is
   not the case the last allocator should be used where the ``BinaryMode`` can
   be specified explicitly.

.. describe:: POSIX file descriptors.

.. function:: quex_ByteLoader_POSIX_construct(me, int fd);
.. function:: quex_ByteLoader_POSIX_new(int fd);
.. function:: quex_ByteLoader_POSIX_new_from_file_name(const char*);

    Low-level interaction for the POSIX Portable Operating System Interface
    :cite:`ISO1993posix`.  This interface can be used on a large variety of
    operating systems. Fully compliant operating systems are AIX, HP-UX, IRIX,
    EulerOS, MacOS (since 10.5 Leopard), Solaris, Tru64, UnixWare, QNX
    Neutrino, Inspur K-UX, and INTEGRITY. Mostly compliant are Android, BeOS
    and Haiku, Contiki, Darwin, FreeBSD, illumos, Linux, LynxOS, MINIX, MPE/iX,
    NetBSD, Nucleus RTOS, NuttX, OpenBSD, OpenSolaris, PikeOS RTOS, Redox,
    RTEMS, SkyOS, Syllable, VSTa, VMware ESXi, VxWorks, and Xenix.

    For operating system such as Windows, DOS, and others there are
    adaptation layers available which mimic the POSIX APIs.

.. describe:: OSAL file access layer.

.. function:: LEXER_ByteLoader_OSAL_construct(me, OS_HandleFile fd);
.. function:: LEXER_ByteLoader_OSAL_new(OS_HandleFile fd);
.. function:: LEXER_ByteLoader_OSAL_new_from_file_name(const char*);

   The OS Abstraction Layer (OSAL) is a minimalist library for embedded systems, 
   developed originally by NASA :cite:``. The goal is to provide a set of function
   wrappers that support the development of OS and platform independent software
   components. Adaptations for many operating system exist from OpenSource as
   well as commerical sources.

.. describe:: Linux VFS virtual file system.

.. function:: LEXER_ByteLoader_LinuxVFS_construct(me, OS_HandleFile fd);
.. function:: LEXER_ByteLoader_LinuxVFS_new(OS_HandleFile fd);
.. function:: LEXER_ByteLoader_LinuxVFS_new_from_file_name(const char*);

   When programming Linux kernel modules many standard elements of C are
   unavailable. To access files from a kernel module, the
   ``ByteLoader_LinuxVFS`` directly accesses the virtual file system interface.

.. describe:: C++ ``std::stream`` API.

.. function:: LEXER_ByteLoader_stream_construct(me, std::istream* sh);
.. function:: LEXER_ByteLoader_stream_new(std::istream* sh);
.. function:: LEXER_ByteLoader_stream_new_from_file_name(const char* FileName);

   Adaptations for the standard C++ API of ``char`` streams.

.. describe:: C++ ``std::wstream`` API.

.. function:: LEXER_ByteLoader_wstream_construct(me, std::wistream* sh);
.. function:: LEXER_ByteLoader_wstream_new(std::wistream* sh);
.. function:: LEXER_ByteLoader_wstream_new_from_file_name(const char* FileName);

   Adaptations for the standard C++ API of ``wchar_t`` streams. 

.. describe:: Plain memory (fast access for massive test runs). 

.. function:: LEXER_ByteLoader_Memory_construct(me, const uint8_t* BeginP, const uint8_t* EndP);
.. function:: LEXER_ByteLoader_Memory_new(const uint8_t*  BeginP, const uint8_t*  EndP);
.. function:: LEXER_ByteLoader_Memory_new_from_file_name(const char* FileName);

   ``BeginP`` points to the location of the first byte of memory. ``EndP``
   points to the first byte behind the last byte of the memory. Any loading
   of content will be satisfied from the given memory chunk. For convenience,
   there is an allocator, that reads content from a file, allocates memory
   for it and fills it the file's content.

The presented byte loaders provide an interface to connect a lexer with
an operating system's ecosystem. In an environment where none of the listed
byte loaders is applicable, one needs to implement a customized one. Given that
the existing implementations are delivered in a few dozen code lines, this task
is likely to be trivial.

One byte loader has not been mentioned, yet: the ``ByteLoader_Probe``.  It does
not really abstract an API. It rather monitors the byte loading process, as
shown in the next section.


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

.. function:: STREAM_POSITION on_tell(me, STREAM_POSITION Position);

   If set, this function is called upon a call to ``tell()``. 
   ``Position`` carries the value source's ``tell()`` function returned.
   The value returned by this function is the position that is finally
   returned. This might be different from ``Position`` if one desires to
   simulate deviating behavior.

.. function:: STREAM_POSITION on_seek(me, STREAM_POSITION Position);

   This function is called upon a call to ``seek()``. ``Position`` is 
   the position that was requested from the caller of ``seek()``. The
   return value of this function tells what actual position is to be
   seeked in the input stream.
   
.. function:: size_t   on_before_load(me, const size_t ByteN);
   
   When ``load()`` function is called, before the actual load happens. ``ByteN``
   the requested number of bytes. The return value determines the number of
   bytes that will be actually requested.
   
.. function:: size_t  on_after_load(me, void* buffer, const size_t LoadedN, bool* end_of_stream_f);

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

Let the byte loader to be traced be of type ``ByteLoader_FILE`` reading
from a file ``"example.txt". With the following code, such a byte loader
is created and a byte loading prober is initialized to trace it. 

.. code-block:: cpp

   LEXER_ByteLoader* subject  = LEXER_ByteLoader_FILE_new("example.txt", true);
   FILE*             trace_fh = fopen("trace.log", "wb");
   LEXER_ByteLoader* tracer   = LEXER_ByteLoader_Probe_new(subject, trace_fh);

All that remains now is to set the member function callbacks to the
aforementioned functions.

.. code-block:: cpp

   tracer->on_tell        = MyTracer_on_tell;
   tracer->on_seek        = MyTracer_on_seek;
   tracer->on_before_load = MyTracer_on_before_load;
   tracer->on_after_load  = MyTracer_on_after_load;

This probing byte loader can be plugged into the lexical analyzer's
input chain.

.. code-block:: cpp

   LEXER_from_ByteLoader(&myLexer, tracer, NULL);

The only interaction that the client has with the lexer is to call the
``.receiver()`` member function. All stream navigation, loading and converting
happens in the background. With the given setup, though, the file ``"trace.log"``
will contain detailed information about the low-level interaction with
the input source.

The byte loader's API
####################

The byte loader's API towards its input source is indeterminate, so that it may
be adapted to a large variety of input sources. A byte loader's client is the
lexatom loader. It interacts with the byte loader throug a specific interface.
The discussion of ``ByteLoader_Probe`` already revealed the core mechanisms,
namely the mandatory procedure of *loading data*, and the optional
procedure of *input stream navigation*, i.e. reading and setting the
stream's input position. 

Input stream navigation only becomes necessary in two cases. First, when the
pre-context of a pattern requires an investigation of stream content backwards
which has already been removed from the buffer in order to free space for
loading new content.  Second, it becomes necessary when the user requires to
deliberately point the input position of the lexer to a specific position.

The API used by the lexatom loader is given by the set of the following functions.
All are implemented as function pointers in a ``ByteLoader`` struct.

.. function:: size_t load(ByteLoader* me, void* adr, const size_t, bool* eos_f);

   Loads ``N`` bytes into a buffer starting at adress ``adr``, if the end-of-stream
   is detected the flag ``*eos_f`` is set to true. The return value is the number
   of bytes that have been loaded.

.. function:: STREAM_POSITION tell(ByteLoader* me);

   Returns an integer value indicating the position in the stream from where the
   next loading will happen.

.. function:: void seek(ByteLoader* me, STREAM_POSITION position);

   Sets the input position in the stream from where the next loading will 
   happen. This function must at least be able to set the stream to 
   the initial position, if provided. In that case, it can only handle
   'binary' input streams.

   If this function is not provided, navigation, or loading backwards is
   not possible.

Each byte loader implementation must further provide a means to construct
and destruct it. For example, the byte loader for C standard I/O provides
the following interface for construction.

.. code-block:: C

    extern ByteLoader*  ByteLoader_FILE_new(FILE* fh, bool BinaryModeF);
    extern ByteLoader*  ByteLoader_FILE_new_from_file_name(const char*);

The ``new`` functions allocated and construct a byte loader.  The allocation is
done by the ``MemoryManager``. It is the ``MemoryManager`` that needs to be
customized, if allocation needs to be adapted. Internally the byte loader keeps
a function pointer ``delete_self`` which is called upon deletion. 

This API handles the complete life cycle of a byte loader. The three functions
for reading and stream navigation are sufficient to provide the lexatom loader 
with content, as explained in the upcoming section.

.. rubric:: Footnotes

   [#f0] Examples, where this does not hold are C-Standard library I/O
         functions when a file is not opened in binary mode in the 
         context of DOS vs. Unix newline definitions. Also, C++ streams
         with ``imbue``-ed decoders may behave anything but linear or
         sequential with respect to an input's position.

   [#f1] Section :ref:`sec_manual_buffer_filling` explains manual buffer
         filling, i.e. where user interaction is required.
