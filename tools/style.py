"""Check and apply rules of docs/code-style.md to C++ sources.

Rules:
    pointer   '&' and '*' are attached to names, not to types:
              'const B_Vector &that', not 'const B_Vector& that' or
              'const B_Vector & that' in declarations, and are
              separated from types without names: 'static_cast<B_Name *>',
              'const char *)', not 'static_cast<B_Name*>', 'const char*)'
    braces    opening braces are on separate lines
    body      bodies of if, else, for and while are in braces, also a
              single statement
    blank     there are no blank lines inside procedures
    separation
              procedures are separated from the next metadata comment or
              block of dots by two blank lines, '#endif' of a stub stands
              for one of them
    stubs     '#ifndef BLD_NATIVE' of a stub directly follows its metadata
              comment and directly precedes its code, '#endif' directly
              follows its code
    newline   files end with a single newline
    trailing  lines don't end with spaces or tabs
    length    lines are not longer than 80 characters, except the line of
              the VC++ mangling of a metadata comment (only checked)
    wrap      a wrapped binary expression has the operator at the end of the
              line, not at the start of the next one (only checked)
    indent    lines are indented by 4 spaces for each level of braces,
              labels of switch once more than its braces and their
              statements once more than the label, a block after a label
              at the level of the label, declarations inside extern "C"
              not indented; continuation lines of a statement are indented
              more, by a multiple of 4 (only checked)
    once      headers start with '#pragma once' followed by a blank line,
              not with an include guard, except REPEATED_HEADERS
    label     a block after a label of switch declares variables: the
              statements of a label without declarations have no braces
    assign    an assigned call is wrapped inside its brackets, 'x = Call(',
              only if it doesn't fit into the line after '=', and broken
              after '=' only if 'x = Call(' doesn't fit
    stream    a call written to a stream is wrapped inside its brackets,
              'mout << vararg(', not broken after '<<' if
              'mout << vararg(' fits
    string    the parts of a string literal split into several lines are
              at one level if the literal starts on its own line after '=',
              the continuation parts of other literals are indented once
              more than the first part (only checked)
    join      a statement, a declaration or a header which fits into a line
              is not wrapped
    void      an empty list of parameters of C++ is '()', not '(void)'
              (not applied to C sources)
    nullptr   a null pointer of C++ is 'nullptr', not 'NULL' (not applied
              to C sources)
    parameters
              the wrapped parameters of a definition and of a declaration
              of a function are on separate lines, ')' is on its own line

Usage:
    python tools/style.py check [--rule RULE] [--github] [PATH...]
    python tools/style.py fix --rule RULE [PATH...]

Options:
    --rule RULE   the rule to check or apply: pointer, braces, body, blank,
                  separation, stubs, newline, trailing, length, wrap, indent,
                  once, label, assign, stream, string, join, void, nullptr or
                  parameters ('check' checks all rules without it, 'fix'
                  requires it and doesn't apply length, wrap, indent and string)
    --github      print violations as error annotations of GitHub Actions
                  ('::error file=FILE,line=LINE,title=RULE::MESSAGE')

'check' checks the rules one after another, prints the violations of each
rule as 'file:line: [rule] message' followed by the number of violations of
the rule, and exits with code 1 if there are violations. 'fix' applies one
rule to the files.
Without paths all sources of src are processed, except IGNORED_PATHS.
"""
import argparse
import collections
import os
import re
import sys
import traceback

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SOURCE_EXTENSIONS = (".c", ".cpp", ".h")

# Paths (relative to the repository, '/' separated) which are not checked:
# third party code, generated code and code with many violations
IGNORED_PATHS = [
    "src/Python-1.5.2",
    "src/BBLibc/libjpeg",
    "src/BBLibc/swig",
    "src/BladeExt",
    "src/NetBlade",
    "src/netgame",
    "src/Raster/py_raster.cpp",
    "src/Raster/raster_device.cpp",
]
# Directories with generated code
IGNORED_DIRECTORY_NAMES = ["asm"]
# Headers included several times on purpose, without '#pragma once'
REPEATED_HEADERS = [
    "src/include/export.h",
]

RULES = (
    "pointer", "braces", "body", "blank", "separation", "stubs", "newline",
    "trailing", "length", "wrap", "indent", "once", "label", "assign", "stream",
    "string", "join", "void", "nullptr", "parameters")

# Words after which '*' and '&' are operators of expressions
_EXPRESSION_KEYWORDS = {
    "return", "case", "sizeof", "delete", "throw", "operator", "else",
    "do",
}
_POINTER_REGEXP = re.compile(
    r"(?P<before>[\w>])(?P<ops>[*&]+)(?P<spaces>[ \t]+)(?=[A-Za-z_~(])")
# '*' and '&' attached to a type without a name: an argument of a template
# or a cast, a parameter without a name. Operators of expressions aren't
# followed by '>', ')' or ','.
_UNNAMED_POINTER_REGEXP = re.compile(
    r"(?P<before>[\w>])(?P<ops>[*&]+)(?P<spaces>)(?=[ \t]*[>),])")
_WORD_BEFORE_REGEXP = re.compile(r"(\w+)$")
# '*' and '&' separated from a type and from a name: 'T * name' is also a
# multiplication, so it is a declaration only at the beginning of a
# statement, after qualifiers, followed by '=', ';', ',', ')' or '[', and
# in 'new T * [n]'
_SPACED_POINTER_REGEXP = re.compile(
    r"(?P<before>[\w>])[ \t]+(?P<ops>[*&]+)(?P<spaces>[ \t]+)"
    r"(?=(?P<name>[A-Za-z_]\w*[ \t]*[=;,)\[])|\[)")
_DECLARATION_PREFIX_REGEXP = re.compile(
    r"^(?:[ \t]*|.*[;{}][ \t]*)"
    r"(?:(?:const|static|unsigned|signed|struct|class|volatile)[ \t]+)*$")
_TYPE_REGEXP = re.compile(r"(?:\w+(?:::\w+)*)(?:[ \t]*<[^;()]*>)?$")


class _Line:
    """A line of a source: text, line ending and code without comments,
    strings and preprocessor directives (replaced by spaces)."""

    def __init__(self, text, ending, code):
        self.text = text
        self.ending = ending
        self.code = code


def _read_lines(path):
    with open(path, "rb") as f:
        data = f.read().decode("latin-1")
    lines = []
    in_comment = False
    in_directive = False
    for match in re.finditer(r"([^\r\n]*)(\r\n|\n|\r|$)", data):
        text, ending = match.group(1), match.group(2)
        if not text and not ending:
            break
        code, in_comment, in_directive = _strip_line(
            text, in_comment, in_directive)
        lines.append(_Line(text, ending, code))
    return lines


def _strip_line(text, in_comment, in_directive):
    """Replace comments, strings, characters and preprocessor directives by
    spaces."""
    if in_directive or (not in_comment and text.lstrip().startswith("#")):
        return " " * len(text), in_comment, text.rstrip().endswith("\\")
    code = []
    i = 0
    while i < len(text):
        if in_comment:
            end = text.find("*/", i)
            if end < 0:
                code.append(" " * (len(text) - i))
                break
            code.append(" " * (end + 2 - i))
            i = end + 2
            in_comment = False
        elif text.startswith("/*", i):
            in_comment = True
            code.append("  ")
            i += 2
        elif text.startswith("//", i):
            code.append(" " * (len(text) - i))
            break
        elif text[i] in "\"'":
            quote = text[i]
            end = i + 1
            while end < len(text) and text[end] != quote:
                end += 2 if text[end] == "\\" else 1
            end = min(end + 1, len(text))
            code.append(quote + " " * (end - i - 2) + quote)
            i = end
        else:
            code.append(text[i])
            i += 1
    return "".join(code)[:len(text)].ljust(len(text)), in_comment, False


