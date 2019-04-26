
import quex.input.regular_expression.core as     regular_expression
import quex.input.files.mode_option       as     mode_option
import quex.input.files.consistency_check as     consistency_check
import quex.input.files.code_fragment     as     code_fragment
from   quex.input.files.specifier.mode    import Mode_PrepPrep     
from   quex.input.code.core               import CodeUser
from   quex.input.code.base               import SourceRef
                                          
import quex.engine.misc.error             as     error
import quex.engine.misc.similarity        as     similarity
from   quex.engine.misc.file_in           import EndOfStreamException, \
                                                 check, \
                                                 check_or_die, \
                                                 read_identifier, \
                                                 read_until_letter, \
                                                 read_until_whitespace, \
                                                 is_identifier, \
                                                 skip_whitespace, \
                                                 optional_flags
from   quex.output.token.id_generator     import token_id_db_enter

import quex.token_db   as token_db
import quex.blackboard as     blackboard
from   quex.blackboard import setup as Setup, \
                              Lng, \
                              standard_incidence_db

from   collections import namedtuple

def parse(fh, mode_prep_prep_db):
    """This function parses a mode description and enters it into the 
    'blackboard.mode_prep_prep_db'. Modes are represented by Mode_PrepPrep
    objects.
    """

    # NOTE: Catching of EOF happens in caller: parse_section(...)
    skip_whitespace(fh)
    mode_name = read_identifier(fh, OnMissingStr="Missing identifier at beginning of mode definition.")
    error.insight("Mode '%s'" % mode_name)

    # NOTE: constructor does register this mode in the mode_db
    new_mode = Mode_PrepPrep(mode_name, SourceRef.from_FileHandle(fh))
    if new_mode.name in mode_prep_prep_db:
        error.log("Mode '%s' has been defined twice.\n" % new_mode.name,
                  new_mode.sr, DontExitF=True)
        error.log("Earlier definition here.",
                  mode_prep_prep_db[new_mode.name].sr)

    mode_prep_prep_db[new_mode.name] = new_mode

    # (*) inherited modes / option_db
    skip_whitespace(fh)
    dummy = fh.read(1)
    if dummy not in [":", "{"]:
        error.log("missing ':' or '{' after mode '%s'" % mode_name, fh)

    if dummy == ":":
        __parse_option_list(new_mode, fh)

    # (*) read in pattern-action pairs and events
    while __parse_element(new_mode, fh): 
        pass

def finalize_modes(ModePrepPrepDb):
    assert not Setup.token_class_only_f
    assert not Setup.converter_only_f
    assert ModePrepPrepDb

    mode_prep_db = __finalize_modes_prep(ModePrepPrepDb)

    return dict((name, mode_prep.finalize(mode_prep_db)) 
                for name, mode_prep in mode_prep_db.iteritems() 
                if mode_prep.implemented_f())

def __finalize_modes_prep(ModePrepPrepDb):
    assert not Setup.token_class_only_f
    assert not Setup.converter_only_f

    assert all(isinstance(x, Mode_PrepPrep) for x in ModePrepPrepDb.itervalues())

    _add_entry_exit_permissions_to_all_if_none_is_set(ModePrepPrepDb)

    _check_inheritance_relationships(ModePrepPrepDb)
    base_class_sequence_db = _determine_base_mode_db(ModePrepPrepDb)
    derived_class_db       = _determine_derived_mode_name_db(ModePrepPrepDb)

    # (*) Mode_PrepPrep --> Mode_Prep
    #     * collection of options_db from base modes
    #     * collection of incidence_db from base modes
    #     * finalize all mentioned patterns in a mode
    #       (patterns are not yet collected from base modes)
    mode_prep_db = dict(
        (name, mode_prep_prep.finalize(base_class_sequence_db[name],
                                       derived_class_db))
        for name, mode_prep_prep in ModePrepPrepDb.iteritems()
    )

    # (*) Mode_Prep: pre finalize
    #     All patterns of all modes have been finalized
    #     => collect all patterns and loopers from base modes 
    #     => generate pattern list / terminal configuration
    for mode_prep in mode_prep_db.itervalues():
        mode_prep.pre_finalize(mode_prep_db)

    consistency_check.do_pre(mode_prep_db.values())

    __determine_initial_mode(mode_prep_db)

    # (*) Mode_Prep --> Mode
    #     Pattern lists are determined for each mode
    #     => Each mode is determined whether mode is implemented or not.
    #     => Determine the concerned mode names for mode handlers
    consistency_check.do(mode_prep_db.values())

    return mode_prep_db

