# Project Quex (http://quex.sourceforge.net); License: MIT;
# (C) 2005-2020 Frank-Rene Schaefer; 
#_______________________________________________________________________________
#! /usr/bin/env python
import sys
import os
sys.path.insert(0, os.environ["QUEX_PATH"])

from quex.engine.misc.tree_walker import TreeWalker, TreeIterator

if "--hwut-info" in sys.argv:
    print("Tree Walker;")
    print("CHOICES: walker, iterator;")
    sys.exit()

# Example: Some tree about regions in the world and beyond. 
class Some:
    def __init__(self, Name):
        self.name   = Name
        self.places = None

a = [Some("World"), Some("Mars") ]
a[0].places = [ Some("Asia"), Some("Europe"), Some("Afrika") ]
a[0].places[0].places = [ Some("China"), Some("Japan"), Some("Thailand") ]
a[0].places[1].places = [ Some("France"), Some("Germany"), Some("Poland"), Some("Italy") ]
a[0].places[1].places[1].places = [ Some("Schwaben"), Some("Baden") ]
a[0].places[1].places[1].places[0].places = [ Some("Stuttgart"), Some("Ulm") ]
a[0].places[1].places[1].places[1].places = [ Some("Karlsruhe"), Some("Rastadt") ]
a[0].places[2].places = [ Some("Morocco"), Some("Egypt"), Some("Nigeria"), Some("Kongo") ]
a[1].places = [ Some("A") ]
a[1].places[0].places = [ Some("AB") ]
a[1].places[0].places[0].places = [ Some("ABC") ]

if "walker" in sys.argv:
    class TestWalker(TreeWalker):
        def __init__(self):  
            self.path = []
            ## self.depth = 0
            TreeWalker.__init__(self)

        def on_enter(self, node):  
            ## self.depth += 1
            print("    " * self.depth + " + " + node.name)
            self.path.append(node.name)
            if node.places is None: return []
            # print repr(self.path)[1:-1]
            return node.places

        def on_finished(self, node):   
            print("    " * self.depth + " - " + node.name)
            ## self.depth -= 1
            self.path.pop()

    TestWalker().do(a)

else:
    class TestWalker(TreeIterator):
        def __init__(self):  
            self.path = []
            TreeWalker.__init__(self)

        def on_enter(self, node):  
            ## self.depth += 1
            self.path.append(node.name)
            if node.places is None: return [],          [ self.path ]
            else:                   return node.places, []

        def on_finished(self, node):   
            self.path.pop()

    for path in TestWalker().do(a):
        print(".".join(path))