def _write_lines(path, lines):
    with open(path, "wb") as f:
        f.write("".join(
            line.text + line.ending for line in lines).encode("latin-1"))


# Rule 'pointer'

def _is_spaced_declaration(code, match):
    """'T * name' of a declaration or 'new T * [n]'."""
    type_match = _TYPE_REGEXP.search(code[:match.end("before")])
    if type_match is None:
        return False
    word = re.match(r"\w+", type_match.group(0)).group(0)
    if word in _EXPRESSION_KEYWORDS or word.isdigit():
        return False
    prefix = code[:type_match.start()]
    if match.group("name") is None:
        return prefix.rstrip().endswith("new")
    return _DECLARATION_PREFIX_REGEXP.match(prefix) is not None


def _pointer_violations(line):
    """Positions of '*' and '&' attached to types in the code of the line."""
    result = []
    matches = list(_POINTER_REGEXP.finditer(line.code))
    matches += [
        match for match in _SPACED_POINTER_REGEXP.finditer(line.code)
        if _is_spaced_declaration(line.code, match)
    ]
    matches += _UNNAMED_POINTER_REGEXP.finditer(line.code)
    matches.sort(key=lambda match: match.start())
    for match in matches:
        ops = match.group("ops")
        if ops == "&&" or "&&" in ops:
            continue
        word = _WORD_BEFORE_REGEXP.search(line.code[:match.end("before")])
        if word is not None and (
            word.group(1) in _EXPRESSION_KEYWORDS or word.group(1).isdigit()
        ):
            continue
        result.append(match)
    return result


def _check_pointer(lines):
    for index, line in enumerate(lines):
        for match in _pointer_violations(line):
            if match.re is _SPACED_POINTER_REGEXP:
                message = "'{}' is separated from the name"
            elif match.group("spaces"):
                message = "'{}' is attached to the type, not to the name"
            else:
                message = "'{}' is attached to the type without a name"
            yield index, message.format(match.group("ops"))


def _fix_pointer(lines):
    for line in lines:
        matches = _pointer_violations(line)
        for match in reversed(matches):
            start = match.start("ops")
            end = match.end("spaces")
            # 'T* name' -> 'T *name', 'T*>' -> 'T *>', 'T * name' -> 'T *name'
            spaces = match.group("spaces") or " "
            if match.re is _SPACED_POINTER_REGEXP:
                spaces = ""
            line.text = (
                line.text[:start] + spaces +
                match.group("ops") + line.text[end:])
            line.code = (
                line.code[:start] + spaces +
                match.group("ops") + line.code[end:])
    return lines


# Rule 'braces'

def _opening_braces(lines):
    """Opening braces of blocks which are not on separate lines:
    (line index, column). Braces of initializers ('= {') and of
    'extern "C" {' are allowed."""
    stack = []
    result = []
    for index, line in enumerate(lines):
        code = line.code
        for column, char in enumerate(code):
            if char == "{":
                before = code[:column].rstrip()
                if (
                    before.endswith("=") or
                    (stack and stack[-1] == "initializer") or
                    before.endswith(",") or before.endswith("(")
                ):
                    stack.append("initializer")
                    continue
                stack.append("block")
                if re.match(r'\s*extern\s+"\s*"\s*$', code[:column]):
                    continue
                if before.strip() or code[column + 1:].strip():
                    result.append((index, column))
            elif char == "}" and stack:
                stack.pop()
    return result


def _check_braces(lines):
    for index, column in _opening_braces(lines):
        yield index, "'{' is not on a separate line"


def _fix_braces(lines):
    """Move opening braces to separate lines. A line with '}' before the
    statement ('} else {') is split at '}' too, a body on the same line as
    its braces ('{ return x; }') is moved to separate lines."""
    braces = {}
    for index, column in _opening_braces(lines):
        braces.setdefault(index, []).append(column)
    new_lines = []
    for index, line in enumerate(lines):
        if index not in braces or len(braces[index]) != 1:
            new_lines.append(line)
            continue
        split = _split_brace_line(line, braces[index][0])
        new_lines.extend(split if split is not None else [line])
    return new_lines


def _split_brace_line(line, column):
    indent = re.match(r"[ \t]*", line.text).group(0)
    unit = "    "
    text, code = line.text, line.code
    head = text[:column].rstrip()
    tail_code = code[column + 1:]
    tail = text[column + 1:]
    result = []
    head_code = code[:column]
    if head_code.strip().startswith("}") and head_code.strip() != "}":
        # '} else {'
        first = head_code.index("}")
        result.append(indent + "}")
        head = indent + text[first + 1:column].strip()
    elif head_code.strip() == "}":
        result.append(indent + "}")
        head = ""
    if head.strip():
        result.append(head)
    if not tail_code.strip():
        # Comment after '{' stays with the head
        comment = tail.strip()
        if comment and result:
            result[-1] += " " + comment
        elif comment:
            result.append(indent + comment)
        result.append(indent + "{")
    else:
        closing = tail_code.rfind("}")
        if closing < 0 or tail_code.count("{") or tail_code.count("}") != 1:
            return None
        body = tail[:closing].strip()
        after = tail[closing + 1:].strip()
        result.append(indent + "{")
        if body:
            result.append(indent + unit + body)
        result.append(indent + "}" + after)
    new_lines = []
    for text in result:
        new_line = _Line(text, line.ending, text)
        new_lines.append(new_line)
    # Code of new lines is recomputed by the next check
    return new_lines


# Rule 'newline'

# Rule 'body'

# The start of a header of if, else, for and while
_CONTROL_REGEXP = re.compile(r"^(?:else[ \t]+if|if|for|while|else)\b")


def _header_end(code_lines, k):
    """(index of the code line ending the header, code after it): the
    header of else is the keyword, the headers of if, for and while end
    with the bracket closing their condition."""
    code = code_lines[k][1]
    match = _CONTROL_REGEXP.match(code)
    if match.group(0) == "else":
        return k, code[match.end():].strip()
    depth = 0
    position = match.end()
    for j in range(k, len(code_lines)):
        code = code_lines[j][1]
        for i in range(position, len(code)):
            if code[i] == "(":
                depth += 1
            elif code[i] == ")":
                depth -= 1
                if depth == 0:
                    return j, code[i + 1:].strip()
        position = 0
    return None, None


def _block_end(code_lines, k, position=0):
    """Index of the code line with the brace closing the block opened on
    the code line k."""
    depth = 0
    for j in range(k, len(code_lines)):
        code = code_lines[j][1]
        for i in range(position, len(code)):
            if code[i] == "{":
                depth += 1
            elif code[i] == "}":
                depth -= 1
                if depth == 0:
                    return j
        position = 0
    return len(code_lines) - 1


def _simple_statement_end(code_lines, k, position=0):
    """Index of the code line ending the statement started on the code
    line k by ';' outside brackets."""
    depth = 0
    for j in range(k, len(code_lines)):
        code = code_lines[j][1]
        for i in range(position, len(code)):
            if code[i] in "([{":
                depth += 1
            elif code[i] in ")]}":
                depth -= 1
            elif code[i] == ";" and depth == 0:
                return j
        position = 0
    return len(code_lines) - 1


