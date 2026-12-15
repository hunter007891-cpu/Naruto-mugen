import unittest
from hud import sounds


class CharacterSounds(unittest.TestCase):
    def test_controller_scope_and_banks(self):
        state = """
[state 200]
type = varset
value = s5,1
[state 200]
type = playsnd
value = s6,10
[state 200]
type = hitdef
hitsound = s1,5
guardsound = f4,1
"""
        bank = {(5,1):b'wrong',(6,10):b'move',(1,5):b'hit'}
        self.assertEqual(sounds(state,bank,{(4,1):b'guard'}),[b'move',b'hit',b'guard'])

    def test_explicit_silence_and_missing_entry(self):
        self.assertEqual(sounds('hitsound = -1\nguardsound = s4,1',{},{}),[None,b'',None])
