import unittest
from tech_timing import spawn_times,super_pause,dynamic_damage,coordinate,fall_time

class Timing(unittest.TestCase):
    def test_clones(self):
        rule={'trigger1':'timemod = 5,0 && time = [30,79]'}
        self.assertEqual(spawn_times(rule,80,lambda *_:None,[]), list(range(30,80,5)))
        self.assertEqual(coordinate('-30+time*2',35),(40,0))
        self.assertEqual(coordinate('-120-random%20',35),(-120,-20))

    def test_arrow(self):
        rule={'trigger1':'timemod = 8,0','triggerall':'time = [85,305]'}
        self.assertEqual(spawn_times(rule,365,lambda *_:None,[]),list(range(88,305,8)))
        self.assertEqual(fall_time({'trigger1':'pos y > -60'},-240,40000),19)
        self.assertEqual(fall_time({'trigger1':'pos y >= -60'},-240,40000),18)
        rule['triggerall']='numhelper(600) = 0'
        self.assertEqual(spawn_times(rule,365,lambda *_:None,[]),[])

    def test_pause(self):
        self.assertEqual(super_pause([dict(type='superpause',time='30',movetime='30',
                                           trigger1='time = 0',darken='0')]),(30,30,1,0))
        self.assertEqual(dynamic_damage('12+(random%3),6'),(12,6,3))
        self.assertEqual(dynamic_damage('var(1)+random%2'),(0,0,0))

    def test_literal_alternatives(self):
        from techniques import time
        def ticks(s):
            return spawn_times({'trigger1':s},40,time,[((0,0),0,0,5)]*8)
        self.assertEqual(ticks('time = 30 || time = 35 || time = 40'),[30,35,40])
        self.assertEqual(ticks('animelem = 2 || time = 5 || time = 80'),[5])
        self.assertEqual(ticks('movehit || time = 3'),[])
        self.assertEqual(ticks('time%2=0 && animelemtime(4)>=0 && animelemtime(7)<0'),list(range(16,30,2)))