def _statement_end(code_lines, k):
    """Index of the code line ending the statement started on the code
    line k, with the else of an if."""
    code = code_lines[k][1]
    if code.startswith("{"):
        return _block_end(code_lines, k)
    match = _CONTROL_REGEXP.match(code)
    if match is None:
        return _simple_statement_end(code_lines, k)
    j, rest = _header_end(code_lines, k)
    if j is None:
        return len(code_lines) - 1
    if rest == ";":
        end = j
    elif rest:
        end = _simple_statement_end(
            code_lines, j, len(code_lines[j][1]) - len(rest))
    elif j + 1 < len(code_lines):
        end = _statement_end(code_lines, j + 1)
    else:
        end = j
    if (
        match.group(0) != "else" and match.group(0) != "for" and
        match.group(0) != "while" and end + 1 < len(code_lines) and
        _CONTROL_REGEXP.match(code_lines[end + 1][1]) is not None and
        code_lines[end + 1][1].startswith("else")
    ):
        end = _statement_end(code_lines, end + 1)
    return end


def _bodies_without_braces(lines):
    """(header, body, end, same_line) of the bodies of if, else, for and
    while without braces: the indexes of the lines starting the header,
    starting and ending the body, and whether the body is on the line of
    the header."""
    code_lines = _code_lines(lines)
    for k, (index, code) in enumerate(code_lines):
        if _CONTROL_REGEXP.match(code) is None:
            continue
        j, rest = _header_end(code_lines, k)
        if j is None or rest == ";" or rest.startswith("{"):
            continue
        if rest:
            yield index, code_lines[j][0], code_lines[j][0], True
            continue
        if j + 1 >= len(code_lines) or code_lines[j + 1][1].startswith("{"):
            continue
        end = _statement_end(code_lines, j + 1)
        yield index, code_lines[j][0] + 1, code_lines[end][0], False


def _check_body(lines):
    for index, _, _, same_line in _bodies_without_braces(lines):
        yield index, (
            "body on the line of the header" if same_line
            else "body without braces")


def _fix_body(lines):
    before = collections.defaultdict(list)
    after = collections.defaultdict(list)
    for index, body, end, same_line in _bodies_without_braces(lines):
        if same_line:
            continue
        indentation = _indentation(lines[index].text)
        ending = lines[index].ending
        before[body].append(
            _Line(indentation + "{", ending, indentation + "{"))
        after[end].append(
            _Line(indentation + "}", ending, indentation + "}"))
    result = []
    for index, line in enumerate(lines):
        result.extend(
            sorted(before[index], key=lambda brace: len(brace.text)))
        result.append(line)
        result.extend(
            sorted(after[index], key=lambda brace: -len(brace.text)))
    return result
# Rule 'blank'

# The end of a header of a procedure: its parameters, 'const' or the last
# initializer of its initializer list
_PROCEDURE_HEADER_END_REGEXP = re.compile(r"(?:\)|\bconst)$")


def _procedure_bodies(lines):
    """(open, close) of the lines of the braces of the bodies of
    procedures: a block opened by '{' on its own line after the header of
    a procedure, not inside another procedure."""
    bodies = []
    blocks = []
    previous = ""
    for index, code in _code_lines(lines):
        for char in code:
            if char == "{":
                is_procedure = (
                    not any(is_body for is_body, _ in blocks) and
                    code == "{" and
                    _PROCEDURE_HEADER_END_REGEXP.search(previous) is not None)
                blocks.append((is_procedure, index))
            elif char == "}" and blocks:
                is_procedure, opening = blocks.pop()
                if is_procedure:
                    bodies.append((opening, index))
        previous = code
    return bodies


def _blank_lines_inside_procedures(lines):
    for opening, closing in _procedure_bodies(lines):
        for index in range(opening + 1, closing):
            if not lines[index].text.strip():
                yield index


def _check_blank(lines):
    for index in _blank_lines_inside_procedures(lines):
        yield index, "blank line inside a procedure"


def _fix_blank(lines):
    removed = set(_blank_lines_inside_procedures(lines))
    return [line for i, line in enumerate(lines) if i not in removed]


# Rule 'separation'

_SEPARATING_LINES = 2


def _procedure_separations(lines):
    """(close, next, endif) of the procedures at the top level followed by
    a comment: the indexes of the line of the brace closing the procedure
    and of the line starting the comment, and the index of '#endif' of a
    stub between them or None, if they aren't separated by two blank lines,
    '#endif' standing for one of them."""
    depth = 0
    depths = []
    for line in lines:
        depths.append(depth)
        depth += line.code.count("{") - line.code.count("}")
    for opening, closing in _procedure_bodies(lines):
        if depths[opening] != 0:
            continue
        index = closing + 1
        endif = None
        separating = 0
        while index < len(lines):
            text = lines[index].text.strip()
            if text == "#endif" and endif is None:
                endif = index
            elif text:
                break
            separating += 1
            index += 1
        if index == len(lines) or not lines[index].text.startswith("/*"):
            continue
        if separating != _SEPARATING_LINES or (
            endif is not None and endif != closing + 1
        ):
            yield closing, index, endif


def _check_separation(lines):
    for closing, _, _ in _procedure_separations(lines):
        yield closing, (
            "procedure not separated from the next comment by two blank "
            "lines")


def _fix_separation(lines):
    replaced = {}
    for closing, following, endif in _procedure_separations(lines):
        ending = lines[closing].ending
        separating = []
        if endif is not None:
            separating.append(lines[endif])
        while len(separating) < _SEPARATING_LINES:
            separating.append(_Line("", ending, ""))
        replaced[closing] = (following, separating)
    result = []
    index = 0
    while index < len(lines):
        result.append(lines[index])
        if index in replaced:
            following, separating = replaced[index]
            result.extend(separating)
            index = following
        else:
            index += 1
    return result


# Rule 'stubs'

_STUB_START = "#ifndef BLD_NATIVE"


def _stub_blank_lines(lines):
    """Indexes of the blank lines between the metadata comment of a stub and
    '#ifndef BLD_NATIVE', between it and the code of the stub and between
    the code and '#endif'. A stub is a block of '#ifndef BLD_NATIVE' whose
    code has no blank lines and no preprocessor directives."""
    for start, line in enumerate(lines):
        if line.text.strip() != _STUB_START:
            continue
        end = start + 1
        while end < len(lines) and not lines[end].text.lstrip().startswith(
            "#"
        ):
            end += 1
        if end == len(lines) or lines[end].text.strip() != "#endif":
            continue
        code = [
            index for index in range(start + 1, end)
            if lines[index].text.strip()]
        if not code or code[-1] - code[0] + 1 != len(code):
            continue
        blank = list(range(start + 1, code[0])) + list(
            range(code[-1] + 1, end))
        comment = start - 1
        while comment >= 0 and not lines[comment].text.strip():
            comment -= 1
        if comment >= 0 and lines[comment].text.strip() == "*/":
            blank = list(range(comment + 1, start)) + blank
        for index in blank:
            yield index


def _check_stubs(lines):
    for index in _stub_blank_lines(lines):
        yield index, "blank line in the lines of a stub"


def _fix_stubs(lines):
    removed = set(_stub_blank_lines(lines))
    return [line for i, line in enumerate(lines) if i not in removed]


def _check_newline(lines):
    if not lines:
        return
    if not lines[-1].ending:
        yield len(lines) - 1, "no newline at end of file"
    elif not lines[-1].text:
        yield len(lines) - 1, "trailing empty line at end of file"


