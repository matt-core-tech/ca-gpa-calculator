import unittest


class CACalculatorLogic:
    """Python specification model mirroring the C++ implementation in main.cpp."""

    @staticmethod
    def calculate_ca_with_midsem(a1, midsem, team_a, team_p):
        return (a1 * 0.10) + (midsem * 0.30) + (team_a * 0.05) + (team_p * 0.05)

    @staticmethod
    def calculate_ca_without_midsem(a1, a2, a3, disc):
        return (a1 * 0.10) + (a2 * 0.10) + (a3 * 0.10) + (disc * 0.05)

    @staticmethod
    def calculate_final_score(has_midsem, ca_score, final_exam):
        if has_midsem:
            return ca_score + (final_exam * 0.50)
        else:
            return ca_score + (final_exam * 0.65)

    @staticmethod
    def map_score_to_gpa(score):
        if score >= 85.0:
            return 4.33
        elif score >= 80.0:
            return 4.00
        elif score >= 75.0:
            return 3.67
        elif score >= 70.0:
            return 3.33
        elif score >= 65.0:
            return 3.00
        elif score >= 60.0:
            return 2.67
        elif score >= 55.0:
            return 2.33
        elif score >= 50.0:
            return 2.00
        else:
            return 0.00


class TestCACalculatorLogic(unittest.TestCase):

    def test_ca_with_midsem_maximum(self):
        """100% on all assessments yields maximum 50.0 CA marks."""
        ca = CACalculatorLogic.calculate_ca_with_midsem(100, 100, 100, 100)
        self.assertAlmostEqual(ca, 50.0, places=4)

    def test_ca_with_midsem_proportions(self):
        """Verify weights: A1 (10%), Midsem (30%), TeamA (5%), TeamP (5%)."""
        ca = CACalculatorLogic.calculate_ca_with_midsem(80, 70, 90, 85)
        # 8 + 21 + 4.5 + 4.25 = 37.75
        self.assertAlmostEqual(ca, 37.75, places=4)

    def test_ca_without_midsem_maximum(self):
        """100% on all assessments yields maximum 35.0 CA marks."""
        ca = CACalculatorLogic.calculate_ca_without_midsem(100, 100, 100, 100)
        self.assertAlmostEqual(ca, 35.0, places=4)

    def test_ca_without_midsem_proportions(self):
        """Verify weights: A1 (10%), A2 (10%), A3 (10%), Discussion (5%)."""
        ca = CACalculatorLogic.calculate_ca_without_midsem(80, 80, 80, 80)
        # 8 + 8 + 8 + 4 = 28.0
        self.assertAlmostEqual(ca, 28.0, places=4)

    def test_final_score_with_midsem_maximum(self):
        """50 CA + (100 * 0.5 Exam) yields exactly 100% final score."""
        ca = CACalculatorLogic.calculate_ca_with_midsem(100, 100, 100, 100)
        final = CACalculatorLogic.calculate_final_score(True, ca, 100)
        self.assertAlmostEqual(final, 100.0, places=4)

    def test_final_score_without_midsem_maximum(self):
        """35 CA + (100 * 0.65 Exam) yields exactly 100% final score."""
        ca = CACalculatorLogic.calculate_ca_without_midsem(100, 100, 100, 100)
        final = CACalculatorLogic.calculate_final_score(False, ca, 100)
        self.assertAlmostEqual(final, 100.0, places=4)

    def test_both_tracks_enable_top_gpa(self):
        """Ensure both tracks can achieve GPA 4.33 after resolving double-weighting bug."""
        ca1 = CACalculatorLogic.calculate_ca_with_midsem(90, 90, 90, 90)  # 45
        final1 = CACalculatorLogic.calculate_final_score(True, ca1, 90)     # 45 + 45 = 90
        self.assertEqual(CACalculatorLogic.map_score_to_gpa(final1), 4.33)

        ca2 = CACalculatorLogic.calculate_ca_without_midsem(90, 90, 90, 90)  # 31.5
        final2 = CACalculatorLogic.calculate_final_score(False, ca2, 90)       # 31.5 + 58.5 = 90
        self.assertEqual(CACalculatorLogic.map_score_to_gpa(final2), 4.33)

    def test_all_gpa_thresholds(self):
        """Test exact boundary transitions for the Northrise University 4.33 scale."""
        boundaries = [
            (100.0, 4.33),
            (85.0, 4.33),
            (84.99, 4.00),
            (80.0, 4.00),
            (79.99, 3.67),
            (75.0, 3.67),
            (74.99, 3.33),
            (70.0, 3.33),
            (69.99, 3.00),
            (65.0, 3.00),
            (64.99, 2.67),
            (60.0, 2.67),
            (59.99, 2.33),
            (55.0, 2.33),
            (54.99, 2.00),
            (50.0, 2.00),
            (49.99, 0.00),
            (0.0, 0.00),
        ]
        for score, expected_gpa in boundaries:
            with self.subTest(score=score):
                self.assertEqual(CACalculatorLogic.map_score_to_gpa(score), expected_gpa)

    def test_multiple_courses_averaging(self):
        """Verify unweighted average score across multiple courses maps correctly to GPA."""
        scores = [90.0, 80.0]  # Average = 85.0
        overall = sum(scores) / len(scores)
        self.assertEqual(overall, 85.0)
        self.assertEqual(CACalculatorLogic.map_score_to_gpa(overall), 4.33)

        scores2 = [70.0, 60.0]  # Average = 65.0
        overall2 = sum(scores2) / len(scores2)
        self.assertEqual(overall2, 65.0)
        self.assertEqual(CACalculatorLogic.map_score_to_gpa(overall2), 3.00)


if __name__ == '__main__':
    unittest.main()
