import quex.engine.misc.error                   as     error
from   quex.engine.misc.file_operations         import open_file_or_die
from   quex.engine.misc.file_in                 import optional_flags, \
                                                       read_until_whitespace, \
                                                       read_until_character, \
                                                       check, \
                                                       read_identifier, \
                                                       skip_whitespace, \
                                                       EndOfStreamException
import quex.input.regular_expression.core       as     regular_expression
from   quex.input.regular_expression.macro      import PatternShorthand, \
                                                       MacroCall
from   quex.input.code.base                     import SourceRef
import quex.blackboard                          as     blackboard
from   quex.output.syntax_elements              import Signature

def parse(fh):
    """Parses pattern definitions of the form:
   
          WHITESPACE  [ \t\n]
          IDENTIFIER  [a-zA-Z0-9]+
          OP_PLUS     "+"

          \macro SOMETHING(sm = X, set = Y, number = N):
          
       That means: 'name' whitespace 'regular expression' whitespace newline.
       Comments can only be '//' nothing else and they have to appear at the
       beginning of the line.

       One regular expression can have more than one name, but one name can 
       only have one regular expression.
    """
    if not check(fh, "{"):
        error.log("define region must start with opening '{'.", fh)

    while 1 + 1 == 2:
        if check(fh, "}"): 
            return
        
        skip_whitespace(fh)
        # Get the name of the pattern
        if  check(fh, "\\macro"): name, value = _parse_macro(fh)
        elif check(fh, "\\plot"): _parse_plot(fh); continue
        else:                     name, value = _parse_shorthand(fh)
        ## print "#DONE"
        blackboard.shorthand_db[name] = value
        ## print "#shorthand_db:", id(shorthand_db), shorthand_db

def _parse_plot(fh):
    PatternDict = blackboard.shorthand_db

    sr = SourceRef.from_FileHandle(fh)

    flags = optional_flags(fh, "brief pattern action pair list", "he", 
                           {"h": "(default) hexadecimal values",
                            "d": "decimal values",
                            "c": "unicode characters",
                            "e": "(default) print shortcut to file with same name + \".dot\"",
                            "f": "plot expression to file (name to follow)",
                           },
                           BadCombinationList=["hdc", "ef"])

    skip_whitespace(fh)
    if "f" in flags:
        pos = fh.tell()
        file_name = read_until_whitespace(fh)

        if not file_name:
            error.log("Missing file name after '\plot' (option 'f' for filename).", sr)

        skip_whitespace(fh)
        pattern = regular_expression.parse(fh, 
                                           Name="\plot",
                                           AllowAcceptanceOnNothingF = True,
                                           AllowPreContextF=False,
                                           AllowPostContextF=False) 
        if not pattern: dfa = None
        else:           dfa = pattern.extract_sm()

    else:
        identifier = read_identifier(fh)
        if not identifier:
            error.log("Missing identifier following '\plot'.", sr)
        file_name  = "%s.dot" % identifier

        reference = PatternDict.get(identifier)
        if not reference:
            error.log("Dfa '%s' has not been defined yet." % identifier, sr)

        dfa = reference.get_DFA()

    if dfa is None:
        fh.seek(pos)
        error.log("Expression did not result in DFA.", fh)

    if "h" in flags:
        Option = "hex"
    elif "d" in flags:
        Option = "dec"
    else:
        Option = "utf8"

    txt = dfa.get_graphviz_string(NormalizeF=True, Option=Option)

    fh = open_file_or_die(file_name, "wb")
    fh.write(txt)
    fh.close()

    error.note("plot (%s) to file '%s'." % (flags, file_name), sr)

def _parse_macro(fh):
    signature_str = read_until_character(fh, ":").strip()
    if not signature_str: 
        error.log("Missing signature for macro definition.\n"
                  "(Possibly misplaced ':').", fh)
   
    signature = Signature.from_String(signature_str)
    for arg in signature.argument_list:
        if not arg.name:
            error.log("Missing argument name in macro defitions.", fh)

    pos = fh.tell()
    reference_sr = SourceRef.from_FileHandle(fh)
    try:
        skip_whitespace(fh) #, ExceptNewlineF=True)
        # The function body remains a string until it is parsed at expansion time.
        function_body = read_until_character(fh, "\n").strip()
        name          = signature.function_name
        value         = MacroCall(signature.argument_list,
                                  function_body, 
                                  reference_sr)
        print "#macro:", name, function_body
    except EndOfStreamException:
        fh.seek(pos)
        error.log("End of stream reached while parsing '%s' in 'define' section.",
                  fh)

    return name, PatternShorthand(name, value, SourceRef.from_FileHandle(fh), 
                                  signature.function_name)

def _parse_shorthand(fh):
    skip_whitespace(fh)
    name = read_identifier(fh, 
                           OnMissingStr="Missing identifier for pattern definition.")

    if blackboard.shorthand_db.has_key(name):
        error.log("Second definition of pattern '%s'.\n" % name + \
                  "Pattern names must be unique.", fh)

    pos = fh.tell()
    try:
        if check(fh, "}", SkipWhitespaceExceptNewlineF=True): 
            error.log("Missing regular expression for pattern definition '%s'." % \
                      name, fh)

        skip_whitespace(fh)
        pattern = regular_expression.parse(fh, 
                                           Name="define",
                                           AllowAcceptanceOnNothingF = True,
                                           AllowPreContextF=False,
                                           AllowPostContextF=False) 

    except EndOfStreamException:
        fh.seek(pos)
        error.log("End of stream reached while parsing '%s' in 'define' section.",
                  fh)

    state_machine = pattern.extract_sm()

    value = PatternShorthand(name, state_machine, SourceRef.from_FileHandle(fh), 
                             pattern.pattern_string())

    return name, value


