import unittest
from course_gate_demo import move, signal


class GateTests(unittest.TestCase):
    def test_timer(self):
        self.assertEqual([signal(t) for t in (119, 120, 164, 165, 224, 225, 240)],
                         ["SAFE", "WARNING", "WARNING", "LIVE", "LIVE", "SAFE", "SAFE"])

    def test_edges(self):
        self.assertEqual(move(252, 0, "LIVE"), 252)
        self.assertEqual(move(316, 0, "LIVE"), 316)
        self.assertEqual(move(252, 1, "LIVE"), 40)
        self.assertEqual(move(316, -1, "LIVE"), 40)

    def test_crossing(self):
        x = 252
        for t in range(120, 165):
            x = move(x, 1, signal(t))
        self.assertGreater(x, 316)
        self.assertEqual(move(0, -1, "SAFE"), 0)
        self.assertEqual(move(568, 1, "SAFE"), 568)


if __name__ == "__main__":
    unittest.main()
