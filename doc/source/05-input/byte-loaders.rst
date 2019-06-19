Byte Loaders
============

A byte loader connects to low-level interface and provides data in a normalized
way to a lexatom loader.  A byte loader can load consecutive equal-sized byte
chunks into a memory section. Naturally, a chunk is of one byte in size.
However, there are APIs where bytes can only be loaded in terms of two or even
four bytes [#f0]_. Despite being possibly only able to load chunks, a byte
loader associates each byte it loads with a *byte index*, or a *position*. The
byte index of the first byte in the stream is *zero*. For any two consecutive
bytes it holds that if the position of the front byte is *i*, the position of
the subsequent byte is *i+1* [#f1]_. The granularity of positioning, however,
might be restricted to positions which are multiples of the byte chunk's
size.

.. note:: Inheritance in C

    In C, inhertance is implemented by means of a member ``base`` at the
    beginning of a struct. Since a pointer to an object always points to the
    first member, a pointer to a derived struct points to ``base``.  This way,
    polymorphism is possible, since a pointer to derived struct may act as a
    pointer to a base struct.

    TODO: Figure

Implementation of byte loaders are provided in terms of derived classes/strucs
of ``ByteLoader``.  The set of pre-cooked byte loaders which are delivered
along with Quex, is shown in table :ref:`tab_byte_loaders`. 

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
    ``ByteLoader_Monitor``   Pass through and monitor interactions.
   ======================== ============================================

A byte loader is best allocated and initialized with a the *new* functions
provided along with each implementation. Those functions allocated a byte
loader (relying on the memory manager), ininitalize it, and raise internally a
flag which allows the lexer to destruct and delete the byte loader when it is
of no more use. The ``ByteLoader_FILE``, for example, provides a byte loader
that relies on the Standard C I/O routines as declared in in the header file
``stdio.h``. It provides the following *new* functions:

.. function:: quex_ByteLoader_FILE_new(FILE* fh, bool BinaryModeF);
.. function:: quex_ByteLoader_FILE_new_from_file_name(const char* FileName);

Or, respectively in C++

.. function:: quex::ByteLoader_FILE_new(FILE* fh, bool BinaryModeF);
.. function:: quex::ByteLoader_FILE_new_from_file_name(const char* FileName);

Notably, all byte loaders are located in namespace ``quex``, which means that
they are independent of a particular lexer configuration.

In general, a byte loader takes over ownership over any non-constant argument
passed to the constructor or new function. That is for example, file handles
are being closed upon a byte loader's destruction. The user must not close any
file handle being plugged into a byte loader. Stream handles are closed,
destructed and de-allocated in the same way.  The ``ByteLoader_Monitor``
takes another byte loader to be monitored. This monitored byte loader is
destructed along with a the probe byte loader's destructor call.  However,
the ``ByteLoader_Memory`` behaves differently! It does not dare to
deallocate the memory which has been pointed to from extern.  The memory
remains in the user's ownership.

Byte loaders may be very well be constructed or allocated relying on the
standard C/C++ procedures. They may be allocated and initialized 
by the ``new`` operator.  They may be initialized by means of constructors, 
``_construct`` functions, or *placement new*. In all those cases, though,
the lexer does not take over ownership over the byte loader and it is 
the task of the user to remove the object. The particular functions for
byte loader creation may be reviewed in the according header file.

.. warning:: Local variables

   With a byte loader that takes ownership over non-constant arguments, it is
   particularly *a bad idea to plug-in a pointer to a local variable*.
   A local variable is deallocated when the  threat of control reaches
   the end of its scope. Additionally, the byte loader deallocates it upon
   the event of its own destruction. When this double-deallocation happens, 
   the program will *crash*.

There are cases, where it is necessary to manually delete a byte loader before it
is actually plugged into a lexer.  A typical example is the stepwise
construction of lexer components. When a failure prevents the construction
of a lexer, but the byte loader has already been created, the deletion must be
accomplished outside the lexer. The simplest way to delete a byte loader
created with a ``_new`` function is to call the according delete function, 
namely in C like it is shown below.

   .. code-block::cpp

      ByteLoader  byte_loader = quex_ByteLoader_FILE_new_from_file_name(...);
      ...
      quex_ByteLoader_delete(&byte_loader); 

And, in C++ it is done like this.

   .. code-block::cpp

      ByteLoader  byte_loader = quex::ByteLoader_FILE_new_from_file_name(...);
      ...
      quex::ByteLoader_delete(&byte_loader); 

The delete function sets the pointer to zero, as soon as the byte loader is
deleted.  If the byte loader pointer is already zero, delete does nothing.

The byte loader interface, mainly, implements the functions ``tell()``,
``seek()``, and ``read()``.  ``tell()`` delivers the index of the next byte
to be loaded.  ``seek()`` sets a specific load position.  ``load()`` loads
a consecutive sequence of byte chunks from the stream starting at the byte
with the current byte index. Implementations for particular low-level APIs
are either identical or close to the *tell-seek-load scheme*. An
implementation of a ``ByteLoader`` basically passes arguments through to
low-level APIs and returns what the low-level API returns.


``ByteLoader_Monitor``
====================

The byte loading process can be monitored by means of a ``ByteLoader_Monitor``.
For that, a byte loader ``ByteLoader_XYZ`` to be probed must be replaced by a
``ByteLoader_Monitor`` object that inhibits a ``ByteLoader_XYZ``. The probing
byte loader satisfies the calls to ``tell()``, ``seek()``, and ``load()`` by
calling the referred byte loader's API. However, a call to any of these
functions triggers the call to customizable callback functions. By means of
these callbacks the byte loading interactions can be monitored and possibly
distorted (for testing purposes). These features make it is a useful tool for
tracing and testing of a low-level functionality that completely takes place
behind the scenes. The ``_new`` function is

.. function:: quex::ByteLoader_Monitor_new)(ByteLoader* subject, void* reference_object);

    The function creates a byte loader that mimics the byte loader ``subject``.
    The monitoring byte loader takes over the ownership over the ``subject``.
    Optionally, a pointer to a reference object may be passed, or a null
    pointer. The member callback functions can access this object as
    ``me->reference_object`` and may cast it to a particular type.

For C, the namespace specifier ``quex::`` is replaced by a prefix ``quex_``. A
monitoring byte loader contains a set of callback member functions which can be 
set to trigger upon specific events. They are listed below. ``pos_type`` shall be
 a placeholder for ``QUEX_TYPE_STREAM_POSITION``. ``me`` is a pointer to the
 byte loader itself. A function pointer which is not configured, remains a null 
 pointer and no according reporting action is applied.

.. function:: pos_type on_tell(me, pos_type P);

   The function is called upon a call to ``tell()``.  ``P`` carries the
   byte index return by the subject's ``tell()`` function.  The monitoring
   byte loader finally returns what this callback returns. So, by means of
   this callback, the return value of ``tell()`` can be controlled.

.. function:: pos_type on_seek(me, pos_type P);

   This function is called upon a call to ``seek()`` where ``P`` is 
   the position that was requested from the caller. This return value
   of this callback is taken as the actual position to be seeked by 
   the monitored byte loader.
   
.. function:: size_t   on_before_load(me, const size_t ByteN);
   
   When ``load()`` function is called, before the load happens. ``ByteN``
   the requested number of bytes. The return value determines the number of
   bytes that will be actually requested.
   
.. function:: size_t  on_after_load(me, void* buffer, const size_t LoadedN, bool* end_of_stream_f);

   When ``load()`` finished, this function is called. ``buffer`` is a pointer
   to the memory region to fill. ``LoadedN`` is the number of bytes which the
   ``load()`` loaded. ``end_of_stream_f`` is ``true`` if an end of stream has
   been detected. The return value of this callback is the number that will 
   be reported to have been loaded.

The following example traces the byte loading process into a file. First, the
tracing callbacks need to be defined.

.. code-block::cpp

   pos_type MyTracer_on_tell(me, pos_type Position);
   { 
     FIILE fh = (FILE*)me->reference_object;
     fprintf(fh, "%s: tell() -> %li\n", asciitime(), Position);
     return Position;
   }
   pos_type MyTracer_on_seek(me, pos_type Position);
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
             *end_of_stream_f ? " (eof)" : "(*)");
     return ByteN;
   }

