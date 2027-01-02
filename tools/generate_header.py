import argparse
from pathlib import Path


ROOT = Path(__file__).resolve().parent.parent

C_HEADER = ROOT / "include" / "lllibx" / "lllibx.h"
CPP_HEADER = ROOT / "include" / "lllibx" / "lllibx.hpp"
C_SOURCES = (ROOT / "src" / "version.c",
            ROOT / "src" / "status.c",
            ROOT / "src" / "allocator.c",
)
LICENSE = ROOT / "LICENSE"

DEFAULT_OUTPUT = ROOT / "dist" / "lllibx.h"


def read_file(path: Path) -> str:
    return path.read_text(encoding="utf-8").strip()


def remove_local_include(content: str) -> str:
    lines = content.splitlines()

    local_includes = {
        '#include "lllibx.h"',
        '#include <lllibx/lllibx.h>',
        '#include "lllibx/lllibx.h"',
    }

    matches = [
        line for line in lines
        if line.strip() in local_includes
    ]

    if len(matches) != 1:
        raise ValueError(
            "Expected exactly one local lllibx.h include."
        )

    return "\n".join(
        line for line in lines
        if line.strip() not in local_includes
    ).strip()


def generate_header() -> str:
    license_text = read_file(LICENSE)
    c_header = read_file(C_HEADER)

    cpp_header = remove_local_include(
        read_file(CPP_HEADER)
    )

    c_source = "\n\n".join(
    remove_local_include(read_file(source))
    for source in C_SOURCES
)

    return "\n\n".join([
        "/*\n"
        " * llLibX - Single-header distribution\n"
        " * Automatically generated. Do not edit.\n"
        " */",

        f"/*\n{license_text}\n*/",

        c_header,

        "#ifdef __cplusplus",

        cpp_header,

        "#endif /* __cplusplus */",

        "#ifdef LLLIBX_IMPLEMENTATION\n"
        "#ifndef LLLIBX_IMPLEMENTATION_INCLUDED\n"
        "#define LLLIBX_IMPLEMENTATION_INCLUDED",

        c_source,

        "#endif /* LLLIBX_IMPLEMENTATION_INCLUDED */\n"
        "#endif /* LLLIBX_IMPLEMENTATION */",
    ]) + "\n"


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Generate the llLibX single-header distribution."
    )

    parser.add_argument(
        "--output",
        type=Path,
        default=DEFAULT_OUTPUT,
        help="Output header path.",
    )

    parser.add_argument(
        "--check",
        action="store_true",
        help="Verify that the generated header is up to date.",
    )

    args = parser.parse_args()
    output = args.output

    generated = generate_header().encode("utf-8")

    if args.check:
        if not output.is_file() or output.read_bytes() != generated:
            print("Generated header is missing or outdated.")
            return 1

        print("Generated header is up to date.")
        return 0

    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(generated)

    print(f"Generated: {output}")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
