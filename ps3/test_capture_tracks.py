import unittest
import branch_tracks as bt


class CaptureTracks(unittest.TestCase):
    def test_matching_remove(self):
        effect = dict(id='1450', removetime='-1', trigger1='time = 0')
        remove = dict(type='removeexplod', id='1450', trigger1='time = 195')
        self.assertEqual(bt.effect_loop(effect, [remove], 0, 49), 195)
        self.assertEqual(bt.effect_loop(effect, [remove], 30, 49), 165)
        for other in (dict(id='3'), dict(triggerall='var(2)'), dict(trigger1='time=1000')):
            self.assertEqual(bt.effect_loop(effect, [dict(remove, **other)], 0, 49), 0)
        self.assertEqual(bt.effect_loop(dict(effect, removetime='-2'), [remove], 0, 49), 0)

    def test_target_drain(self):
        body = '''[state 0, meter]
type = poweradd
triggerall = time > 0
triggerall = time <= 190
trigger1 = time%2 = 0
value = -11'''
        self.assertEqual(bt.victim_life(body), [])
        self.assertEqual(bt.victim_life(body, 'poweradd'), [(bt.VICTIM_POWER, 2, 189, 11, 1, 2)])
        for condition in ('triggerall = var(1)', 'trigger2 = time = 0'):
            self.assertEqual(bt.victim_life(body + '\n' + condition, 'poweradd'), [])