Let the byte loader to be traced be of type ``ByteLoader_FILE`` reading
from a file ``"example.txt". With the following code, such a byte loader
is created and a byte loading prober is initialized to trace it. 

.. code-block:: cpp

   quex::_ByteLoader* subject  = quex::_ByteLoader_FILE_new("example.txt", true);
   FILE*             trace_fh = fopen("trace.log", "wb");
   quex::_ByteLoader* monitor  = quex::_ByteLoader_Monitor_new(subject, trace_fh);

All that remains now is to set the member function callbacks to the
aforementioned functions.

.. code-block:: cpp

   monitor->on_tell        = MyTracer_on_tell;
   monitor->on_seek        = MyTracer_on_seek;
   monitor->on_before_load = MyTracer_on_before_load;
   monitor->on_after_load  = MyTracer_on_after_load;

This probing byte loader can be plugged into the lexical analyzer's
input chain.

.. code-block:: cpp

   MyLexer  lexer(monitor, nullptr);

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
The discussion of ``ByteLoader_Monitor`` already revealed the core mechanisms,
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

.. function:: pos_type tell(ByteLoader* me);

   Returns an integer value indicating the position in the stream from where the
   next loading will happen.

.. function:: void seek(ByteLoader* me, pos_type position);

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

   [#f1] The term *byte index* comprises a byte position's properties through
         its analogy to *indices* in C-arrays.