def __determine_initial_mode(ModePrepDb):
    assert not Setup.token_class_only_f
    assert not Setup.converter_only_f

    if not blackboard.initial_mode.sr.is_void():
        return

    # Choose an applicable mode as start mode
    first_candidate = None
    for name, mode in ModePrepDb.iteritems():
        if not mode.implemented_f(): 
            continue
        elif first_candidate is not None:
            error.log("No initial mode defined via 'start' while more than one applicable mode exists.\n" + \
                      "Use for example 'start = %s;' in the quex source file to define an initial mode." \
                      % first_candidate.name)
        else:
            first_candidate = mode

    if first_candidate is None:
        error.log("No mode that can be implemented--all modes <inheritable: only>.")
    else:
        blackboard.initial_mode = CodeUser(first_candidate.name, SourceReference=first_candidate.sr)

def __parse_option_list(new_mode, fh):
    position = fh.tell()
    try:  
        # ':' => inherited modes/option_db follow
        skip_whitespace(fh)

        __parse_base_mode_list(fh, new_mode)
        
        while mode_option.parse(fh, new_mode):
            pass

    except EndOfStreamException:
        error.error_eof("mode '%s'." % new_mode.name, fh, position)

def __parse_base_mode_list(fh, new_mode):
    new_mode.direct_base_mode_name_list = []
    trailing_comma_f    = False
    while 1 + 1 == 2:
        if   check(fh, "{"): fh.seek(-1, 1); break
        elif check(fh, "<"): fh.seek(-1, 1); break

        skip_whitespace(fh)
        identifier = read_identifier(fh)
        if not identifier: break

        new_mode.direct_base_mode_name_list.append(identifier)
        trailing_comma_f = False
        if not check(fh, ","): break
        trailing_comma_f = True


    if trailing_comma_f:
        error.warning("Trailing ',' after base mode '%s'." % new_mode.direct_base_mode_name_list[-1], fh) 
        
    elif len(new_mode.direct_base_mode_name_list) != 0:
        # This check is a 'service' -- for those who follow the old convention
        pos = fh.tell()
        skip_whitespace(fh)
        dummy_identifier = read_identifier(fh)
        if dummy_identifier:
            error.log("Missing separating ',' between base modes '%s' and '%s'.\n" \
                      % (new_mode.direct_base_mode_name_list[-1], dummy_identifier) + \
                      "(The comma separator is mandatory since quex 0.53.1)", fh)
        fh.seek(pos)

def __parse_element(new_mode, fh):
    """Returns: False, if a closing '}' has been found.
                True, else.
    """
    position = fh.tell()
    try:
        skip_whitespace(fh)
        # NOTE: Do not use 'read_word' since we need to continue directly after
        #       whitespace, if a regular expression is to be parsed.
        position = fh.tell()

        identifier = read_identifier(fh)
        if identifier == "keyword_list":
            return __parse_keyword_list(new_mode, fh)
        elif similarity.get(identifier, ["keyword_list", "key words"]) != -1:
            error.warning("'%s' is similar to keyword 'keyword_list'.\n" 
                          "For clarity, use quotes." % identifier, fh)
        elif identifier == "brief":
            return __parse_brief(new_mode, fh)
        elif similarity.get(identifier, ["brief", "briefing", "briefly"]) != -1:
            error.warning("'%s' is similar to keyword 'brief'.\n"
                          "For clarity, use quotes." % identifier, fh)

        fh.seek(position)
        word = read_until_whitespace(fh)
        if word == "}":                         return False
        # -- check for 'on_entry', 'on_exit', ...
        elif __parse_event(new_mode, fh, word): return True

    except EndOfStreamException:
        error.error_eof("pattern or event handler", fh, position)


    try:
        fh.seek(position)
        pattern_list     = regular_expression.parse_multiple_result(fh)
        for pattern in pattern_list:
            pattern.set_source_reference(SourceRef.from_FileHandle(fh, new_mode.name))

    except EndOfStreamException:
        error.error_eof("regular expression for pattern", fh, position)


    position = fh.tell()
    try:
        __parse_action(new_mode, fh, pattern_list)

    except EndOfStreamException:
        error.error_eof("start of mode element: code fragment for '%s'" % pattern_list[0].pattern_string(), fh, position)

    return True

