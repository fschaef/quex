Lexatom Loaders
===============

Once, the delivery of raw data is safe, it needs to be prepared so that it fits
the requirements of the lexer's engine. If the encoding of the engine is the
same as the input encoding, then nothing needs to be done. The according
``LexatomLoader_Plain`` passes through anything that comes from the byte
loader. If, for example, the engine has been created with ``--encoding UTF8``
and the raw data comes UTF8 encoded, then the plain pass through is sufficient.
If, however, the engine has been generated without any specific encoding, then
by default Unicode codepoints are applied. In incoming UTF8 stream must be
converted, before it can be used by the engine. 

Relying on converters has a significant advantage. One and the same generated
engine may be run with a variety of encodings--provided that the converter is
able to do the job. Conversion, however, is not the only job that a lexatom
loader may perform. It is conceivable to have lexatom loaders that decrypt
incoming data or decompress it. Quex provides a lexatom loader that interfaces
with ICU and another that interfaces with IConv for character conversions.

Their usage is straight forward. First, a converter must be created and then,
its pointer must be passed to the lexer, as shown below for the example of
the ``LexatomLoader_IConv``.

.. code-block:: cpp
    #include <Easy/lib/buffer/lexatoms/converter/iconv/Converter_IConv>
    #include <Easy/lib/buffer/lexatoms/converter/iconv/Converter_IConv.i>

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
