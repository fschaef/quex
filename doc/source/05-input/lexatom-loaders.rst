Lexatom Loaders
===============

Byte loaders provide plain, uninterpreted, and unformatted data from an
arbitrary input source.  A lexer runs on integers stored in a sequence of
equally sized cells of memory, called the *buffer*. A lexer expects a specific
encoding, by default ASCII/Unicode, which needs to be followed by the
integer sequence. The bridge from the byte loader to the lexer's buffer
is provided by a *lexatom loader*.

Somewhere before 2000 CE, texts where mostly stored in encodings where a letter
was represented by an integer less than 255 which could be stored in a single
byte. Examples of such encodings are ASCII and its variants, RUSCII and CP037.
In this case, the lexer only needs to be constructed to fit the particular
encoding. But, no translation or reformatting is required. For these cases
the *plain lexatom loader* is applied that solely passes the data from
the byte loader into the lexer's buffer.  

As long as the lexer is generated for a specific encoding, the buffer may be
filled without any conversions relying on the plain lexatom loader.
Alternatively, Quex may generate a lexer which runs on Unicode and let a
lexatom loader convert the incoming. Given a source encoding, the *converting
lexatom loader* translates it into Unicode before filling the lexer's buffer.
This approach is more flexible, since one and the same engine may be fed with a
variety of encodings only by switching the converter's source encoding. 

The two approaches of plain lexatom loading and converting lexatom loading
manifest in the two classes ``LexatomLoader_Plain`` and
``LexatomLoader_Converter``. Both are derived from ``LexatomLoader`` which defines
the interface by which the lexer may load lexatoms into its buffer. Since a
plain lexatom loader only passed through, it has no particular member objects
to maintain. The converting lexatom loader, however, contains a ``Converter``
object which does conversions and a stomach buffer to temporarily store data
to be converted. 


For the
task of conversion, one might rely on popular tools such as ICU and GNU's
IConv. To total list of prebuilt lexatom loaders is listed below, together with
the header files which are required and the constructors to be used.

.. data:: LexatomLoader_Plain

   Headers:

   ..code-block:: cpp

   Constructors:

   ..code-block:: cpp

   Passes data through as received from the byte loader.

.. data:: LexatomLoader_IConv

   Headers:

   ..code-block:: cpp

    #include <$$/lib/buffer/lexatoms/converter/iconv/Converter_IConv>
    #include <$$/lib/buffer/lexatoms/converter/iconv/Converter_IConv.i>

   Constructors:

   ..code-block:: cpp

   Applies GNU's IConv library to convert the input stream as received
   from the byte loader.

.. data:: LexatomLoader_ICU

   Headers:

   ..code-block:: cpp

    #include <$$/lib/buffer/lexatoms/converter/icu/Converter_ICU>
    #include <$$/lib/buffer/lexatoms/converter/icu/Converter_ICU.i>

   Constructors:

   ..code-block:: cpp

   Applies IBM's ICU library for decoding.

Construction and destruction of a lexatom loader is straightforward. For
construction or allocation a function with the suffix ``_new`` is used
and all required parameters need to be passed as arguments.


Their usage is straight forward. First, a converter must be created and then,
its pointer must be passed to the lexer, as shown below for the example of
the ``LexatomLoader_IConv``.

.. code-block:: cpp
    #include <$$/lib/buffer/lexatoms/converter/iconv/Converter_IConv>
    #include <$$/lib/buffer/lexatoms/converter/iconv/Converter_IConv.i>

    ...
    LEXER_Converter*  lexatom_loader = LEXER_Converter_IConv_new("UTF8", NULL);
    LEXER             lex;
    LEXER_from_file_name(&lex, "example.txt", lexatom_loader);
    ...

The first argument to the allocator names the incoming of the input data.  The
second argument names the desired output encoding. By default, this is unicode.
The converter relying on ICU can be accessed by replacing ``IConv`` in the
above example with ``ICU``. In any case, the according library needs to be
linked to the application which uses it.

Customized converters can be defined by deriving from ``LexatomLoader`` in the
same way as customized byte loaders are derived from ``ByteLoader``.
