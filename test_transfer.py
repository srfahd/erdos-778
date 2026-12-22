"""Small regression and corruption checks for transfer.py."""
import unittest
from transfer import edge, verify, openings


class TransferTests(unittest.TestCase):
    def setUp(self):
        # K7 -> P5 with first red 01, blue 02, special 12.
        self.moves = [(edge(0, 1), 1), (edge(0, 2), -1)]
        self.rows = [(edge(0, i), edge(2, i)) for i in range(3, 7)]

    def check_root(self, pairs, mark=1):
        return verify(7, 5, self.moves, pairs, [(1, 2)], [(0, 2)], mark)

    def test_counts(self):
        for n in (9, 11, 12, 13, 14, 15):
            count = sum(1 for _ in openings(n, n - 4))
            self.assertEqual(count, n * (n - 1) // 2 *
                             (1 + (n - 2) * (n - 3) // 2))

    def test_correct(self):
        self.assertEqual(self.check_root(self.rows)[:3],
                         (5, True, (2, 0, 0, 0, 0)))

    def test_missing_and_repeated(self):
        with self.assertRaisesRegex(ValueError, "fresh clique"):
            self.check_root(self.rows[:-1])
        with self.assertRaises(KeyError):
            self.check_root(self.rows * 2)

    def test_mark(self):
        with self.assertRaisesRegex(ValueError, "bonus exceeded"):
            self.check_root(self.rows, 4)

    def test_orientation(self):
        (a, b), (c, d) = self.rows[:2]
        with self.assertRaisesRegex(ValueError, "bonus exceeded"):
            self.check_root([(a, d), (c, b)] + self.rows[2:])

    def test_turn(self):
        self.moves.pop()
        with self.assertRaisesRegex(ValueError, "wrong turn"):
            self.check_root(self.rows)

    def test_exterior(self):
        self.moves = [((0, 2), 1), ((0, 1), -1)]
        with self.assertRaisesRegex(ValueError, "positive exterior sum"):
            self.check_root(self.rows)


if __name__ == "__main__":
    unittest.main()
