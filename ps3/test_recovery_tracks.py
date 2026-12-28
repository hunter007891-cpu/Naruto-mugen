"""Checks for state precedence and safe import without distributing a fighter."""
import unittest
from recovery_tracks import plan

CMD = '[command]\nname = "recovery"\ncommand = x+y\ntime = 1\n'
COMMON = """
[statedef 5050]
[state 5050]
type = changestate
triggerall = canrecover
trigger1 = command = "recovery"
value = 5210
[statedef 5201]
anim = 5200
[statedef 5210]
anim = 5210
[state 5210]
type = velmul
trigger1 = time = 4
x = const(velocity.air.gethit.airrecover.mul.x)
[state 5210]
type = nothitby
"""
class RecoveryTest(unittest.TestCase):
    def test_local_priority(self):
        local=COMMON[COMMON.index('[statedef 5210]'):].replace(
            'const(velocity.air.gethit.airrecover.mul.x)', '.8')
        self.assertEqual(plan('test',0,CMD,local,COMMON,''),(8,'literal',(5200,5210)))
        self.assertEqual(plan('test',0,CMD,'',COMMON,''),(8,'const',(5200,5210)))

    def test_no_default_over_custom(self):
        with self.assertRaises(ValueError):
            plan('test',0,CMD,'',COMMON,'[velocity]\nair.gethit.airrecover.mul = .1, .3')

    def test_redirect_preempts_common(self):
        local='[statedef 5050]\n[state 0]\ntype = changestate\ntrigger1 = 1\nvalue = 170\n'
        self.assertEqual(plan('test',0,CMD,local,COMMON,''),(0,'redirect170',()))

    def test_form_requires_local_anim(self):
        common=COMMON.replace('anim = 5210','[state 0]\ntype = changeanim\ntrigger1 = time = 0\nvalue = 5210+(var(7)*10000)')
        self.assertEqual(plan('test',138,CMD,'',common,'')[2],(5200,15210))
        self.assertEqual(plan('test',110,CMD,'',common,'')[2],(5200,5210))
        with self.assertRaises(ValueError):
            plan('test',138,CMD,'',common.replace('10000','20000'),'')
