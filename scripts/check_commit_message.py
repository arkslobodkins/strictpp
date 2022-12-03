import re
import subprocess
import sys
from pathlib import Path

from spellchecker import SpellChecker


SCISSORS = r"(?m)^.* ------------------------ >8 ------------------------$"
BULLET = r"\n(?=[ \t]*(?:[-+*]|\d+[.)])[ \t]+)"
TRAILERS = re.compile(
    r"(?:(?:[\w-]+-by|Fixes|Refs|Change-Id):[ \t]+[^\n]+(?:\n[ \t]+[^\n]+)*(?:\n|$))+",
    re.IGNORECASE,
)
QUESTION_OR_EXCLAMATION = re.compile(r"[!?]+[\"'”’)\]]*(?=\s|$)")
INLINE_CODE = re.compile(r"`[^`\n]+`")
WORD = re.compile(r"[^\W\d_]+(?:['’][^\W\d_]+)*")
PROJECT_WORDS = {
    "clang", "clion", "cmake", "cmakelists", "consteval", "constexpr", "cpp", "doxygen",
    "gcc", "hpp", "llvm", "namespace", "nodiscard", "noexcept", "pre", "readme", "strictpp", "txt",
    "yaml", "vcpkg",
}


def message_blocks(message):
    message = re.split(SCISSORS, message, maxsplit=1)[0]
    message = subprocess.run(
        ["git", "stripspace", "--strip-comments"],
        input=message,
        capture_output=True,
        text=True,
        check=True,
    ).stdout
    subject, _, body = message.partition("\n")
    blocks = []
    if subject and not subject.startswith(("fixup! ", "squash! ", "amend! ")):
        blocks.append(subject)

    paragraphs = re.split(r"\n\n+", body.strip())
    if TRAILERS.fullmatch(paragraphs[-1]):
        paragraphs.pop()

    for paragraph in paragraphs:
        blocks.extend(re.split(BULLET, paragraph))
    return [block.strip() for block in blocks if block.strip()]


def check_spelling(message):
    spelling = subprocess.run(["codespell", "-"], input=message, text=True, check=False)
    if spelling.returncode:
        return False

    dictionary = SpellChecker()
    words = dict.fromkeys(WORD.findall(message))
    unknown_words = []
    for word in words:
        normalized = word.lower().replace("’", "'")
        base = normalized.removesuffix("'s")
        if base not in PROJECT_WORDS and normalized not in dictionary and base not in dictionary:
            unknown_words.append(word)

    if unknown_words:
        print(f"Unrecognized spelling: {', '.join(unknown_words)}", file=sys.stderr)
    return not unknown_words


def main():
    # Commit messages must use UTF-8.
    message = Path(sys.argv[1]).read_text(encoding="utf-8", errors="surrogateescape")
    blocks = message_blocks(message)
    punctuation_ok = True
    prose_blocks = []
    for block in blocks:
        prose = INLINE_CODE.sub("code", block)
        prose_blocks.append(prose)
        if not prose.rstrip("\"'”’)]").endswith(".") or QUESTION_OR_EXCLAMATION.search(prose):
            print(f"End each sentence with a period: {block!r}", file=sys.stderr)
            punctuation_ok = False

    spelling_ok = check_spelling("\n\n".join(prose_blocks))
    return int(not punctuation_ok or not spelling_ok)


if __name__ == "__main__":
    sys.exit(main())