def __parse_action(new_mode, fh, pattern_list):
    position = fh.tell()
    try:
        skip_whitespace(fh)
        position = fh.tell()
            
        code = code_fragment.parse(fh, "regular expression", ErrorOnFailureF=False) 
        if code is not None:
            assert isinstance(code, CodeUser), "Found: %s" % code.__class__
            for pattern in pattern_list:
                new_mode.add_pattern_action_pair(pattern, code, fh)
            return

        fh.seek(position)
        word = read_until_letter(fh, [";"])
        if   word == "PRIORITY-MARK":
            error.log("PRIORITY-MARK is has been renamed to 'DEMOTION'.", fh)
        elif word == "DEMOTION":
            # This mark 'lowers' the priority of a pattern to the priority of the current
            # pattern index (important for inherited patterns, that have higher precedence).
            # The parser already constructed a state machine for the pattern that is to
            # be assigned a new priority. Since, this machine is not used, let us just
            # use its id.
            fh.seek(-1, 1)
            check_or_die(fh, ";")
            for pattern in pattern_list:
                new_mode.add_match_priority(pattern, fh)

        elif word == "DELETION":
            # This mark deletes any pattern that was inherited with the same 'name'
            fh.seek(-1, 1)
            check_or_die(fh, ";", ". Since quex version 0.33.5 this is required.")
            for pattern in pattern_list:
                new_mode.add_match_deletion(pattern, fh)
            
        else:
            error.log("Missing token '=>', '{', 'DEMOTION', or 'DELETION' after '%s'.\n" % pattern_list[0].pattern_string() + \
                      "found: '%s'. Note, that since quex version 0.33.5 it is required to add a ';'\n" % word + \
                      "to the commands DEMOTION and DELETION.", fh)

    except EndOfStreamException:
        error.error_eof("pattern action", fh, position)

def __parse_event(new_mode, fh, word):
    pos = fh.tell()

    # Allow '<<EOF>>' and '<<FAIL>>' out of respect for classical tools like 'lex'
    if   word == "<<EOF>>":                  word = "on_end_of_stream"
    elif word == "<<FAIL>>":                 word = "on_failure"
    elif word in blackboard.all_section_title_list:
        error.log("Pattern '%s' is a quex section title. Has the closing '}' of mode %s \n" % (word, new_mode.name) \
                  + "been forgotten? Else use quotes, i.e. \"%s\"." % word, fh)
    elif len(word) < 3 or word[:3] != "on_": return False

    comment = "Unknown event handler '%s'. \n" % word + \
              "Note, that any pattern starting with 'on_' is considered an event handler.\n" + \
              "use double quotes to bracket patterns that start with 'on_'."

    __general_validate(fh, new_mode, word, pos)
    error.verify_word_in_list(word, standard_incidence_db.keys() + ["keyword_list"], comment, 
                              fh)

    code         = code_fragment.parse(fh, "%s::%s event handler" % (new_mode.name, word))
    incidence_id = standard_incidence_db[word][0]
    if Lng.suspicious_RETURN_in_event_handler(incidence_id, code.get_text()):
        error.warning("Suspicious 'FLUSH' in event handler '%s'.\n" % incidence_id \
                      + "This statement will trigger 'on_after_match' handler.\n" \
                      + "May be, use plain return instead.", code.sr)

    if word == "on_n_dedent" and not token_db.support_repetition():
        error.warning("Found 'on_n_dedent', but no single token has been specified\n" \
                      "in a 'repeated_token' section.", code.sr)
    new_mode.incidence_db[word] = code

    return True

def __parse_brief(new_mode, fh):
    """ADAPTS: new_mode.pattern_action_list where new pattern action pairs 
                                            are entered.
    RETURNS: True, in case of success.
    EXITS:   in case of syntax errors.
    """
    flags = optional_flags(fh, "brief pattern action pair list", "", 
                           {"N": "pass LexemeNull to token contructor.",
                            "L": "pass Lexeme to token constructor.",
                            "i": "implicit token identifier definition."},
                            BadCombinationList=["NL"])

    skip_whitespace(fh)
    prefix = read_identifier(fh)
    skip_whitespace(fh)

    lexeme_null_f  = "N" in flags
    lexeme_f       = "L" in flags
    implicit_tid_f = "i" in flags

    check_or_die(fh, "{", "Opening bracket required after 'brief'.")
    while not check(fh, "}"):
        skip_whitespace(fh)

        pattern = regular_expression.parse(fh)
        skip_whitespace(fh)
        
        position   = fh.tell()
        identifier = read_identifier(fh)
        if not identifier: 
            error.log("Missing identifier after regular expression.", fh)

        identifier = "%s%s" % (prefix, identifier)
        
        check_or_die(fh, ";", 
                     "Semincolon required after brief token identifier '%s'." % identifier)

        if implicit_tid_f: token_id_db_enter(fh, identifier)

        code = code_fragment.get_CodeUser_for_token_sending(fh, identifier, position,
                                                            LexemeNullF = lexeme_null_f,
                                                            LexemeF     = lexeme_f)
        new_mode.add_pattern_action_pair(pattern, code, fh)

    return True