def _fix_newline(lines):
    while lines and not lines[-1].text:
        lines.pop()
    if lines and not lines[-1].ending:
        ending = "\r\n" if any(line.ending == "\r\n" for line in lines) else "\n"
        lines[-1].ending = ending
    return lines


# Rule 'trailing'

def _check_trailing(lines):
    for index, line in enumerate(lines):
        if line.text != line.text.rstrip(" \t"):
            yield index, "trailing spaces"


def _fix_trailing(lines):
    for line in lines:
        line.text = line.text.rstrip(" \t")
    return lines


# Rule 'wrap'

# Binary operators followed by a space at the start of a line
_LEADING_OPERATOR_REGEXP = re.compile(
    r"(>>=?|<<=?|&&|\|\||[=!<>]=|[-+*/%|^&<>?])(?=[ \t])")
# Ends of lines after which a line starts a new statement or an operand:
# '*', '&', '-' and '+' at the start of an operand are unary operators
_OPERAND_START_ENDINGS = (";", "{", "}", ":", ",", "(", "=", "[")


# Rule 'length'

_MANGLING_PREFIX = "* VC++ mangling:"


def _check_length(lines):
    for index, line in enumerate(lines):
        if (
            len(line.text) > _MAX_LINE_LENGTH and
            not line.text.lstrip().startswith(_MANGLING_PREFIX)
        ):
            yield index, "line longer than {} characters".format(
                _MAX_LINE_LENGTH)


def _check_wrap(lines):
    """Lines starting with a binary operator which continue the expression
    of the previous line: the operator is at the end of the previous line by
    docs/code-style.md."""
    previous = None
    for index, line in enumerate(lines):
        code = line.code.strip()
        if not code:
            continue
        match = _LEADING_OPERATOR_REGEXP.match(code)
        if (
            match is not None and previous is not None and
            not previous.endswith(_OPERAND_START_ENDINGS)
        ):
            yield index, (
                "'{}' starts the line instead of ending the previous "
                "one".format(match.group(1)))
        previous = code
# Rule 'indent'

_LABEL_REGEXP = re.compile(r"^(case\b.*|default\s*):")
_ACCESS_REGEXP = re.compile(r"^(public|protected|private)\s*:")
_GOTO_LABEL_REGEXP = re.compile(r"^[A-Za-z_]\w*:(?!:)")
_EXTERN_C_REGEXP = re.compile(r'extern\s+"C"\s*(\{|$)')
# Ends of lines after which a line starts a new statement
_STATEMENT_ENDINGS = (";", "{", "}")


def _check_indent(lines):
    """Lines indented by 4 spaces for each level of braces. Braces of
    'extern "C"' don't indent, labels of switch indent their statements,
    a block after a label is at the level of the label. A continuation
    line of a statement is indented more, by a multiple of 4. Labels of
    goto, preprocessor directives and comments are not checked."""
    # Open braces: [kind, a label of switch seen inside]; kinds are
    # 'block', 'extern' (not indenting) and 'label' (a block after a label,
    # indented by the label)
    braces = []
    # The code and the text of the previous line of code
    previous = previous_text = None
    # Open parentheses: lines inside them continue a statement, e.g. the
    # parts of the header of 'for' after ';'
    parentheses = 0
    for index, line in enumerate(lines):
        code = line.code.strip()
        if code:
            indent = len(line.text) - len(line.text.lstrip(" \t"))
            expected = 4 * _indent_level(braces, code, previous)
            message = _indent_violation(
                line.text[:indent], indent, expected, code, previous,
                parentheses > 0)
            if message is not None:
                yield index, message
            if _LABEL_REGEXP.match(code) and braces:
                braces[-1][1] = True
        for c in line.code:
            if c == "{":
                # 'extern "C" {' or 'extern "C"' followed by '{'
                if _EXTERN_C_REGEXP.search(line.text) or (
                    code == "{" and previous_text is not None and
                    _EXTERN_C_REGEXP.search(previous_text)
                ):
                    kind = "extern"
                elif previous is not None and (
                    _LABEL_REGEXP.match(previous) and code == "{"
                ):
                    kind = "label"
                else:
                    kind = "block"
                braces.append([kind, False])
            elif c == "}" and braces:
                braces.pop()
            elif c == "(":
                parentheses += 1
            elif c == ")" and parentheses:
                parentheses -= 1
        if code:
            previous = code
            previous_text = line.text


def _indent_level(braces, code, previous):
    """Level of a line inside the open braces."""
    closing = code.startswith("}")
    count = len(braces) - 1 if closing else len(braces)
    level = 0
    for i in range(count):
        kind, has_label = braces[i]
        if kind == "block":
            level += 1
        is_innermost = i == count - 1
        if has_label and not (
            is_innermost and (
                _LABEL_REGEXP.match(code) or
                # The braces of a block after a label
                code == "{" and _LABEL_REGEXP.match(previous or "")
            )
        ):
            level += 1
    if closing and count < len(braces) and braces[count][0] == "label":
        # The closing brace of a block after a label is at its level
        level -= 1
    return level


def _indent_violation(
    leading, indent, expected, code, previous, in_parentheses
):
    if "\t" in leading:
        return "tab in indentation"
    if _ACCESS_REGEXP.match(code):
        if indent in (expected, expected - 4):
            return None
    elif _GOTO_LABEL_REGEXP.match(code) and not _LABEL_REGEXP.match(code):
        return None
    elif in_parentheses or previous is not None and not (
        previous.endswith(_STATEMENT_ENDINGS) or
        _ACCESS_REGEXP.match(previous) or
        _GOTO_LABEL_REGEXP.match(previous)
    ):
        # A continuation line of a statement
        if indent >= expected and indent % 4 == 0:
            return None
        return "continuation line indented by {} spaces, expected {} or " \
            "more by a multiple of 4".format(indent, expected)
    elif indent == expected:
        return None
    return "indented by {} spaces, expected {}".format(indent, expected)


# Rule 'once'

_PRAGMA_ONCE = "#pragma once"
_DIRECTIVE_REGEXP = re.compile(r"^\s*#\s*(?P<name>\w+)\s*(?P<argument>.*)$")


def _directive(line):
    """Name and argument of a preprocessor directive, without a comment."""
    match = _DIRECTIVE_REGEXP.match(line.text)
    if match is None:
        return None, None
    argument = re.sub(r"/\*.*?\*/|//.*$", "", match.group("argument"))
    return match.group("name"), argument.strip()


def _is_comment(line):
    """A line of a comment only: not blank, without code and directives."""
    return (
        line.text.strip() != "" and not line.code.strip() and
        _directive(line)[0] is None
    )


def _find_include_guard(lines):
    """Indexes of '#ifndef NAME', '#define NAME' and of the '#endif' closing
    the '#ifndef' if they enclose all code of the header (comments may
    precede the guard), else None."""
    indexes = [
        index for index, line in enumerate(lines)
        if line.text.strip() and not _is_comment(line)]
    if len(indexes) < 3:
        return None
    ifndef, define, endif = indexes[0], indexes[1], indexes[-1]
    name, macro = _directive(lines[ifndef])
    if name != "ifndef" or re.match(r"^\w+$", macro) is None:
        return None
    name, argument = _directive(lines[define])
    if name != "define" or argument.split(None, 1)[:1] != [macro]:
        return None
    # The '#endif' at the end closes the '#ifndef', not a nested '#if'
    depth = 0
    for index in range(ifndef, endif + 1):
        name, _ = _directive(lines[index])
        if name in ("if", "ifdef", "ifndef"):
            depth += 1
        elif name == "endif":
            depth -= 1
            if depth == 0 and index != endif:
                return None
    if depth != 0 or _directive(lines[endif])[0] != "endif":
        return None
    return ifndef, define, endif


