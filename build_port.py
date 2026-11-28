"""Build the HellForge hf5 port from the original Smarter Guard Dogs & Sentries 5.2.0 ZIP."""

import argparse
import hashlib
import io
import json
import sys
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent
DEFAULT_OUTPUT = "Smarter-Guard-Dogs-and-Sentries-5.2.0-hf5.zip"


def fingerprint(files):
    """Hash members in name order, independent of compression, order and timestamps."""
    result = hashlib.sha256()
    for name, data in sorted(files.items()):
        result.update(name.encode("utf-8") + b"\0" + hashlib.sha256(data).digest())
    return result.hexdigest()


def apply_edits(data, edits):
    result = bytearray()
    cursor = 0
    for edit in edits:
        start = edit["at"]
        end = start + edit["remove"]
        if not cursor <= start <= end <= len(data):
            raise ValueError("The port contains overlapping or out-of-range edits.")
        result.extend(data[cursor:start])
        if "fragment" in edit:
            # Source checkouts on Windows may use CRLF. The game archive uses LF.
            fragment = (ROOT / edit["fragment"]).read_bytes().replace(b"\r\n", b"\n")
            result.extend(fragment)
        elif "hex" in edit:
            result.extend(bytes.fromhex(edit["hex"]))
        else:
            result.extend(edit.get("text", "").encode("utf-8"))
        cursor = end
    result.extend(data[cursor:])
    return bytes(result)


def build(source_path, output_path):
    recipe = json.loads((ROOT / "port.json").read_text(encoding="utf-8"))
    wrong_input = "Select the original 5.2.0 release mod ZIP (the regular player build)."
    with zipfile.ZipFile(source_path) as archive:
        entries = archive.infolist()
        if len(entries) != recipe["members"] or sum(e.file_size for e in entries) != recipe["input_bytes"]:
            raise ValueError(wrong_input)
        original = {e.filename: archive.read(e) for e in entries}
    if fingerprint(original) != recipe["input_sha256"]:
        raise ValueError(wrong_input)

    updated = {}
    for name, data in original.items():
        target_name = recipe["renames"].get(name, name)
        edits = recipe["edits"].get(name)
        updated[target_name] = apply_edits(data, edits) if edits else data
    if fingerprint(updated) != recipe["output_sha256"]:
        raise ValueError("The rebuilt contents differ from hf5. Re-download the complete port kit.")

    buffer = io.BytesIO()
    with zipfile.ZipFile(buffer, "w", compression=zipfile.ZIP_DEFLATED) as archive:
        for name, data in updated.items():
            archive.writestr(name, data)
    with output_path.open("xb") as output:
        try:
            output.write(buffer.getbuffer())
        except OSError:
            output.close()
            output_path.unlink(missing_ok=True)
            raise


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("upstream_zip", type=Path, help="official regular 5.2.0 mod ZIP")
    parser.add_argument("-o", "--output", type=Path, default=Path(DEFAULT_OUTPUT), help="new output ZIP path")
    args = parser.parse_args()
    try:
        build(args.upstream_zip, args.output)
    except FileExistsError:
        parser.exit(1, f"Output already exists: {args.output}. Choose a new path with -o.\n")
    except (OSError, ValueError, zipfile.BadZipFile, RuntimeError) as exc:
        parser.exit(1, f"Build failed: {exc}\n")
    print(f"Verified all 110 hf5 files. Created {args.output.resolve()}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
