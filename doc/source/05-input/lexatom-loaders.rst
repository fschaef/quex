Lexatom Loaders
===============

Byte loaders provide plain, uninterpreted, and unformatted data from an
arbitrary input source.  A lexer, however, runs on integers stored in a
sequence of equally sized cells of memory, called the *buffer*. The integer
sequence needs to comply to the *input encoding* for which a lexer has been
designed (ASCII/Unicode by default) .  The bridge from the byte loader to the
lexer's buffer is provided by a *lexatom loader*.

Somewhere before 2000 CE, machine readable texts where mostly stored in
encodings where a letter was represented by an integer less than 256 which
could be stored in a single byte. Examples of such encodings are ASCII, the
ISO-8856-* variants, RUSCII, and CP037. In these cases, it is sufficient to
design the state transitions of a lexer, such that the numeric triggers
correspond to the encoding's values for the triggering characters. A state
transition on character ``a`` would correspond to a transition on the numeric
value of 97 (0x61). This concept can be extended to any encoding where
character representations are stored in code units of equal size. UTF32, for
example stores each character in four bytes. If the lexer's engine is generated
for encodings where a character corresponds 1 to 1 to its code units, then no
translation is required. Then, the *plain lexatom loader* can be applied which
solely passes the data from the byte loader into the lexer's buffer.  

Alternatively, Quex may generate a DFA with state transitions triggering on
numbers according to a fixed-size code unit encoding, such as ASCII or UTF32. A
*converting lexatom loader*, then, translates the incoming data before filling
the lexer's buffer. This approach is more flexible, since one and the same
engine may be fed with a variety of encodings only by switching the converter's
source encoding.  The core procedure of translating a byte stream into a stream
of lexatoms happens inside an object defined by the interface class called
``Converter``. The converting lexatom loader manages the placement of the
``Converter``\ s output, i.e. the lexatoms, into the lexer's buffer. Any 
implementation of a conversion must happen in a derived class of ``Converter``.
Quex provides pre-cooked converters for the GNU IConv library and
IBM's ICU library.

A lexer's constructor receives pointers to a ``ByteLoader`` and a ``Converter``
object. It takes the converter and plugs it into a converting lexatom loader to
provide the lexer buffer's input.  If a ``NULL``, ``nullptr``, or ``0`` is
passed as ``Converter`` pointer to the constructor, then plain lexatom loading
is applied, as shown below.

.. code-block:: cpp

    #include <LexerUnicode>  
    ...
    LexerUnicode     lex("example.txt", nullptr);
    ...

In the following example, a lexer is setup with a ``Converter`` adapting GNU's
IConv library to decode UTF8 data streams to Unicode.  

.. code-block:: cpp
    #include <LexerUnicode>  
    #include <lib/quex/converter/iconv/Converter_IConv>  
    #include <lib/quex/converter/iconv/Converter_IConv.i> 
    #include <lib/quex/converter/iconv/Converter.i>       

    ...
    size_t           lexatomBitN = sizeof(LexerUnicode_lexatom_t)<<3;
    quex_Converter*  converter = quex_Converter_IConv_new(LextomBitN, "UTF8", nullptr);
    LexerUnicode     lex("example.txt", converter);
    ...

After the inclusion of the lexer's header ``LexerUnicode``, the required header
for the IConv converter is included. The next two includes paste the
implementation of the IConv converter and the base class ``Converter`` into the
current file.  Passing the ``nullptr`` as third argument to the constructor
of ``Converter_IConv``, initiates a conversion with Unicode output. Once created,
a pointer to a ``Converter`` can be passed to the lexer's constructor.
The only difference in C are the explicit calls to a function that 
does ``new`` and the constructor of the lexer, i.e.

.. code-block:: cpp
    ...
    quex_Converter*  converter = quex_Converter_IConv_new(LextomBitN, "UTF8", NULL);
    LexerUnicode     lex;
    LexerUnicode_from_file_name(&lex, "example.txt", converter);
    ...

 Assuming that the engine for ``LexerUtf8`` has been generated with
 ``--encoding UTF8``, then ``LexerUtf8`` can consume the same input relying on
 plain lexatom loading. Upon construction, nothing more is necessary than the
 ``nullptr`` as converter.

.. code-block:: cpp
    LexerUtf8   lex("example.txt", nullptr);

In constrast to a byte loader, a lexatom loader implements procedures that go
beyond the plain passing through of data from one API to another.  Lexatom
loaders maintain consistency of the input source, the lexer's buffer, and
possibly an intermediate translation buffer under the procedures of loading and
stream navigation. While the converting lexatom loader orchistrates the
complete procedure it relies on a ``Converter`` object to perform its main
task. For applications requiring conversion procedures beyond the ones provided
one must implement a derived class of ``Converter``.

Customization
#############

Customization of lexatom loading means specifying a conversion procedure.
A lexer interacts with the lexatom loader and a lexatom loader interacts
with a ``Converter``. Input conversion procedures need to follow the 
API of a ``Converter`` so that they can be plugged into the system
seemlessly. This is done by deriving from ``Converter`` and implementing
the according member functions.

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

   [#f1] This may happen either due to a call to excessive stream navigation
         calls to ``seek()``, ``seek_forward()``, ``seek_backward()``, ``undo()``, ``undo_n()``,
         or due to internally triggered navigation to match for very pre-contexts
         before the lower border of the currently loaded content.

   [#f2] The initial reason for introducing the function pointer was the behavior of the 
         ICU converters of IBM(R). They do maintain an internal state and 'stomach'.                                              

