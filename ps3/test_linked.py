import unittest
from linked import lead_in


class Startup(unittest.TestCase):
    def setUp(self):
        frame=((20,0),0,0,4,False,[],[])
        self.clips={20:[frame,frame]}
        self.state='type=s\nanim=20\n[state 0]\ntype=changestate\nvalue=1501\ntrigger1='

    def test_partial_and_held_frames(self):
        for t,expected in ((6,[4,2]),(9,[4,5])):
            dest,start=lead_in(self.state+f'time = {t}',self.clips)
            self.assertEqual(dest,1501)
            self.assertEqual([f[3] for f in start],expected)
        self.assertEqual(self.clips[20][1][3],4)

    def test_conditional_transition(self):
        self.assertIsNone(lead_in(self.state+'time = 4\ntriggerall = ctrl',self.clips))
        self.assertIsNone(lead_in(self.state+'movehit',self.clips))

    def test_anim_end(self):
        self.assertEqual(lead_in(self.state+'animtime=0',self.clips),(1501,self.clips[20]))
