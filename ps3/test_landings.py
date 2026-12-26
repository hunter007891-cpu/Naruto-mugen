import unittest
from capture_states import jump_clip, jump_ops, landing
from techniques import time


class Landing(unittest.TestCase):
    def test_animated_launch_needs_ground_reset(self):
        root = [{'type':'velset','trigger1':'animelem = 2','y':'-8'},
                {'type':'changestate','trigger1':'time > 40 && pos y >= -20','value':'1401'}]
        dest = {'1401':[{'type':'posset','trigger1':'time = 0','y':'0'}]}
        clip = [(0,0,0,30), (0,0,0,5)]
        self.assertEqual(landing(root,dest,list,time,clip),(41,-20,1401,30,'-8'))
        dest['1401'][0]['y']='-1'
        self.assertIsNone(landing(root,dest,list,time,clip))
        self.assertIsNone(landing(root,{},list,time,clip))

    def test_hold_elements(self):
        clip = [(j,0,0,t) for j,t in enumerate((3,5,10,5))]
        controls = [dict(type='changeanim',value='3000',elem=str(j+1),trigger1='time = '+t)
                    for j,t in enumerate(('0','[3,30]','[31,48]','49'))]
        timed = jump_clip(controls,3000,clip)
        self.assertEqual([f[3] for f in timed],[3,28,18,5])
        self.assertEqual([f[0] for f in timed],[0,1,2,3])
        self.assertEqual(jump_clip(controls,3001,clip),clip)

    def test_distance_and_power(self):
        controls = [dict(type='velset',trigger1='time = 31',x='ifelse(p2bodydist x < 100,1.5,3)'),
                    dict(type='velset',trigger1='time >= 50',y='25'),
                    dict(type='playerpush',trigger1='time >= 50',value='0')]
        def ops():
            return list(jump_ops(controls,[],time,120,0,{'poweradd':'-2000'},2500))
        self.assertEqual(ops(),[(22,31,1,1500,3000,399),(23,50,70,25,0,0),
                                (24,50,70,0,0,0),(25,0,1,500,0,0)])
        controls[0]['x']='ifelse(p2bodydist x <= 60,2,10)'
        self.assertEqual(ops()[0],(22,31,1,2000,10000,240))