def _check_once(lines):
    if not lines:
        yield 0, "empty header without '{}'".format(_PRAGMA_ONCE)
        return
    if lines[0].text.strip() == _PRAGMA_ONCE:
        if len(lines) > 1 and lines[1].text.strip():
            yield 1, "no blank line after '{}'".format(_PRAGMA_ONCE)
        return
    guard = _find_include_guard(lines)
    if guard is not None:
        yield guard[0], "include guard instead of '{}'".format(_PRAGMA_ONCE)
    else:
        yield 0, "the header doesn't start with '{}'".format(_PRAGMA_ONCE)


def _fix_once(lines):
    """Replace the include guard by '#pragma once' at the start: the lines
    of the guard are removed with the blank lines after '#ifndef' and
    '#define' and before '#endif'."""
    ending = "\r\n" if any(line.ending == "\r\n" for line in lines) else "\n"
    guard = _find_include_guard(lines)
    if guard is not None:
        ifndef, define, endif = guard
        removed = {ifndef, define, endif}
        for start in (ifndef, define):
            index = start + 1
            while index < len(lines) and not lines[index].text.strip():
                removed.add(index)
                index += 1
        index = endif - 1
        while index >= 0 and not lines[index].text.strip():
            removed.add(index)
            index -= 1
        lines = [
            line for index, line in enumerate(lines)
            if index not in removed]
    lines = [
        line for line in lines if line.text.strip() != _PRAGMA_ONCE]
    while lines and not lines[0].text.strip():
        lines.pop(0)
    while lines and not lines[-1].text.strip():
        lines.pop()
    if lines:
        lines[-1].ending = ending
    head = [_Line(_PRAGMA_ONCE, ending, " " * len(_PRAGMA_ONCE))]
    if lines:
        head.append(_Line("", ending, ""))
    return head + lines


# Rule 'label'

# A declaration: a type, a name and '=', '(', '[', ',' or ';', e.g.
# 'PRECT rect = ...', 'B_Vector v(a, b);', 'const char *name;'
_DECLARATION_REGEXP = re.compile(
    r"^(?:(?:const|unsigned|signed|static|struct|class)\s+)*"
    r"[A-Za-z_][\w:]*(?:\s*<[^;]*>)?"
    r"(?:\s+|\s*[*&]+\s*)(?:const\s+)?[*&]*\s*[A-Za-z_]\w*\s*[=(\[,;]")
# Statements starting with keywords, not declarations: 'return x;',
# 'delete p;'
_NOT_DECLARATION_KEYWORDS = (
    "return", "delete", "throw", "goto", "else", "case", "default", "new",
    "sizeof")


def _is_declaration(code):
    match = re.match(r"[A-Za-z_]\w*", code)
    if match is None or match.group(0) in _NOT_DECLARATION_KEYWORDS:
        return False
    return _DECLARATION_REGEXP.match(code) is not None


def _label_blocks(lines):
    """The blocks after labels of switch: (index of '{', index of '}',
    whether the block declares variables at its level)."""
    previous = None
    # Open braces: [index of a block after a label or None, declares]
    braces = []
    # Whether the next line of code starts a statement of the block
    statement_start = False
    for index, line in enumerate(lines):
        code = line.code.strip()
        if not code:
            continue
        if (
            braces and braces[-1][0] is not None and statement_start and
            _is_declaration(code)
        ):
            braces[-1][1] = True
        for c in line.code:
            if c == "{":
                is_label_block = (
                    code == "{" and previous is not None and
                    _LABEL_REGEXP.match(previous) is not None)
                braces.append([index if is_label_block else None, False])
            elif c == "}" and braces:
                start, declares = braces.pop()
                if start is not None:
                    yield start, index, declares
        statement_start = code.endswith(_STATEMENT_ENDINGS)
        previous = code


def _check_label(lines):
    for start, end, declares in _label_blocks(lines):
        if not declares:
            yield start, "braces of a label without declarations"


def _fix_label(lines):
    removed = set()
    for start, end, declares in _label_blocks(lines):
        # The braces on their own lines only, e.g. not '} while (x);'
        if not declares and lines[end].code.strip() == "}":
            removed.update((start, end))
    return [line for i, line in enumerate(lines) if i not in removed]


# Rule 'assign'

_MAX_LINE_LENGTH = 80
_INDENT = "    "
# The end of an assignment broken after '=': not '==', '<=', '>=' or '!='
_ASSIGNMENT_END_REGEXP = re.compile(r"(?<![=<>!])=$")
_CALL_START_REGEXP = re.compile(r"^[A-Za-z_][\w:.>\[\]-]*\($")


def _indentation(text):
    return text[:len(text) - len(text.lstrip(" "))]


def _assigned_calls(lines):
    """(assignment, call, end) of the assignments broken after '=' whose
    value is a call wrapped inside its brackets and 'x = Call(' fits."""
    for index, line in enumerate(lines[:-1]):
        code = line.code.rstrip()
        if _ASSIGNMENT_END_REGEXP.search(code) is None:
            continue
        call = lines[index + 1]
        indentation = _indentation(line.text)
        if (
            _CALL_START_REGEXP.match(call.code.strip()) is None or
            call.text.strip() != call.code.strip() or
            _indentation(call.text) != indentation + _INDENT or
            len(line.text.rstrip()) + 1 + len(call.text.strip()) >
            _MAX_LINE_LENGTH
        ):
            continue
        for end in range(index + 2, len(lines)):
            text = lines[end].text
            if text.strip() and not text.startswith(indentation + _INDENT):
                break
            if (
                _indentation(text) == indentation + _INDENT and
                text.strip().startswith(")")
            ):
                yield index, index + 1, end
                break


_ASSIGNED_CALL_START_REGEXP = re.compile(
    r"^(?P<target>.*[^=<>!+\-*/%&|^ ]) = "
    r"(?P<call>(?:new )?[A-Za-z_][\w:.>\[\]-]*\()$")


def _wrapped_assigned_calls(lines):
    """(assignment, end, call) of the assigned calls wrapped inside their
    brackets, 'x = Call(', which fit into the line after '='."""
    code_lines = _code_lines(lines)
    for k, (index, code) in enumerate(code_lines):
        match = _ASSIGNED_CALL_START_REGEXP.match(code)
        if match is None or k > 0 and not (
            code_lines[k - 1][1].endswith(_STATEMENT_START_ENDINGS) or
            code_lines[k - 1][1] in ("else", "do")
        ):
            continue
        line = lines[index]
        indentation = _indentation(line.text)
        if _has_comment(line.text):
            continue
        for end in range(index + 1, len(lines)):
            text = lines[end].text
            if (
                not text.strip() or not lines[end].code.strip() or
                _has_comment(text) or
                not text.startswith(indentation + _INDENT) and
                text.strip() != ");"
            ):
                break
            if _indentation(text) == indentation and text.strip() == ");":
                call = _join_parts(
                    [match.group("call")] +
                    [lines[i].text.strip() for i in range(index + 1, end)] +
                    [");"])
                if (
                    len(indentation + _INDENT + call) <= _MAX_LINE_LENGTH and
                    len(line.text.rstrip()) + len(call) - 1 >
                    _MAX_LINE_LENGTH
                ):
                    yield index, end, call
                break