def __parse_keyword_list(new_mode, fh):
    """ADAPTS: new_mode.pattern_action_list where new pattern action pairs 
                                            are entered.
    RETURNS: True, in case of success.
    EXITS:   in case of syntax errors.
    """
    def to_identifier(PatternCarryingIdentifier, fh):
        """RETURNS: Path in 'PatternCarryingIdentifier' given as string if 
                         there is single path on single characters that comply 
                         the requirements to be part of an identifier.
                    None, else.
        """
        sm = PatternCarryingIdentifier.borrow_sm()
        if not sm: return None
        code_point_sequence = sm.get_sequence()
        if not code_point_sequence: return None

        candidate = "".join(eval("u'\U%08X'" % x) for x in code_point_sequence)

        if not is_identifier(candidate): return None
        else:                            return candidate

    def error_exit(fh, position):
        current_position = fh.tell()
        fh.seek(position)
        text = fh.read(current_position - position)
        for suspicious in ";.:,|":
            if suspicious in text:
                error.log("keywords in 'keyword_list' are must be white space separated. Found '%s'." % suspicious, fh)
        else:
            error.log("Cannot convert regular expression into identifier.", fh)


    flags = optional_flags(fh, "keyword_list", "u", 
                           {"u": "(default) make correspondent token identifiers uppercase.",
                            "l": "make correspondent token identifiers lowercase.",
                            "N": "(default) pass LexemeNull to token contructor.",
                            "L": "pass Lexeme to token constructor.",
                            "i": "implicit token identifier definition."},
                           BadCombinationList=["ul", "NL"])

    lexeme_null_f  = "N" in flags
    lexeme_f       = "L" in flags
    implicit_tid_f = "i" in flags
    lowercase_f    = "l" in flags
    uppercase_f    = "u" in flags

    skip_whitespace(fh)
    prefix = read_identifier(fh)
    skip_whitespace(fh)

    check_or_die(fh, "{", "Opening bracket required after 'keyword_list'.")
    while not check(fh, "}"):
        skip_whitespace(fh)
        position   = fh.tell()
        pattern    = regular_expression.parse(fh)
        identifier = to_identifier(pattern, fh)
        if   identifier is None: error_exit(fh, position)
        elif uppercase_f:        identifier = identifier.upper()
        elif lowercase_f:        identifier = identifier.lower()

        identifier = "%s%s" % (prefix, identifier)

        if implicit_tid_f: token_id_db_enter(fh, identifier)

        code    = code_fragment.get_CodeUser_for_token_sending(fh, identifier, position,
                                                               LexemeNullF = lexeme_null_f,
                                                               LexemeF     = lexeme_f)
        new_mode.add_pattern_action_pair(pattern, code, fh)
    return True

def __general_validate(fh, Mode, Name, pos):
    if Name == "on_indentation":
        fh.seek(pos)
        error.log("Definition of 'on_indentation' is no longer supported since version 0.51.1.\n"
                  "Please, use 'on_indent' for the event of an opening indentation, 'on_dedent'\n"
                  "for closing indentation, and 'on_nodent' for no change in indentation.\n"
                  "If you want to match 'on_indentation' as a string, use quotes.", fh) 


    def error_dedent_and_ndedent(code, A, B):
        error.log("Indentation event handler '%s' cannot be defined, because\n" % A,
                  fh, DontExitF=True)
        error.log("the alternative '%s' has already been defined." % B,
                  code.sr)

    if Name == "on_dedent" and Mode.incidence_db.has_key("on_n_dedent"):
        fh.seek(pos)
        code = Mode.incidence_db["on_n_dedent"]
        if not code.is_whitespace():
            error_dedent_and_ndedent(code, "on_dedent", "on_n_dedent")
                      
    if Name == "on_n_dedent" and Mode.incidence_db.has_key("on_dedent"):
        fh.seek(pos)
        code = Mode.incidence_db["on_dedent"]
        if not code.is_whitespace():
            error_dedent_and_ndedent(code, "on_n_dedent", "on_dedent")
                      
def _determine_derived_mode_name_db(ModePrepPrepDb):
    """RETURNS: 'derived_db'

           mode_name ---> list of all names of derived mode
    """
    derived_db = dict((name, set([name])) for name in ModePrepPrepDb)
    for name in ModePrepPrepDb:
        base_mode_list = ModePrepPrepDb[name].direct_base_mode_name_list
        for base_name in base_mode_list:
            derived_db[base_name].add(name)

    for mode_name, derived_set in derived_db.iteritems():
        worklist = set(derived_set)
        done_set = set([mode_name])
        while worklist:
            cmode_name   = worklist.pop()
            cderived_set = derived_db.get(cmode_name)
            done_set.add(cmode_name)
            if cderived_set is None: continue
            new_etsi_set = cderived_set.difference(derived_set)
            derived_set.update(new_etsi_set)
            worklist.update(x for x in new_etsi_set if x not in done_set)
        # 'derived_set' (a reference) of 'mode_name' has been updated.

    return derived_db

