# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
#
# The file 'command_line_options.py' in $QUEX_PATH/doc generates documentation
# for the command line options. This file double-checks whether the content
# of the generated files is consistent with the current setup.
#
# (C) Frank-Rene Schaefer
#______________________________________________________________________________
import os
import sys
sys.path.insert(0, os.environ["QUEX_PATH"])
import re

from quex.input.regular_expression.engine import CommandDB
import fnmatch

if "--hwut-info" in sys.argv:
    print("Regular expression commands;")
    print("SAME;")
    sys.exit()

re_dir     = os.environ["QUEX_PATH"] + "/doc/source/03-regular-expressions"
command_re = re.compile(r"\.\. describe:: \\\\([_a-zA-Z\-0-9]+)", re.UNICODE) 
file_list  = [
    "%s/%s" % (root, file)
    for root, dir_list, file_list in os.walk(re_dir)
    for file in fnmatch.filter(file_list, "*.rst")
]

def extract_commands():
    for file_name in file_list:
        txt = open(file_name, "r").read()
        name_list = set(command_re.findall(txt))
        for name in name_list:
            yield name, os.path.basename(file_name)

check_command_db = dict((key, False) for key in CommandDB)
documented_command_set = set(extract_commands())

print()
print("--( All documented commands real? )----------------------------------------")
print()
for command, file_name in sorted(documented_command_set):
    if command not in check_command_db:
        print("File: '%s' contains '%s' which is not in CommandDB." % (file_name, command))
    else:
        check_command_db[command] = True

undocument_command_list = [
    name for name, present_f in check_command_db.items() if not present_f
]

print()
print("--( All commands documented? )--------------------------------------------")
print()
for command in undocument_command_list:
    print("Command '%s' is not mentioned in documentation." % command)

    
