import json
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch
from MRS4_Tulosnaytto_V1_2 import Game, Scoreboard

def play(game, lines):
    return sum(bool(game.feed(line)) for line in lines)

class ScoreTests(unittest.TestCase):
    def test_normal_wrong_input_and_authoritative_score(self):
        g = Game()
        self.assertEqual(play(g, ['MRS-4 SYSTEM READY','MODE: 1','GAME STARTED',
                                  '0 : 1','OIKEIN','1 : 0','OIKEIN','VAARIN',
                                  'IRQ: 4','SCORE: 3','GAME OVER','GAME OVER']),1)
        self.assertEqual((g.score,g.best,g.phase,g.active),(3,3,'GAME OVER',False))
    def test_timeout(self):
        g=Game()
        self.assertEqual(play(g,['GAME STARTED','0 : 1','OIKEIN','TIMEOUT','SCORE: 1','GAME OVER']),1)
        self.assertEqual(g.phase,'GAME OVER / TIMEOUT')
    def test_maximum(self):
        g=Game()
        self.assertEqual(play(g,['GAME STARTED']+['OIKEIN']*100+['SCORE: 100','GAME OVER','MAX SCORE']),1)
        self.assertEqual((g.score,g.phase),(100,'MAX SCORE'))
    def test_speed_generated_not_score(self):
        g=Game()
        play(g,['GAME STARTED']+[f'{i} : 2' for i in range(10)])
        self.assertEqual((g.level,g.score),(2,0))
        play(g,['99 : 1','TIMEOUT'])
        self.assertEqual(g.level,10)
    def test_unobserved_game_and_modes(self):
        g=Game()
        self.assertEqual(play(g,['SCORE: 8','GAME OVER','MODE: 3','SHOW: 3','MODE: 1']),0)
        self.assertEqual((g.score,g.mode,g.active),(0,1,False))
    def test_new_start_resets_score_and_preserves_best(self):
        g=Game(best=8)
        play(g,['GAME STARTED','OIKEIN','GAME STARTED'])
        self.assertEqual((g.score,g.best,g.active),(0,8,True))
    def test_persistence(self):
        with tempfile.TemporaryDirectory() as d:
            p=Path(d)/'scores.json'
            b=Scoreboard(p)
            b.add('Marko',7)
            b.add('Test',42)
            b.add('zero',0)
            self.assertEqual([r['score'] for r in Scoreboard(p).rows],[42,7])
    def test_corrupt_storage_is_not_overwritten(self):
        with tempfile.TemporaryDirectory() as d:
            p=Path(d)/'scores.json'
            p.write_text('broken')
            b=Scoreboard(p)
            with self.assertRaises(OSError):
                b.add('Marko',7)
            self.assertEqual(p.read_text(),'broken')
            self.assertEqual(b.rows,[])
    def test_save_failure_does_not_change_rows(self):
        with tempfile.TemporaryDirectory() as d:
            p=Path(d)/'scores.json'
            b=Scoreboard(p)
            b.add('Marko',7)
            with patch.object(Path,'replace',side_effect=OSError('denied')):
                with self.assertRaises(OSError):
                    b.add('Test',42)
            self.assertEqual([r['score'] for r in b.rows],[7])

if __name__ == '__main__':
    unittest.main()
