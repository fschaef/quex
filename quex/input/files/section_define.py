import quex.engine.misc.error                   as     error
from   quex.engine.misc.file_in                 import read_until_character, \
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

          \function SOMETHING(sm = X, set = Y, number = N):
          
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
        
        # Get the name of the pattern
        if check(fh, "\\macro"): name, value = _parse_macro(fh)
        else:                    name, value = _parse_shorthand(fh)

        blackboard.shorthand_db[name] = value

def _parse_macro(fh):
    signature_str = read_until_character(fh, ":").strip()
    if not signature_str: 
        error.log("Missing signature for macro definition.\n"
                  "(Possibly misplaced ':').", fh)
   
    signature     = Signature.from_String(signature_str)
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


