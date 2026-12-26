import unittest
from helper_timing import air_cancel, fade, prepare, wait_for_helpers
from techniques import controls, fields, time


class TimedHelpers(unittest.TestCase):
    def setUp(self):
        self.root=[dict(type='helper',trigger1='time=30 || time=95 || time=160',stateno='3250'),
                   dict(type='changestate',triggerall='time > 30',trigger1='numhelper(3250) = 0',value='0')]
        self.states={
            '3250':'anim = 3260\n[state 0]\ntype = changestate\ntrigger1 = animtime = 0\nvalue = 3251\n',
            '3251':'anim = 3261\n[state 0]\ntype = destroyself\ntrigger1 = animtime = 0\n'}
        self.clips={3260:[(0,0,0,120)],3261:[(0,0,0,22)]}

    def ticks(self):
        return wait_for_helpers(self.root,35,[],self.states,self.clips,controls,fields,time)

    def test_overlapping(self):
        self.assertEqual(self.ticks(),302)
        self.root[0]['trigger1']='time=30 || time=180'
        self.assertEqual(self.ticks(),172)

    def test_cycle(self):
        self.states['3251']=self.states['3250']
        with self.assertRaises(ValueError):
            self.ticks()

    def test_shrink(self):
        h={'type':'angledraw','scale':'1,1-((time-100)/50.0)'}
        self.assertEqual(fade([h]),(100,50))
        h['scale']='1,1-((time-100)/0.0)'
        self.assertIsNone(fade([h]))

    def test_costume(self):
        s='anim = 230+var(11)\n'
        self.assertEqual(prepare(s),s)
        declared='type=varset\ntrigger1=var(2)=0\nv=11\nvalue=0\n'
        self.assertIn('anim = 230\n',prepare(s+declared))

    def test_cancel(self):
        c=dict(type='changestate',triggerall='movehit && time=14',
               trigger1='ailevel=0 && command="b"',value='620')
        body='type=a\n[state 0]\ntype=velset\ntrigger1=movecontact = 1\nx=-2\ny=-4'
        self.assertEqual(air_cancel([c],{'620':body},controls,fields),(14,1,620,-2,-4))
        c['triggerall']='moveguarded && time=14'
        self.assertIsNone(air_cancel([c],{'620':body},controls,fields))
