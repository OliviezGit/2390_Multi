import argparse
import json
import secrets
from pathlib import Path


PROJECT_DIR = Path(__file__).resolve().parents[1]
DEFAULT_TEMPLATE = PROJECT_DIR / "Template" / "Brbl_BMS_M.json"
DEFAULT_OUTPUT = PROJECT_DIR / "Custom_Json" / "Brbl_BMS_M_generated.json"
KEY_TABLE_SIZE = 9
WORDS_PER_KEY = 4
WORD_BITS = 32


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