def _determine_base_mode_db(ModePrepPrepDb):
    """RETURNS: 'base_mode_db'

            mode_name --> list of base modes (according to sequentialization)
    """
    result = {}
    for mode_name in ModePrepPrepDb:
        base_mode_name_sequence = _determine_base_mode_db_core(mode_name, ModePrepPrepDb)
        result[mode_name] = [ModePrepPrepDb[m] for m in base_mode_name_sequence]
    return result

def _add_entry_exit_permissions_to_all_if_none_is_set(ModePrepPrepDb):
    """Entry/Exit Default Behavior:

    If no <entry: > or <exit: > tag is set, then every mode can enter every mode
    except for itself.
    """
    entry_exit_f = any(
        mode.option_db.has("entry", "exit") for mode in ModePrepPrepDb.itervalues()
    )
    if entry_exit_f: return

    for mode in ModePrepPrepDb.itervalues():
        all_but_this = [
            name for name in ModePrepPrepDb if name != mode.name 
        ]
        mode.option_db.enter("exit", all_but_this, SourceReference=-1, ModeName=mode.name)
        mode.option_db.enter("entry", all_but_this, SourceReference=-1, ModeName=mode.name)
        
    return

def _determine_base_mode_db_core(ModeName, ModePrepPrepDb):
    """Determine the sequence of base modes. The type of sequencing determines
       also the pattern precedence. The 'deep first' scheme is chosen here. For
       example a mode hierarchie of

                                   A
                                 /   \ 
                                B     C
                               / \   / \
                              D  E  F   G

       results in a sequence: (A, B, D, E, C, F, G).reverse()

       => That is the mode itself is result[-1]

       => Patterns and event handlers of 'E' have precedence over
          'C' because they are the childs of a preceding base mode.

       This function detects circular inheritance.
    """
    Node = namedtuple("Node", ("mode_name", "inheritance_path"))
    global base_name_list_db
    result   = [ ModeName ]
    done     = set()
    worklist = [ Node(ModeName, []) ]
    while worklist:
        node = worklist.pop(0)
        if node.mode_name in done: continue
        done.add(node.mode_name)

        inheritance_path = node.inheritance_path + [node.mode_name]
        
        mode = ModePrepPrepDb[node.mode_name]
        i    = result.index(node.mode_name)
        for name in reversed(mode.direct_base_mode_name_list):
            error.verify_word_in_list(name, ModePrepPrepDb.keys(),
                                      "Mode '%s' inherits mode '%s' which does not exist." \
                                      % (mode.name, name), mode.sr)
            if name in inheritance_path: 
                _error_circular_inheritance(inheritance_path, ModePrepPrepDb)
            elif name not in result:
                result.insert(i, name)
        worklist.extend(Node(name, inheritance_path) 
                        for name in mode.direct_base_mode_name_list)

    return result

def _check_inheritance_relationships(ModePrepPrepDb):
    for mode in ModePrepPrepDb.itervalues():
        mode_name_set = set(ModePrepPrepDb.iterkeys())
        for mode_name in mode.direct_base_mode_name_list:
            if mode_name not in mode_name_set:
                error.verify_word_in_list(mode_name, mode_name_set,
                          "mode '%s' inherits from a mode '%s'\nbut no such mode exists." % \
                          (mode.name, mode_name), mode.sr)
            if ModePrepPrepDb[mode_name].option_db.value("inheritable") == "no":
                error.log("mode '%s' inherits mode '%s' which is not inheritable." % \
                          (mode.name, mode_name), mode.sr)

def _error_circular_inheritance(InheritancePath, ModePrepPrepDb):
    def sr(ModeName): return ModePrepPrepDb[ModeName].sr
    name0     = InheritancePath[-1]
    msg       = "circular inheritance detected:\n"
    msg      += "mode '%s'\n" % name0
    prev_name = name0
    error.log(msg, sr(name0), DontExitF=True)
    for name in InheritancePath[:-1]:
        error.log("   inherits mode '%s'\n" % name, sr(prev_name), DontExitF=True)
        prev_name = name
    error.log("   inherits mode '%s'\n" % name0, sr(prev_name))

