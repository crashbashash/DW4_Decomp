"""The data spans tools/check.py records from a verify report (data/check-data.tsv)."""
import unittest

import check


class ReportData(unittest.TestCase):
    REPORT = "\n".join([
        "MATCH emitted object: 3 complete bodies exc=ok cat=match",
        "MATCH emitted 0x3b0000 run__Q23Gap3BecFv 64B 4 relocs",
        "MATCH data .rodata 0x4d2000 32B align 16",
        "MATCH jump table 0x519310 40B align 16",
        "MATCH static-initializer table entry 0x522460 4B align 4",
        "MATCH exception index (run__Q23Gap3BecFv) 0x553b80 12B align 4",
        "MATCH exception table (run__Q23Gap3BecFv) 0x543000 15B align 4",
        "MATCH exception index (__dt__14igSmartPointer<8igObject>Fv) 0x553000 12B align 4",
        "MATCH literal 0x554880 8B align 8",
        "DIFFER data .data 0x4c0000 8B"])

    def test_placed_metadata_is_recorded_with_the_data(self):
        self.assertEqual(check.report_data(self.REPORT, {"__dt__14igSmartPointer<8igObject>Fv"}),
                         [[".rodata", 0x4d2000, 32, 16], ["jump-table", 0x519310, 40, 16], [".ctor", 0x522460, 4, 4],
                          [".exceptix", 0x553b80, 12, 4], [".exception", 0x543000, 15, 4],
                          ["literal", 0x554880, 8, 8]])


if __name__ == "__main__":
    unittest.main()
