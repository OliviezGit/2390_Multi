"""Host regression checks for the target fixture and verdict preparation."""
import unittest
import tempfile
from pathlib import Path
import PrepareDatasetTests as t

class Trace32PreparationTest(unittest.TestCase):
    def test_float32_trace32_decimal_roundtrip(self):
        from DatasetCases import value_matches, number
        expected = number("TFLOAT32", 0x3f8ccccd)
        self.assertTrue(value_matches(1.1, expected))
        self.assertFalse(value_matches(number("TFLOAT32", 0x3f8cccce), expected))
        self.assertFalse(value_matches(number("TFLOAT32", 0x3f8ccccc), expected))

    def test_float32_invalid_evidence_and_integer_checks(self):
        from DatasetCases import value_matches, checks_match
        for bad in (float("nan"), float("inf"), 1e100, "1.1", True):
            self.assertFalse(value_matches(bad, 1.1))
        self.assertFalse(value_matches(2, 1))
        self.assertFalse(checks_match([], [("App01", "x", 1.0)]))
        self.assertTrue(checks_match([1.1, 3], [("App01", "x", 1.100000023841858), ("App02", "y", 3)]))
        self.assertFalse(checks_match([1.1, 4], [("App01", "x", 1.100000023841858), ("App02", "y", 3)]))

    def test_native_empty_fds_exact_coverage(self):
        blocks=t.native_empty_fds(t.NATIVE_EMPTY_FDS)
        self.assertEqual(blocks,(bytes(16384),bytes(16384)))

    def test_native_empty_fds_rejects_bad_content(self):
        with tempfile.TemporaryDirectory() as tmp:
            image=Path(tmp)/"empty.hex"
            complete={a:0 for lo,hi in t.p.FDS for a in range(lo,hi)}
            incomplete=dict(complete)
            del incomplete[t.p.FDS[0][0]]
            nonzero=dict(complete)
            nonzero[t.p.FDS[1][0]]=1
            outside=dict(complete)
            outside[0x80060000]=0
            for data in (incomplete,nonzero,outside):
                t.p.write_hex(image,data)
                with self.assertRaises(ValueError):
                    t.native_empty_fds(image)

    def test_native_empty_replacement_preserves_valid_peer(self):
        blocks=t.native_empty_fds(t.NATIVE_EMPTY_FDS)
        peer=bytes([42])*16384
        for i in (0,1):
            case={"blocks":[peer,peer]}
            case["blocks"][i]=bytes(16384)
            origin=t.apply_native_empty(case,blocks,{"sha256":"native"})
            self.assertEqual(origin,{"sha256":"native","zero_programmed_sectors":[i]})
            self.assertEqual(case["blocks"][i],blocks[i])
            self.assertEqual(case["blocks"][1-i],peer)
        case={"blocks":[bytes(16384),bytes(16384)]}
        self.assertEqual(t.apply_native_empty(case,blocks,{})["zero_programmed_sectors"],[0,1])
        self.assertIsNone(t.apply_native_empty({"blocks":[peer,peer]},blocks,{}))

    def test_base_symbol(self):
        for expression, expected in (
            ("m_tSnapshot.au8Pair[31]", "m_tSnapshot"),
            ("m_au8PeerPair[31]", "m_au8PeerPair"),
            ("m_boReady", "m_boReady"),
        ):
            self.assertEqual(t.base_symbol(expression), expected)

    def test_expected_checks(self):
        from DatasetCases import read_layout, scenarios
        layout, ident = read_layout(t.ROOT)
        schema = {app: [dict(row, default=row["minimum"], digest=owner["digest"])
                        for row in owner["slots"]] for app, owner in layout.items()}
        values = {app: [row["default"] for row in rows] for app, rows in schema.items()}
        cases = {case["name"]: case for case in scenarios(schema, 2, values, ident, exhaustive=False)}
        for name, statuses, did, spns in (
            ("nominal_excel", (1, 1), "62f182", []),
            ("brbl_invalid", (0, 0), "7f2222", []),
            ("brbl_uds_not_ready", (0, 0), "7f2222", []),
            ("App01_crc", (4, 0), "7f2222", [(9002, 31)]),
            ("App02_crc", (1, 4), "7f2222", [(9010, 31)]),
            ("revision_mismatch", (1, 1), "7f2222", [(9018, 31)]),
        ):
            with self.subTest(name=name):
                raw, f182, dm1 = t.expected_checks(cases[name], schema)
                checks = {(a, s): v for a, s, v in raw}
                self.assertEqual(tuple(checks[a, "m_tDataset.eStatus"] for a in t.p.APPS), statuses)
                self.assertEqual(checks["App01", "m_boReady"], int(name == "nominal_excel"))
                self.assertEqual(checks["App02", "m_boReady"], int(name == "nominal_excel"))
                # Neither latch may be retained after any validated restart.
                self.assertEqual([checks[a, "m_boRevoked"] for a in t.p.APPS], [0, 0])
                # The lifecycle exchange must be closed with nothing left published.
                self.assertEqual([checks[a, "m_tLife.eStep"] for a in t.p.APPS], [0, 0])
                for app, field in (("App01", "gDb_tRamSharedParameters"),
                                   ("App02", "gDb_tRamDatasetStatusApp02")):
                    self.assertEqual(checks[app, field + ".u8DatasetLifecycleRequest"], 0)
                    self.assertEqual(checks[app, field + ".u8DatasetLifecycleAck"], 0)
                self.assertTrue(f182.startswith(did))
                self.assertEqual(dm1, spns)

    def test_shared_pair_checked_only_when_published(self):
        """Keep all internal bytes and require exact published candidate bytes."""
        from DatasetCases import read_layout, scenarios, expected_checks
        layout, ident = read_layout(t.ROOT)
        schema = {app: [dict(row, default=row["minimum"], digest=owner["digest"])
                        for row in owner["slots"]] for app, owner in layout.items()}
        values = {app: [row["default"] for row in rows] for app, rows in schema.items()}
        cases = {case["name"]: case for case in scenarios(schema, 2, values, ident, exhaustive=False)}
        for name, published in (("nominal_excel", (True, True)),
                                ("App01_blank", (False, False)),
                                ("App01_crc", (False, False)),
                                ("App02_blank", (True, False)),
                                ("App02_crc", (True, False)),
                                ("revision_mismatch", (True, False)),
                                ("pair_mismatch_same_revision", (True, False)),
                                ("brbl_invalid", (False, False))):
            with self.subTest(case=name):
                case = cases[name]
                raw, _, _ = expected_checks(case, schema)
                checks = {(a, s): v for a, s, v in raw}
                for i, (app, field) in enumerate((
                        ("App01", "gDb_tRamSharedParameters"),
                        ("App02", "gDb_tRamDatasetStatusApp02"))):
                    self.assertIn((app, field + ".boDatasetValid"), checks)
                    self.assertEqual(checks[app, field + ".u32DatasetVersion"],
                                     case["revisions"][i] if published[i] else 0)
                    for j in range(32):
                        self.assertIn((app, f"m_tDataset.tBlock.au8Pair[{j}]"), checks)
                        key = (app, f"{field}.au8DatasetPairSHA256_{1+j//16}[{j%16}]")
                        if published[i]:
                            self.assertEqual(checks[key], case["blocks"][i][56+j])
                        else:
                            self.assertNotIn(key, checks)

    def test_default_preparation_is_representative(self):
        import inspect
        self.assertIs(inspect.signature(t.prepare).parameters["exhaustive"].default, False)
        from DatasetCases import read_layout, scenarios
        layout, ident = read_layout(t.ROOT)
        schema = {app: [dict(row, default=row["minimum"], digest=owner["digest"])
                        for row in owner["slots"]] for app, owner in layout.items()}
        values = {app: [row["default"] for row in rows] for app, rows in schema.items()}
        baseline = {c["name"] for c in scenarios(schema, 2, values, ident, exhaustive=False)}
        extended = {c["name"] for c in scenarios(schema, 2, values, ident, exhaustive=True)}
        self.assertTrue(baseline < extended)
        self.assertFalse(any("_slot" in name or "_pair_byte" in name or name.startswith("both_") for name in baseline))
        self.assertIn("nominal_nondefault", baseline)
        self.assertIn("pair_mismatch_same_revision", baseline)

    def test_slot_invalid_words_and_float_range(self):
        from DatasetCases import invalid_words, number
        self.assertEqual(list(invalid_words({"kind": "TUINT16", "minimum": 0, "maximum": 65535})),
                         [("outside_native", 65536)])
        bounds = {"kind": "TFLOAT32", "minimum": 0xbf800000, "maximum": 0x3f800000}
        words = dict(invalid_words(bounds))
        self.assertLess(number("TFLOAT32", words["below_min"]), -1.0)
        self.assertGreater(number("TFLOAT32", words["above_max"]), 1.0)
        self.assertEqual(words["nan"], 0x7fc00000)

    def test_report_categories_and_resume(self):
        from VerifyDatasetResults import excluded_status, counts, pending_cases
        self.assertEqual(excluded_status("App01_short"), "PC_ONLY")
        self.assertEqual(excluded_status("warm_restart"), "HW_COMPLEMENTARY")
        self.assertEqual(excluded_status("App01_missing"), "BLOCKED")
        self.assertEqual(excluded_status("independent_core_reset"), "BLOCKED")
        results = {"old": {"status": "PASS", "can": "PASS"},
                   "ram": {"status": "PASS", "can": "NOT_RUN"},
                   "next": {"status": "PENDING"}, "bad": {"status": "FAIL"},
                   "pc": {"status": "PC_ONLY"}, "extra": {"status": "HW_COMPLEMENTARY"},
                   "blocked": {"status": "BLOCKED"}}
        self.assertEqual(pending_cases(results), ["next", "bad"])
        self.assertEqual(pending_cases(results, True), ["ram", "next", "bad"])
        self.assertEqual(counts(results), dict(PASS=2, FAIL=1, PENDING=1,
                         PC_ONLY=1, HW_COMPLEMENTARY=1, BLOCKED=1))

    def test_campaign_contract_rejects_changed_manifest_or_criteria(self):
        from VerifyDatasetResults import ensure_campaign_contract
        from DatasetCases import criteria_sha256
        from unittest.mock import patch
        import json
        with tempfile.TemporaryDirectory() as tmp:
            folder = Path(tmp)
            manifest = {"token": "test", "criteria_sha256": criteria_sha256()}
            path = folder / "manifest.json"
            path.write_text(json.dumps(manifest), encoding="utf-8")
            self.assertEqual(ensure_campaign_contract(folder, manifest),
                             ensure_campaign_contract(folder, manifest))
            with patch("VerifyDatasetResults.criteria_sha256", return_value="changed"):
                with self.assertRaises(ValueError):
                    ensure_campaign_contract(folder, manifest)
            path.write_text(json.dumps(dict(manifest, changed=True)), encoding="utf-8")
            with self.assertRaises(ValueError):
                ensure_campaign_contract(folder, manifest)

    def test_resume_after_restoration(self):
        from RunDatasetTests import resume_requires_nominal
        self.assertFalse(resume_requires_nominal(None))
        self.assertFalse(resume_requires_nominal(dict(status="COMPLETED", restoration="PASS")))
        self.assertTrue(resume_requires_nominal(dict(status="ABORTED", restoration="PASS")))
        for state in (dict(status="ABORTED", restoration="BLOCKED"),
                      dict(status="RUNNING", restoration="PASS"),
                      dict(status="ABORTED", restoration="IN_PROGRESS"), {}):
            with self.assertRaises(ValueError):
                resume_requires_nominal(state)

    def test_selected_cases_can_pass_with_known_blocked_cases(self):
        from VerifyDatasetResults import verified_selection
        state = {"status": "COMPLETED", "restoration": "PASS", "selected": ["nominal_excel"]}
        results = {"nominal_excel": {"status": "PASS"}, "another_case": {"status": "NOT_RUN"},
                   "short": {"status": "BLOCKED"}}
        self.assertTrue(verified_selection(state, results))
        self.assertFalse(verified_selection(dict(state, selected=["another_case"]), results))
        self.assertFalse(verified_selection(dict(state, restoration="NOT_RUN"), results))
