import unittest
import bound_helpers as bh

class BoundHelpers(unittest.TestCase):
    def test_parent_form(self):
        body='pos=ifelse(parent,var(2) = 1,77,70),-48 scale=ifelse(parent,var(2)=1,.1,.07)'
        self.assertEqual(bh.resolve_form(body,False),'pos=70,-48 scale=.07')
        self.assertEqual(bh.resolve_form(body,True),'pos=77,-48 scale=.1')
        other='ifelse(parent,var(3)=1,77,70)'
        self.assertEqual(bh.resolve_form(other,False),other)

    def test_timing(self):
        xy='ifelse(parent,time >= 59,-6,0),ifelse(parent,time >= 59,-8,0)'
        hit={'trigger1':'time%3 = 0','trigger2':'time = 0',
             'pausetime':'6,ifelse(parent,time >= 59,4,10)',
             'ground.velocity':xy,'air.velocity':xy,'fall.recover':'0',
             'fall':'ifelse(parent,time >= 59,1,0)'}
        self.assertEqual(bh.pulse(hit),(3,59,-6,-8,4,10))
        self.assertIsNone(bh.pulse(dict(hit,fall='ifelse(parent,time >= 60,1,0)')))
        self.assertIsNone(bh.pulse(dict(hit,triggerall='time<50')))

    def test_miss(self):
        c={'type':'changestate','trigger2':'helper(1050),movecontact = 0 && time >= 35'}
        self.assertEqual(bh.early_exit(c),(1050,35))
        self.assertIsNone(bh.early_exit(dict(c,triggerall='movehit')))

    def test_spin(self):
        c={'type':'angledraw','trigger1':'1','value':'-1-(time*45)','scale':'.07,.07'}
        trans={'type':'trans','trigger1':'1','trans':'add'}
        self.assertEqual(bh.spin([c,trans]),(.07,-1,-45))
        self.assertIsNone(bh.spin([dict(c,scale='.1,.07'),trans]))
