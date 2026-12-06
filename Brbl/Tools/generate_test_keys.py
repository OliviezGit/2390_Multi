import argparse
import base64
import json
import secrets
from pathlib import Path


PROJECT_DIR = Path(__file__).resolve().parents[1]
DEFAULT_TEMPLATE = PROJECT_DIR / "Template" / "Brbl_TTC2390_test.json"
DEFAULT_OUTPUT = PROJECT_DIR / "Custom_Json" / "Brbl_TTC2390_test_generated.json"
KEY_TABLE_SIZE = 9
WORDS_PER_KEY = 4
WORD_BITS = 32
DID_FIELDS = (
    (0xF191, "Hardware PN"),
    (0xFE01, "Bootloader PN"),
    (0xFE02, "BRBL PN"),
    (0xF1A0, "ECU mnemonic"),
)


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Generate random BRBL key-table entries for a local test configuration."
    )
    parser.add_argument("--template", type=Path, default=DEFAULT_TEMPLATE)
    parser.add_argument("--output", type=Path, default=DEFAULT_OUTPUT)
    args = parser.parse_args()

    template = json.loads(args.template.read_text(encoding="utf-8-sig"))
    key_table = template.get("sec_key_table")
    if not isinstance(key_table, list) or len(key_table) != KEY_TABLE_SIZE:
        parser.error(f"Template must contain exactly {KEY_TABLE_SIZE} sec_key_table entries.")
    if any(not isinstance(entry, dict) or entry.get("sec_key") != [] for entry in key_table):
        parser.error("Template key slots must be empty; refusing to replace existing keys.")

    custom_json_dir = (PROJECT_DIR / "Custom_Json").resolve()
    output = args.output.resolve()
    if output.parent != custom_json_dir or output.suffix.lower() != ".json":
        parser.error(f"Output must be a .json file directly inside {custom_json_dir}.")

    if output.exists():
        parser.error(f"Output already exists; refusing to overwrite: {output}")

    did_table = template.get("did_table")
    if not isinstance(did_table, list):
        parser.error("Template must contain a did_table.")

    entries = []
    for did, label in DID_FIELDS:
        matches = [entry for entry in did_table
                   if isinstance(entry, dict) and entry.get("did") == did]
        if len(matches) != 1 or matches[0].get("is_data_ref") is not False:
            parser.error(f"Expected one direct data entry for DID 0x{did:04X}.")
        try:
            current = base64.b64decode(matches[0]["data"], validate=True).decode("ascii")
        except (KeyError, TypeError, ValueError):
            parser.error(f"Invalid ASCII/Base64 data for DID 0x{did:04X}.")
        if any(not 32 <= ord(char) <= 126 for char in current):
            parser.error(f"Expected printable ASCII data for DID 0x{did:04X}.")
        entries.append((did, label, matches[0], current))

    for did, label, entry, current in entries:
        while True:
            try:
                value = input(f"{label} (0x{did:04X}) [{current}]: ") or current
            except (EOFError, KeyboardInterrupt):
                parser.exit(1, "\nSaisie interrompue.\n")
            if value and all(32 <= ord(char) <= 126 for char in value):
                entry["data"] = base64.b64encode(value.encode("ascii")).decode("ascii")
                break
            print("Entrez une valeur ASCII imprimable.")

    for entry in key_table:
        entry["sec_key"] = [
            secrets.randbits(WORD_BITS) for _ in range(WORDS_PER_KEY)
        ]

    output.parent.mkdir(parents=True, exist_ok=True)
    try:
        with output.open("x", encoding="utf-8", newline="\n") as output_file:
            json.dump(template, output_file, indent=2)
            output_file.write("\n")
    except FileExistsError:
        parser.error(f"Output already exists; refusing to overwrite: {output}")

    print(f"Generated {KEY_TABLE_SIZE} random test key entries in: {output}")
    print("Key values were not printed. Keep this file local and do not commit it.")
    print("This does not calculate the UDS SendKey response.")


if __name__ == "__main__":
    main()
