#!/usr/bin/env python3
"""Cross-check the recorded link probes against canonical matching metadata."""

from __future__ import annotations

import json
from pathlib import Path

from matching import MATCHING_UNITS


ROOT = Path(__file__).resolve().parents[1]


def fail(message: str) -> None:
    raise SystemExit(message)


def main() -> int:
    status = json.loads((ROOT / "config" / "link-status.json").read_text())
    progress = json.loads((ROOT / "config" / "progress.json").read_text())
    objects = json.loads(
        (ROOT / "config" / "54540859" / "objects.json").read_text()
    )["swing"]["objects"]

    # The build links the plain matching units plus the LTCG-route units
    # (config/54540859/ltcg_units.json); objects.json and progress cover both.
    ltcg_units = json.loads(
        (ROOT / "config" / "54540859" / "ltcg_units.json").read_text()
    )
    units = list(MATCHING_UNITS) + ltcg_units
    sources = [unit["source"] for unit in units]
    symbols = {
        symbol: size
        for unit in units
        for symbol, size in unit["symbols"].items()
    }
    if len(sources) != len(set(sources)):
        fail("canonical matching metadata contains a duplicate source")
    if len(symbols) != sum(len(unit["symbols"]) for unit in units):
        fail("canonical matching metadata contains a duplicate symbol")
    if set(sources) != set(objects):
        fail("canonical matching sources differ from objects.json")

    expected_functions = len(symbols)
    expected_bytes = sum(symbols.values())
    if progress["matching_functions"] != expected_functions:
        fail("progress matching_functions differs from canonical metadata")
    if progress["matching_bytes"] != expected_bytes:
        fail("progress matching_bytes differs from canonical metadata")

    forced = status["forced_all_units_probe"]
    expected_forced = {
        "input_source_objects": len(sources),
        "input_matching_functions": expected_functions,
        "input_matching_code_bytes": expected_bytes,
        "map_matching_public_functions": expected_functions,
    }
    if forced.get("snapshot"):
        # The probe was measured at an earlier matching state and is kept as a
        # historical record; it must describe a subset of the current matches.
        for key, expected in expected_forced.items():
            if not isinstance(forced.get(key), int) or forced[key] > expected:
                fail(f"forced link snapshot {key} is {forced.get(key)!r}, exceeds {expected}")
        reached = forced["map_matching_public_functions"] + forced.get("map_matching_static_functions", 0)
        if reached != forced["input_matching_functions"]:
            fail("forced link snapshot map public+static count differs from its input count")
    else:
        for key, expected in expected_forced.items():
            if key == "map_matching_public_functions":
                # tools/link_probe.py counts file-local (static) matched functions
                # separately; together they must cover every matching function.
                reached = forced.get(key, 0) + forced.get("map_matching_static_functions", 0)
                if reached != expected:
                    fail(f"forced link probe map public+static functions is {reached}, expected {expected}")
                continue
            if forced.get(key) != expected:
                fail(f"forced link probe {key} is {forced.get(key)!r}, expected {expected}")

    base_sources = status["input_sources"]
    by_source = {unit["source"]: unit for unit in units}
    if not base_sources or any(source not in by_source for source in base_sources):
        fail("base link probe contains an unknown or empty source set")
    base_symbols = {
        symbol: size
        for source in base_sources
        for symbol, size in by_source[source]["symbols"].items()
    }
    if status["input_matching_functions"] != len(base_symbols):
        fail("base link probe function count differs from canonical metadata")
    if status["input_matching_code_bytes"] != sum(base_symbols.values()):
        fail("base link probe byte count differs from canonical metadata")

    print(
        "Validated link status: "
        f"{len(sources)} source objects, {expected_functions} exact functions, "
        f"{expected_bytes} matching bytes"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
