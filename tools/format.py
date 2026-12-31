
#!/usr/bin/env python3

"""Format or check llLibX C and C++ source files."""

import argparse
import shutil
import subprocess
from pathlib import Path


ROOT = Path(__file__).resolve().parent.parent

C_EXTENSIONS = {".c", ".h"}
CPP_EXTENSIONS = {".cpp", ".hpp"}

SOURCE_DIRECTORIES = (
    "include",
    "src",
    "tests",
    "benchmarks",
    "examples",
)


def find_source_files() -> list[Path]:
    """Return all supported source files."""

    files = []

    for directory in SOURCE_DIRECTORIES:
        source_directory = ROOT / directory

        if not source_directory.is_dir():
            continue

        for path in source_directory.rglob("*"):
            if path.is_file() and path.suffix in (
                C_EXTENSIONS | CPP_EXTENSIONS
            ):
                files.append(path)

    return sorted(files)


def get_configuration(path: Path) -> Path:
    """Select the configuration for a source file."""

    if path.suffix in C_EXTENSIONS:
        return ROOT / ".clang-format-c"

    return ROOT / ".clang-format"


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Format llLibX C and C++ source files."
    )

    parser.add_argument(
        "--check",
        action="store_true",
        help="Check formatting without modifying files.",
    )

    args = parser.parse_args()

    clang_format = shutil.which("clang-format")

    if clang_format is None:
        print("Error: clang-format was not found in PATH.")
        return 1

    files = find_source_files()

    if not files:
        print("No source files found.")
        return 0

    failed = False

    for path in files:
        configuration = get_configuration(path)

        command = [
            clang_format,
            f"--style=file:{configuration}",
        ]

        if args.check:
            command.extend(["--dry-run", "--Werror"])
        else:
            command.append("-i")

        command.append(str(path))

        print(f"Processing: {path.relative_to(ROOT)}", flush=True)

        result = subprocess.run(command, check=False)

        if result.returncode != 0:
            failed = True

    if failed:
        print("Formatting operation failed.")
        return 1

    print(f"Successfully processed {len(files)} file(s).")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