def _check_assign(lines):
    for index, _, _ in _assigned_calls(lines):
        yield index, "assigned call broken after '=' while 'x = Call(' fits"
    for index, _, _ in _wrapped_assigned_calls(lines):
        yield index, (
            "assigned call wrapped inside its brackets while it fits after "
            "'='")


def _fix_assign(lines):
    lines = _fix_assigned_calls(lines)
    replaced = {}
    for index, end, call in _wrapped_assigned_calls(lines):
        line = lines[index]
        indentation = _indentation(line.text)
        length = len(_ASSIGNED_CALL_START_REGEXP.match(
            line.code.strip()).group("target"))
        texts = [
            indentation + line.text.strip()[:length] + " =",
            indentation + _INDENT + call]
        replaced[index] = (end, [
            _Line(text, line.ending, _strip_line(text, False, False)[0])
            for text in texts])
    result = []
    index = 0
    while index < len(lines):
        if index in replaced:
            end, new_lines = replaced[index]
            result.extend(new_lines)
            index = end + 1
        else:
            result.append(lines[index])
            index += 1
    return result


def _fix_assigned_calls(lines):
    removed = set()
    for index, call, end in _assigned_calls(lines):
        line = lines[index]
        value = lines[call].text.strip()
        line.text = line.text.rstrip() + " " + value
        line.code = line.code.rstrip() + " " + value
        removed.add(call)
        for i in range(call + 1, end + 1):
            if lines[i].text.strip():
                lines[i].text = lines[i].text[len(_INDENT):]
                lines[i].code = lines[i].code[len(_INDENT):]
    return [line for i, line in enumerate(lines) if i not in removed]


# Rule 'stream'

# A statement writing to a stream broken after '<<': 'mout <<'
_STREAM_END_REGEXP = re.compile(r"^[A-Za-z_][\w:.>\[\]-]* <<$")
_CALL_PREFIX_REGEXP = re.compile(r"^[A-Za-z_][\w:.>\[\]-]*\(")


def _closing_bracket(code, start):
    """Position of the bracket closing the one at the start."""
    depth = 0
    for i in range(start, len(code)):
        if code[i] in "([{":
            depth += 1
        elif code[i] in ")]}":
            depth -= 1
            if depth == 0:
                return i
    return None


def _streamed_calls(lines):
    """(stream, call, end) of the statements broken after '<<' whose
    written value is a call and 'mout << Call(' fits."""
    code_lines = _code_lines(lines)
    for k, (index, code) in enumerate(code_lines[:-1]):
        if _STREAM_END_REGEXP.match(code) is None or k > 0 and not (
            code_lines[k - 1][1].endswith(_STATEMENT_START_ENDINGS) or
            code_lines[k - 1][1] in ("else", "do")
        ):
            continue
        line = lines[index]
        call, value = code_lines[k + 1]
        indentation = _indentation(line.text)
        match = _CALL_PREFIX_REGEXP.match(value)
        if (
            call != index + 1 or match is None or
            _has_comment(line.text) or
            _indentation(lines[call].text) != indentation + _INDENT or
            len(line.text.rstrip()) + 1 + match.end() > _MAX_LINE_LENGTH
        ):
            continue
        for end in range(call, len(lines)):
            text = lines[end].text
            if end > call and (
                not lines[end].code.strip() or _has_comment(text) or
                not text.startswith(indentation + _INDENT)
            ):
                break
            if not lines[end].code.rstrip().endswith(";"):
                continue
            joined = _join_parts(
                [lines[i].code.strip() for i in range(call, end + 1)])
            if _closing_bracket(joined, match.end() - 1) == len(joined) - 2:
                yield index, call, end
            break


def _check_stream(lines):
    for index, _, _ in _streamed_calls(lines):
        yield index, (
            "call written to a stream broken after '<<' while "
            "'mout << Call(' fits")


def _fix_stream(lines):
    replaced = {}
    for index, call, end in _streamed_calls(lines):
        line = lines[index]
        indentation = _indentation(line.text)
        code = lines[call].code.strip()
        text = lines[call].text.strip()
        start = _CALL_PREFIX_REGEXP.match(code).end()
        head = line.text.rstrip() + " " + text[:start]
        if call == end:
            arguments = _split_parameters(code[start:-2], text[start:-2])
            texts = [head] + [
                indentation + _INDENT + argument +
                ("," if i < len(arguments) - 1 else "")
                for i, (_, argument) in enumerate(arguments)
            ] + [indentation + ");"]
        elif start == len(code):
            texts = [head] + [
                lines[i].text[len(_INDENT):] if lines[i].text.strip()
                else lines[i].text
                for i in range(call + 1, end + 1)]
        else:
            continue
        replaced[index] = (end, [
            _Line(text, line.ending, _strip_line(text, False, False)[0])
            for text in texts])
    result = []
    index = 0
    while index < len(lines):
        if index in replaced:
            end, new_lines = replaced[index]
            result.extend(new_lines)
            index = end + 1
        else:
            result.append(lines[index])
            index += 1
    return result


# Rule 'parameters'

_KEYWORDS_BEFORE_CALL = {
    "return", "new", "delete", "throw", "case", "else", "do", "sizeof",
    "goto", "typedef"}
_FUNCTION_START_REGEXP = re.compile(
    r"^(?P<prefix>(?:[A-Za-z_][\w:]*(?:[ \t]*<[^;()]*>)?[ \t*&]+)*)"
    r"(?P<name>~?[A-Za-z_]\w*(?:::~?[A-Za-z_]\w*)*)\((?P<rest>.*)$")
_TYPE_PART = (
    r"(?:(?:const|volatile|unsigned|signed|struct|class|enum)[ \t]+)*"
    r"[A-Za-z_][\w:]*(?:[ \t]*<[^;()]*>)?(?:[ \t]+const)?")
# A named parameter, 'const char *name', 'int values[3]', 'int x = 0' or
# 'int (*func)(void *arg)'
_NAMED_PARAMETER_REGEXP = re.compile(
    r"^" + _TYPE_PART +
    r"(?:[ \t]+[*&]*|[ \t]*[*&]+)(?:const[ \t]+)?[*&]*"
    r"(?:[A-Za-z_]\w*|\([ \t]*(?:\w+[ \t]+)?\*[ \t]*[A-Za-z_]\w*\)[ \t]*"
    r"\(.*\))(?:[ \t]*\[[^\]]*\])*(?:[ \t]*=.*)?$")
# A parameter without a name, 'const char *', 'int', '...'
_UNNAMED_PARAMETER_REGEXP = re.compile(
    r"^(?:" + _TYPE_PART + r"(?:[ \t]*[*&]+(?:[ \t]*const)?)*|\.\.\.)$")


def _split_parameters(code, text):
    """Elements of a list separated by commas outside brackets, taken from
    the text by the positions of the code."""
    parameters = []
    depth = 0
    start = 0
    for i, char in enumerate(code):
        if char in "([{":
            depth += 1
        elif char in ")]}":
            depth -= 1
        elif char == "," and depth == 0:
            parameters.append((code[start:i].strip(), text[start:i].strip()))
            start = i + 1
    parameters.append((code[start:].strip(), text[start:].strip()))
    return parameters


def _are_parameters(parameters):
    """Whether the elements of a list declare parameters, not arguments:
    each one is a parameter and one of them at least is told from an
    expression, it has a name, '*', '&' or a type of several words."""
    return all(
        _NAMED_PARAMETER_REGEXP.match(parameter) or
        _UNNAMED_PARAMETER_REGEXP.match(parameter)
        for parameter in parameters) and any(
        _NAMED_PARAMETER_REGEXP.match(parameter) or
        re.search(r"[*&\s]", parameter)
        for parameter in parameters)


