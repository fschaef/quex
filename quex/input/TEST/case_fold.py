# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
# vim:fileencoding=utf8 
"""This implements the basic algorithm for caseless matching
   as described in Unicode Standard Annex #21, Section 1.3.
"""
#! /usr/bin/env python
import sys
import os

sys.path.append(os.environ["QUEX_PATH"])

import quex.engine.codec_db.unicode.case_fold_parser as parser


if "--hwut-info" in sys.argv:
    print("Case Folding based on Unicode Database;")
    print("CHOICES: s_simple, m_multi, sm, s_simple_turkish, m_multi_turkish, smt;")
    sys.exit()

choice = sys.argv[1]

flags = { 
            "s_simple":         "s",
            "m_multi":          "m",
            "sm":               "sm",
            "s_simple_turkish": "st",
            "m_multi_turkish":  "mt",
            "smt":              "smt",
        }[choice]

def pump(LetterList):
    txt = []
    LetterList.sort()
    last_i = len(LetterList) - 1
    for i, x in enumerate(LetterList):
        if len(x) > 1: txt.append("[")
        last_k = len(x) - 1
        for k, xe in enumerate(x):
            txt.append("%s (%04X)" % (chr(xe), xe))
            if k != last_k: txt.append(", ")
        if txt and i == last_i and txt[-1] == ", ": txt = txt[:-1]
        if len(x) > 1: txt.append("]")
        if i != last_i: txt.append(", ")

    if txt and txt[-1] == ", ": txt = txt[:-1]
    return "".join(txt)

print("---------------------------------------------")

for letter in ["A", "I", "İ", "J", "K", "S", "Ċ", "Ø", "É", "Ω", "Π"]:
    code = ord(letter)
    # result = letter + u" --> " + pump(parser.get_fold_set(code, flags)) + u"\n"
    print(letter, " --> ", pump(parser.get_fold_set(code, flags)))

for letter in ["a", "ı", "i", "j", "k", "s", "ċ", "ø", "é", "ω", "π"]:
    code = ord(letter)
    print(letter, " --> ", pump(parser.get_fold_set(code, flags)))

print("---------------------------------------------")
letter_list = [ 
                "a",
                "ß", # LATIN SMALL LETTER SHARP S
                "ΐ", # GREEK SMALL LETTER IOTA WITH DIALYTIKA AND TONOS
                "ŉ", # LATIN SMALL LETTER N PRECEDED BY APOSTROPHE
                "İ", # LATIN CAPITAL LETTER I WITH DOT ABOVE
                "ﬀ", # LATIN SMALL LIGATURE FF
                "ﬃ", # LATIN SMALL LIGATURE FFI
                "ﬗ",  # ARMENIAN SMALL LIGATURE MEN XEH
                ]
for letter in letter_list:
    code = ord(letter)
    print(letter, " --> ", pump(parser.get_fold_set(code, flags)))
