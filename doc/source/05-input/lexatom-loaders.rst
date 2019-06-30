Lexatom Loading
===============

Byte loaders provide plain, uninterpreted, and unformatted data from an
arbitrary input source.  A lexer, however, runs on a sequence of lexatoms.
Physically, they are stored as integers in consecutive cells of memory called:
the *buffer*. The integer sequence needs to comply to the *input encoding* for
which a lexer has been designed (ASCII/Unicode by default).  The adaption of
raw input data into an appropriate format for the lexer is accomplished by the
*lexatom loader*. 

At the beginning of human-machine interaction, somewhere before 2000 CE,
machine readable texts were mostly stored in encodings which associate a
letter with an integer that fits a single byte [#f0]_.  A DFA's state
transitions would then trigger on integers that correspond to the encoding's
values of a character.  For example, in an ASCII-based DFA, a state
transition on character ``a`` manifests as a transition triggered by the
integer 97. If the application is restricted to one such homogeneous
encoding, it is sufficient to generate the lexer appropriately (see
``--encoding`` command line option).  Then, *lexatom loading* does not
do anything else, but passing-through the byte loader's data. 

Alternatively, a lexatom loader could reformat or convert incoming data. Such a
configuration has several potential advantages:

1. It separates an intermediate interpretation of raw data from 
   lexical analysis.

2. One and the same lexer may parse a large variety of encodings simply by
   switching the converters that feed it. 

3. Conversion can translate a longer sequence of code units to fewer 
   lexatoms, thus reducing the number of state transitions. 

A converting lexatom loader manages the buffer filling and consistent stream
navigation and interaction with the byte loader. The core task of conversion is
done, however, by an object that provides a ``Converter`` interface.  A
``Converter``'s only task is to translate a byte stream into a lexatom stream.
Quex provides pre-cooked converters for the GNU IConv library and IBM's ICU
library.

A lexer implements plain passing through, when its constructor receives a null pointer
for a converter.


.. code-block:: cpp

    #include <LexerUnicode>  
    ...
    LexerUnicode     lex("example.txt", nullptr);
    ...

When the constructor receives anything else but a null pointer, it takes it for
an converter an implements converting lexatom loading.  The ownership of the
converter is transferred to the lexer.  In the following example, a lexer is
setup with a ``Converter`` adapting GNU's IConv library to decode UTF8 data
streams to Unicode.  

.. code-block:: cpp

    #include <LexerUnicode>  
    #include <lib/quex/converter/iconv/Converter_IConv>  
    #include <lib/quex/converter/iconv/Converter_IConv.i> 
    #include <lib/quex/converter/iconv/Converter.i>       

    ...
    size_t           lexatomBitN = sizeof(LexerUnicode_lexatom_t) * 8;
    quex_Converter*  converter   = quex::Converter_IConv_new(LextomBitN, "UTF8", nullptr);
    LexerUnicode     lex("example.txt", converter);
    ...

After the inclusion of the lexer's header ``LexerUnicode``, the required header
and implementation for the IConv converter is included. ``"Converter.i"``
implements the base class' functionality.  Passing a null pointer as third
argument to the constructor of ``Converter_IConv``, initiates a conversion with
Unicode output. Once created, a pointer to a ``Converter`` can be passed to the
lexer's constructor.  The number of bits occupied a lexatom must be passed
explicitly, since a ``Converter`` is independent of a particular lexer
implementation and has no knowledge of the lexatom type defintion. In C,
relying on explicit function calls the aforementioned example
looks like below.

.. code-block:: cpp
    ...
    size_t           lexatomBitN = sizeof(LexerUnicode_lexatom_t) * 8;
    quex_Converter*  converter   = quex_Converter_IConv_new(LextomBitN, "UTF8", NULL);
    LexerUnicode     lex;
    LexerUnicode_from_file_name(&lex, "example.txt", converter);
    ...

Assuming that the engine for ``LexerUtf8`` has been generated with
``--encoding UTF8``, then ``LexerUtf8`` can consume the same input relying on
plain lexatom loading. Upon construction, nothing more is necessary than the
``nullptr`` as converter. The lexer can pass UTF8, but it is not possible 
to feed it with other encodings, as it was possible with a converter.

.. code-block:: cpp

    LexerUtf8   lex("example.txt", nullptr);

In contrast to a byte loader, a lexatom loader implements procedures that go
beyond the plain passing through of data from one API to another.  Lexatom
loaders maintain consistency of the input source, the lexer's buffer, and
possibly an intermediate translation buffer under the procedures of loading and
stream navigation. 

Byte Order Marks
================

A converter has the ability to adapt itself to the encoding of a file. Traditionally,
a so called 'byte-order-mark' BOM at the beginning of a file conveys the
file's encoding.  Quex provides a couple of functions to support BOM treatment.

.. function:: E_ByteOrderMark quex::bom_snap(FILE* file_handle);
.. function:: E_ByteOrderMark quex::bom_snap<T>(T* stream_handle);

Both functions return the byte order mark found at the current position. The
C++ stream implementation relies on templates in order to reduce requirements
on a provided stream. The requirements on type ``T`` are 

.. type:: T::pos_type

   defines the type which stores the input stream position.

.. type:: T::char_type

   defines the type used to represent a code unit.

.. function:: T::read(T::char_type* buffer, integer N);

   reading 'N' elements of ``sizeof(T::char_type)`` into ``buffer``.

.. function:: integer T::gcount();

   delivering the number of elements during the last call to ``read()``.

The helper function ``quex::bom_name(BOM)`` delivers a constant string holding
the name of a particular BOM as provided by ``quex::bom_snap(...)``. The BOM
may now directly be used to initialize a converter using a converters 
function ``.initialize_by_bom_id(BOM)``. An example is shown below.

.. code-block:: cpp

    FILE*              fh          = fopen("example.txt");
    quex::ByteLoader*  byte_loader = quex::ByteLoader_FILE_new(fh, true);
    E_ByteOrderMark    bom_id      = quex_bom_snap(fh);

    if( bom_id == QUEX_BOM_NONE ) bom_id = QUEX_BOM_UTF_8;

    if( ! converter->initialize_by_bom_id(converter, bom_id) ) {
        /* error handling */ ... return;
    }

    Lexer lex(byte_loader, converter);
    ...

Customization
#############

Customization of lexatom loading means to specify a conversion procedure
implemented in a derived class/struct of ``Converter``. In contrast to the
lexatom loader, a converter is not concerned with stream navigation (no tell,
no seek).  It provides an interface to an external tool which transforms a 
given array of input bytes into an array of output bytes. However, it may
have to manage some kind of statefulness.

Copy The pre-cooked implementations for IBM's ICU and GNU IConv provide a good
starting point.  A generated lexer comes with compilable versions of converters
in ``"lexer/lib/quex/converter/"`` and its subdirectories.  Implementing a 
customized converter, basically, means to provide a set of function pointers
which need to be setup by an explicit constructor call to the base class'
constructor, namely:

.. code-block:: cpp

    bool
    QUEX_NAME_LIB(Converter_construct)(QUEX_GNAME_LIB(Converter)* me,
                                       size_t       LexatomSize_bit,
                                       const char*  FromCodec, const char* ToCodec,
                                       bool         (*initialize)(QUEX_GNAME_LIB(Converter)*, 
                                                                  const char* FromCodingName, 
                                                                  const char* ToCodingName),  
                                       bool         (*initialize_by_bom_id)(QUEX_GNAME_LIB(Converter)*, 
                                                                            E_ByteOrderMark),
                                       E_LoadResult (*convert)(QUEX_GNAME_LIB(Converter)*, 
                                                               uint8_t**      source, const uint8_t* SourceEnd, 
                                                               void** drain,  const void*            DrainEnd),
                                       void         (*destruct)(QUEX_GNAME_LIB(Converter)*),
                                       ptrdiff_t    (*stomach_byte_n)(QUEX_GNAME_LIB(Converter)*),
                                       void         (*stomach_clear)(QUEX_GNAME_LIB(Converter)*),
                                       void         (*print_this)(QUEX_GNAME_LIB(Converter)*))

Any function pointer passes as null pointer is assigned as such and de-activated.
The basic tasks of a byte loader are *data loading* and *stream navigation*,
whereby the latter is optional [#f3]_.  A derived byte loader must call the
base constructor function of ``ByteLoader``, namely:

.. function:: bool initialize(Converter* me, const char* FromEncodingName, E_CodeUnitSize DrainElementSize, const char* ToEncodingName);

.. function:: bool initialize_by_bom_id(quex::Converter QUEX_NAME_LIB(Converter_tag)* me, E_ByteOrderMark BomId);
       
       Initializes the converter according the given BomId at the beginning of the data stream. 
       An error during is reported as 'false'.                                                

.. function:: E_LoadResult convert(Converter* me, uint8_t**  source, const uint8_t* SourceEnd, void**     drain,  const void*    DrainEnd);

    Converts incoming bytes in the region from ``*source`` to ``SourceEnd``
    and writes the result into the region from ``*drain`` to ``DrainEnd``.
    ``SourceEnd`` points to the first byte behind the source buffer region.
    ``DrainEnd`` points to the first lexatom behind the drain buffer region.

The conversion happens according to the specification passed earlier
to ``initialize``, respectively what ``initialize_by_bom_id`` has setup.
After the call to ``convert``, the ``*source`` pointer points the the first
byte that has not yet been consumed. The ``*drain`` pointer points behind
the last lexatom that has been written. This process is pinpointed in 
figure :ref:`fig-lexatom-converter-convert`.

.. code-block:: ascii
     *
     * BEFORE:         *source              SourceEnd
     *                 |                    |
     *          [      .....................]   source buffer
     *
     *               *drain         DrainEnd
     *               |              |
     *          [....               ] drain buffer
     *

     *  
     * AFTER:                          *source                              
     *                                 |     
     *          [                      .....]   source buffer
     *
     *                        *drain 
     *                        |      
     *          [.............      ] drain buffer
     *

.. function:: ptrdiff_t stomach_byte_n(quex::Converter*);

   Returns the number of bytes that the converter still holds in its 
   internal buffer.

.. function:: void      stomach_clear(quex::Converter*);

   Clears the internal 'stomach' of the converter.

This stomach-clearing is done whenever a conversion discontinuity appears.  Such
cases appear only in cases of input stream navigation on lexatom-basis [#f1]. 
In case a converter has no stomach, ``stomach_byte_n()`` may simply return
``0`` and ``stomach_clear()`` may be an empty function [#f2].

.. function:: void delete_self(Converter*);

   In ``C`` this is the function that deletes the converter. However, if not
   specified differently, a lexer takes over the ownership over the converter
   and deletes without user interaction.

.. function:: void  print_this(Converter*);

   Prints current state of 'this' converter.                             

.. variable:: int byte_n_per_lexatom;   // -1 => undetermined.

   In case that the source encoding defines a fixed number of bytes per lexatom, 
   this number can be specified here. If not ``-1`` must be set. The lexatom 
   loader may use this value to optimize the seek procedure for stream navigation.

.. variable:: int input_code_unit_size; // -1 => undetermined. 

   The code unit size of the source encoding. For example, UTF8 specifies
   code units in terms of bytes. UTF16 defines code units of 2 bytes.

The functions of this API are, actually, function pointers for compatibility
with the C-implementation. A customized converter needs to assign those 
function pointers by means of a call to the base ``Converter``'s constructor
function. A good starting point for a converter definitions are the pre-cooked
converters for IConv and ICU which come along with the Quex package.

.. rubrik:: Footnotes

   [#f0] Examples of such encodings, still in use, are ASCII, the ISO-8856-* variants, 
         RUSCII, and CP037.  The homogenous triggering concept extends to any encoding 
         where character representations are stored in single code units. UTF32, 
         for example stores each character in four bytes. 

   [#f1] This may happen either due to a call to excessive stream navigation
         calls to ``seek()``, ``seek_forward()``, ``seek_backward()``, ``undo()``, ``undo_n()``,
         or due to internally triggered navigation to match for very pre-contexts
         before the lower border of the currently loaded content.

   [#f2] The initial reason for introducing the function pointer was the behavior of the 
         ICU converters of IBM(R). They do maintain an internal state and 'stomach'.                                              