def _parameter_lists(lines):
    """(first, last, header, parameters, rest) of the headers of
    definitions and of the declarations of functions whose parameters are
    wrapped into several lines: 'header(' starts the first line, ')rest'
    ends the last one, the parameters are taken from the text."""
    code_lines = _code_lines(lines)
    for k, (first, code) in enumerate(code_lines):
        match = _FUNCTION_START_REGEXP.match(code)
        if match is None or k > 0 and not (
            code_lines[k - 1][1].endswith(_STATEMENT_START_ENDINGS) or
            code_lines[k - 1][1] in ("else", "do")
        ):
            continue
        words = re.findall(r"\w+", match.group("prefix"))
        if words and words[0] in _KEYWORDS_BEFORE_CALL:
            continue
        line = lines[first]
        start = line.code.index(code) + match.start("rest")
        codes, texts = [line.code[start:]], [line.text[start:]]
        depth = 1
        last = first
        end = None
        while end is None:
            for i, char in enumerate(codes[-1]):
                if char in "([{":
                    depth += 1
                elif char in ")]}":
                    depth -= 1
                    if depth == 0:
                        end = i
                        break
            if end is not None:
                break
            last += 1
            if last >= len(lines) or (
                lines[last].text.strip() and not lines[last].code.strip()
            ):
                break
            codes.append(lines[last].code)
            texts.append(lines[last].text)
        if end is None or last == first:
            continue
        rest = texts[-1][end + 1:].rstrip()
        codes[-1], texts[-1] = codes[-1][:end], texts[-1][:end]
        parameters = _split_parameters(" ".join(codes), " ".join(texts))
        if parameters == [("", "")] or not _are_parameters(
            [code for code, _ in parameters]
        ):
            continue
        header = line.text[line.code.index(code):start - 1]
        yield first, last, header, [text for _, text in parameters], rest


def _is_parameter_list_wrapped(lines, first, last, parameters):
    """Whether the parameters are on separate lines between the header and
    ')': each line holds one parameter followed by ',', except the last
    one."""
    codes = [lines[i].code.strip() for i in range(first + 1, last)]
    return (
        lines[first].code.rstrip().endswith("(") and
        lines[last].code.strip().startswith(")") and
        len(codes) == len(parameters) and
        all(code.endswith(",") for code in codes[:-1]) and
        not codes[-1].endswith(",") and
        all(
            len(_split_parameters(code.rstrip(","), code)) == 1
            for code in codes)
    )


def _check_parameters(lines):
    for first, last, _, parameters, _ in _parameter_lists(lines):
        if not _is_parameter_list_wrapped(lines, first, last, parameters):
            yield first, (
                "wrapped parameters are not on separate lines followed by "
                "')' on its own line")


def _fix_parameters(lines):
    replaced = {}
    for first, last, header, parameters, rest in _parameter_lists(lines):
        if _is_parameter_list_wrapped(lines, first, last, parameters) or any(
            _has_comment(line.text) for line in lines[first:last + 1]
        ):
            continue
        indentation = _indentation(lines[first].text)
        texts = (
            [indentation + header + "("] +
            [
                indentation + _INDENT + parameter +
                ("," if i < len(parameters) - 1 else "")
                for i, parameter in enumerate(parameters)] +
            [indentation + ")" + rest])
        replaced[first] = (last, [
            _Line(
                text, lines[first].ending, _strip_line(text, False, False)[0])
            for text in texts])
    result = []
    index = 0
    while index < len(lines):
        if index in replaced:
            last, new_lines = replaced[index]
            result.extend(new_lines)
            index = last + 1
        else:
            result.append(lines[index])
            index += 1
    return result


# Rule 'string'

_STRING_START_REGEXP = re.compile(r'^L?"')


def _code_lines(lines):
    return [
        (index, line.code.strip()) for index, line in enumerate(lines)
        if line.code.strip()]


def _check_string(lines):
    """Parts of a string literal split into several lines. The parts of a
    literal starting on its own line after '=' are at one level, the
    continuation parts of other literals are indented once more than the
    line of the first part."""
    code_lines = _code_lines(lines)
    i = 0
    while i < len(code_lines) - 1:
        first, code = code_lines[i]
        if not (
            code.endswith('"') and
            _STRING_START_REGEXP.match(code_lines[i + 1][1])
        ):
            i += 1
            continue
        expected = len(_indentation(lines[first].text))
        if not (
            _STRING_START_REGEXP.match(code) and i > 0 and
            _ASSIGNMENT_END_REGEXP.search(code_lines[i - 1][1])
        ):
            expected += len(_INDENT)
        while (
            i < len(code_lines) - 1 and code_lines[i][1].endswith('"') and
            _STRING_START_REGEXP.match(code_lines[i + 1][1])
        ):
            i += 1
            index = code_lines[i][0]
            indent = len(_indentation(lines[index].text))
            if indent != expected:
                yield index, (
                    "part of a split string literal indented by {} spaces, "
                    "expected {}".format(indent, expected))
        i += 1


# Rule 'join'

# Ends of lines after which a line continues an expression or a list in
# brackets: '(', ',', '=' of an assignment and binary operators
_WRAP_END_REGEXP = re.compile(r"(?:[(\[,=&|+*/%^?<-]|(?<!-)>)$")
# Ends of lines after which a line starts a statement
_STATEMENT_START_ENDINGS = (";", "{", "}", ":", ")")
_LITERAL_REGEXP = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'')


def _has_comment(text):
    text = _LITERAL_REGEXP.sub("", text)
    return "//" in text or "/*" in text or "*/" in text


def _join_parts(parts):
    """Parts of wrapped lines joined into one line: without spaces after
    '(' and '[' and before ')' and ']'."""
    joined = parts[0]
    for part in parts[1:]:
        if joined.endswith(("(", "[")) or part.startswith((")", "]")):
            joined += part
        else:
            joined += " " + part
    return joined


def _bracket_depth(code):
    """The number of brackets opened by the code and not closed by it."""
    return (
        code.count("(") + code.count("[") - code.count(")") - code.count("]"))


def _wrapped_statements(lines):
    """(first, last, joined) of the statements and headers wrapped into
    several lines which fit into one line: the lines after the first one
    continue an expression or a list in brackets."""
    code_lines = _code_lines(lines)
    k = 0
    while k < len(code_lines):
        start = k
        # A line inside brackets not closed yet continues the statement:
        # the parts of a wrapped header of 'for' end with ';'
        depth = _bracket_depth(code_lines[k][1])
        while k + 1 < len(code_lines) and (
            depth > 0 or
            _WRAP_END_REGEXP.search(code_lines[k][1]) or
            code_lines[k + 1][1].startswith((")", "]"))
        ):
            k += 1
            depth += _bracket_depth(code_lines[k][1])
        first, last = code_lines[start][0], code_lines[k][0]
        k += 1
        if (
            first == last or
            not code_lines[k - 1][1].endswith((";", ")")) or
            start > 0 and not (
                code_lines[start - 1][1].endswith(_STATEMENT_START_ENDINGS) or
                code_lines[start - 1][1] in ("else", "do")
            ) or
            # Initializers of an initializer list are on their own lines
            start > 0 and code_lines[start - 1][1] == ":" or
            any(
                not line.text.strip() or not line.code.strip() or
                line.code.strip().startswith(("{", "}")) or
                _has_comment(line.text)
                for line in lines[first:last + 1])
        ):
            continue
        joined = _indentation(lines[first].text) + _join_parts(
            [line.text.strip() for line in lines[first:last + 1]])
        if len(joined) <= _MAX_LINE_LENGTH:
            yield first, last, joined


