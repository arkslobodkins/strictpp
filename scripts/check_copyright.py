import sys
from pathlib import Path


COPYRIGHT_HEADER = (
    "// Copyright (c) Arkadijs Slobodkins.\n"
    "// All rights reserved. See the project's LICENSE file for permitted uses.\n\n\n"
)


def main():
    valid = True
    for filename in sys.argv[1:]:
        with Path(filename).open(encoding="utf-8", errors="surrogateescape") as source:
            header = source.read(len(COPYRIGHT_HEADER))
            first_content_line = source.readline()
        if header != COPYRIGHT_HEADER or not first_content_line.strip():
            print(
                f"{filename}: Expected the copyright notice followed by exactly two blank lines.",
                file=sys.stderr,
            )
            valid = False
    return int(not valid)


if __name__ == "__main__":
    sys.exit(main())
