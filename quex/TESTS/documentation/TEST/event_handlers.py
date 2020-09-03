# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
#
# Make sure, that all available event handlers are described in the according
# documentation file.
#
# existing: is there an event handler in the text, that is actually no longer
#           in existence.
#
# mentioned: is every event handler described, which exists in the code.
#
# error-flags: check on reported error flags upon event occurrence
#
# (C) Frank-Rene Schaefer
#______________________________________________________________________________
import os
import sys
sys.path.insert(0, os.environ["QUEX_PATH"])
import re
import fnmatch

from quex.blackboard                      import standard_incidence_db, standard_incidence_db_get_event_handler
from quex.output.languages.cpp.dictionary import Language
                            

if "--hwut-info" in sys.argv:
    print("Completeness of Event Handler description;")
    print("CHOICES: existing, mentioned, error-flags;")
    print("HAPPY: [0-9]+;")
    sys.exit()


doc_file_name   = "%s/doc/source/04-modes/02-event-handlers.rst" % os.environ["QUEX_PATH"] 

ok_f = True
count = 0
if "existing" in sys.argv:
    
    file_list = [
        "%s/%s" % (root, file)
        for root, dir_list, file_list in os.walk(os.environ["QUEX_PATH"] + "/doc/source")
        for file in fnmatch.filter(file_list, "*.rst")
    ]
    exception_db = {
        "byte-loaders.rst": ["on_tell", "on_seek", "on_before_load", "on_after_load"],
    }

    print("(*) Handlers referred in documentation which are not in 'standard_incidence_db'")
    print("    (no output is good output)")
    print()
    mexpr = re.compile(r"\b(on_[_a-z0-9]+)\b")
    for file_name in file_list:
        if "input-stream" in file_name and "intro.rst" in file_name: continue
        txt          = open(file_name, "r").read()
        handler_list = set(mexpr.findall(txt))
        for name in handler_list:
            count += 1
            if   name == "on_event": 
                continue
            elif name in standard_incidence_db: 
                continue
            for candidate, exceptions in exception_db.items():
                if file_name.endswith(candidate): break
            else:
                ok_f = False
                print("%s: '%s' not a valid handler." % (file_name, name))
    if not ok_f:
        print("valid: handlers: ", sorted(standard_incidence_db.keys()))
    print()

elif "mentioned" in sys.argv:
    mexpr            = re.compile(r"^[\t ]*``(on_[_a-z]+)``[ \t]*$", re.MULTILINE)
    txt              = open(doc_file_name, "r").read()
    description_list = set(mexpr.findall(txt))

    def is_described(Name):
        return any(Name in line for line in description_list)

    verdict_db = { True: " [DESCRIBED]", False: ["[--MISSING--]"] }
    print("(*) All handlers from 'standard_incidence_db':")
    print()
    for event_handler_name in sorted(standard_incidence_db):
        verdict_f = is_described(event_handler_name)
        print("%s %s" % (verdict_db[verdict_f], event_handler_name))
        ok_f &= verdict_f
        count += 1
        
    assert ok_f
    print()

elif "error-flags" in sys.argv:
    def get_docDb(txt):
        doc_db = {}
        lineIt = iter(txt.splitlines())
        for line in lineIt:
            if "Event handlers and implicitly set error codes" in line: break
        else:
            return {}
        for line in lineIt:
            if "=======" in line:  break
        else:
            return {}

        for line in lineIt:
            if "=======" in line:  break
        else:
            return {}

        for line in lineIt:
            if not line: continue
            if "=======" in line:  break
            fields = line.replace("``", "").strip().split()
            if len(fields) < 2: continue
            doc_db[fields[0]] = fields[1]

        return doc_db

    doc_db = get_docDb(open(doc_file_name, "r").read())
    if not doc_db:
        print("#No event-handler error-code table found in")
        print("# file '%s'" % doc_file_name)
        assert False

    print("(*) All documented errors are in database")
    db = { True: "  [OK]", False: "[FAIL]" }
    lang = Language()
    for handler, error_code in sorted(doc_db.items()):
        verdict_f = (error_code in list(lang.error_code_db.values()))
        if not verdict_f: ok_f = False
        print("    %s '%s'" % (db[verdict_f], handler))
        count += 1

    print()
    print("(*) All errors in database are documented")
    verdict1_db = { True: "[PRESENT]", False: "[MISSING]" }
    verdict2_db = { True: "[CORRECT]", False: "[BAD]    " }
    for incidence_id, error_code in sorted(lang.error_code_db.items()):
        handler_name = standard_incidence_db_get_event_handler(incidence_id)
        verdict_f = handler_name in doc_db
        if not verdict_f: ok_f = False
        verdict1  = verdict1_db[verdict_f]

        verdict_f = lang.error_code_db[incidence_id] == doc_db[handler_name]
        if not verdict_f: ok_f = False
        verdict2  = verdict2_db[verdict_f]

        print("      %s %s '%s' %s %s" % (verdict1, verdict2, incidence_id, handler_name, doc_db[handler_name]))
        count += 1
else:
    assert False
        
print("<terminated %i ok: %s>" % (count, ok_f))

