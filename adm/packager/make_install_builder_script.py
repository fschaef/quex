# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])
from   quex.engine.misc.string_handling import blue_print

DistributionDir = sys.argv[1]
Version         = sys.argv[2]

print("open: %s" % "/adm/packager/install-builder-template.xml")

template_str = open(os.environ["QUEX_PATH"] + "/adm/packager/install-builder-template.xml").read()

print("template: %s lines" % len(template_str.splitlines()))

result = blue_print(template_str,
                    [["$$VERSION$$",               Version ],
                     ["$$QUEX_PATH$$",             os.environ["QUEX_PATH"]],
                     ["$$DISTRIBUTION_ROOT_DIR$$", DistributionDir],
                    ])

print("Writing adapted template.")
open("install-builder.xml", "w").write(result)
print("DIR: %s CONTAINS: %s" % (os.getcwd(), "install-builder.xml"))

