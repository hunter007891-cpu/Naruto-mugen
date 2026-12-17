import unittest
from contact_rules import links
from motion import hit_values


class Rules(unittest.TestCase):
    def compile(self, *rules):
        body = ''.join(f'[State 200, end]\ntype = ChangeState\nvalue = {target}\n{expr}\n'
                       for target,expr in rules)
        return links(200,{'200':body,'210':'','310':'','410':''},[200,210,310,410])

    def test_separate_groups(self):
        self.assertEqual(self.compile((210,'''Triggerall = movecontact
trigger1 = ailevel = 0 && command = "a"
trigger2 = ailevel > 0 && command = "b"'''),
            (310,'triggerall = movehit\ntrigger1 = command = "b"'),
            (410,'trigger1 = command = "c" && moveguarded')), [514,3,1024])

    def test_no_guess(self):
        for expr in ['trigger1=movehit\ntrigger2=command="a"',
                     'trigger1=movehit && command="a"\ntrigger1=time=3',
                     'triggerall=var(2)=1\ntrigger1=movecontact && command="a"',
                     'trigger1=movehit && command="a" || command="b"',
                     'trigger1=!movecontact && command="a"']:
            self.assertEqual(self.compile((210,expr)),[0]*3)
        self.assertEqual(hit_values('[state 0]\ntype=hitdef\ndamage=var(3)',1)[0],0)

    def test_priority(self):
        self.assertEqual(self.compile((210,'trigger1=movehit && command="a"'),
                                      (310,'trigger1=movecontact && command="a"')),[770,0,0])