def _check_join(lines):
    for first, _, _ in _wrapped_statements(lines):
        yield first, "wrapped statement fits into a line"


def _fix_join(lines):
    removed = set()
    for first, last, joined in _wrapped_statements(lines):
        line = lines[first]
        line.text = joined
        line.code = _strip_line(joined, False, False)[0]
        removed.update(range(first + 1, last + 1))
    return [line for i, line in enumerate(lines) if i not in removed]


# Rule 'void'

# '(void)' after a name, a declarator in brackets or a template: a list of
# parameters, not a cast '(void)x' after a keyword
_VOID_PARAMETERS_REGEXP = re.compile(
    r"(?P<before>\w+|[)\]>])[ \t]*\((?P<void>[ \t]*void[ \t]*)\)")
_NOT_DECLARATOR_KEYWORDS = {
    "return", "case", "sizeof", "delete", "throw", "else", "do", "new",
}


def _void_parameters(line):
    for match in _VOID_PARAMETERS_REGEXP.finditer(line.code):
        if match.group("before") not in _NOT_DECLARATOR_KEYWORDS:
            yield match


def _check_void(lines):
    for index, line in enumerate(lines):
        for match in _void_parameters(line):
            yield index, "'(void)' as an empty list of parameters"


def _fix_void(lines):
    for line in lines:
        for match in reversed(list(_void_parameters(line))):
            start, end = match.span("void")
            line.text = line.text[:start] + line.text[end:]
            line.code = line.code[:start] + line.code[end:]
    return lines


# Rule 'nullptr'

_NULL_REGEXP = re.compile(r"\bNULL\b")


def _check_nullptr(lines):
    for index, line in enumerate(lines):
        if _NULL_REGEXP.search(line.code):
            yield index, "NULL instead of nullptr"


def _fix_nullptr(lines):
    for line in lines:
        matches = list(_NULL_REGEXP.finditer(line.code))
        for match in reversed(matches):
            line.text = (
                line.text[:match.start()] + "nullptr" +
                line.text[match.end():])
        if matches:
            line.code = _NULL_REGEXP.sub("nullptr", line.code)
    return lines


_CHECKS = {
    "pointer": _check_pointer,
    "braces": _check_braces,
    "body": _check_body,
    "blank": _check_blank,
    "separation": _check_separation,
    "stubs": _check_stubs,
    "newline": _check_newline,
    "trailing": _check_trailing,
    "length": _check_length,
    "wrap": _check_wrap,
    "indent": _check_indent,
    "once": _check_once,
    "label": _check_label,
    "assign": _check_assign,
    "stream": _check_stream,
    "string": _check_string,
    "join": _check_join,
    "void": _check_void,
    "nullptr": _check_nullptr,
    "parameters": _check_parameters,
}
_FIXES = {
    "pointer": _fix_pointer,
    "braces": _fix_braces,
    "body": _fix_body,
    "blank": _fix_blank,
    "separation": _fix_separation,
    "stubs": _fix_stubs,
    "newline": _fix_newline,
    "trailing": _fix_trailing,
    "once": _fix_once,
    "label": _fix_label,
    "assign": _fix_assign,
    "stream": _fix_stream,
    "join": _fix_join,
    "void": _fix_void,
    "nullptr": _fix_nullptr,
    "parameters": _fix_parameters,
}


def _is_rule_applied(rule, rel_path):
    """Whether the rule is applied to the file: 'once' only to headers,
    'void' and 'nullptr' not to C sources."""
    if rule in ("void", "nullptr"):
        return not rel_path.lower().endswith(".c")
    if rule != "once":
        return True
    return (
        rel_path.lower().endswith(".h") and
        rel_path not in REPEATED_HEADERS
    )


def _is_ignored(rel_path):
    parts = rel_path.split("/")
    if any(name in parts[:-1] for name in IGNORED_DIRECTORY_NAMES):
        return True
    return any(
        rel_path == ignored or rel_path.startswith(ignored + "/")
        for ignored in IGNORED_PATHS)


def _source_files(paths):
    if not paths:
        paths = [os.path.join(ROOT, "src")]
    for path in paths:
        if os.path.isfile(path):
            yield path
            continue
        for dirpath, dirs, files in os.walk(path):
            dirs.sort()
            for name in sorted(files):
                if not name.lower().endswith(SOURCE_EXTENSIONS):
                    continue
                file_path = os.path.join(dirpath, name)
                if _is_ignored(_relative(file_path)):
                    continue
                yield file_path


def _relative(path):
    return os.path.relpath(os.path.abspath(path), ROOT).replace(os.sep, "/")


def check(rules, paths, github):
    """Check the rules one after another: violations of each rule are printed
    together, followed by the number of violations of the rule. A failure of
    one rule doesn't stop checking of other rules."""
    files = [(path, _read_lines(path)) for path in _source_files(paths)]
    all_passed = True
    for rule in rules:
        if github:
            print("::group::{}".format(rule))
        num_violations = 0
        error = None
        try:
            for path, lines in files:
                if not _is_rule_applied(rule, _relative(path)):
                    continue
                for index, message in _CHECKS[rule](lines):
                    num_violations += 1
                    _print_violation(
                        _relative(path), index + 1, rule, message, github)
        except Exception:
            error = traceback.format_exc()
            print(error, end="")
        if github:
            print("::endgroup::")
        if error is not None:
            all_passed = False
            if github:
                print("::error title={}::rule failed: {}".format(
                    rule, error.strip().splitlines()[-1]))
            print("{}: failed".format(rule))
            continue
        if num_violations:
            all_passed = False
        print("{}: {} violation(s)".format(rule, num_violations))
    return all_passed


def _print_violation(rel_path, line_number, rule, message, github):
    if github:
        print("::error file={},line={},title={}::{}".format(
            rel_path, line_number, rule, message))
    else:
        print("{}:{}: [{}] {}".format(rel_path, line_number, rule, message))


def fix(rule, paths):
    num_files = 0
    for path in _source_files(paths):
        if not _is_rule_applied(rule, _relative(path)):
            continue
        lines = _read_lines(path)
        if not list(_CHECKS[rule](lines)):
            continue
        _write_lines(path, _FIXES[rule](lines))
        num_files += 1
        remaining = list(_CHECKS[rule](_read_lines(path)))
        for index, message in remaining:
            print("{}:{}: [{}] not fixed: {}".format(
                _relative(path), index + 1, rule, message))
    print("{}: fixed {} file(s)".format(rule, num_files))


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("command", choices=("check", "fix"))
    parser.add_argument("--rule", choices=RULES)
    parser.add_argument(
        "--github", action="store_true",
        help="print violations as GitHub Actions annotations")
    parser.add_argument("paths", nargs="*")
    args = parser.parse_args()
    if args.command == "fix":
        if args.rule is None:
            parser.error("fix applies one rule, --rule is required")
        if args.rule not in _FIXES:
            parser.error("the rule {} is only checked".format(args.rule))
        fix(args.rule, args.paths)
        return 0
    rules = [args.rule] if args.rule else list(RULES)
    return 0 if check(rules, args.paths, args.github) else 1


if __name__ == "__main__":
    sys.exit(main())
