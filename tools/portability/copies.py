"""Tells equiv.py when two functions are exact copies, so that one check can stand for both.

Many effect overlays hold the same function at another address. Two functions count as copies only
when the original's instructions, the C after preprocessing and the C's compiled code are all the
same, apart from the overlay's own addresses and names. Each key below is a tuple to compare, or
raises Differs when the function can't be compared this way, and then it gets its own check.

The overlay's own symbols are numbered from the asm: functions in the order the asm first uses
them, data by the distance from the first data symbol it uses. The C uses the same numbers, so C
that swaps two globals the asm doesn't swap isn't a copy.
"""
import re


class Differs(Exception):
    """The function can't be told to be a copy of another, so it needs a check of its own."""


class Symbols:
    """Names for a binary's symbols that are the same in each overlay holding a copy.

    symbols: every name and its address. own: the (start, end) range the binary itself loads at.
    code: its (start, end) ranges of rodata and text. functions: the addresses of its functions."""

    def __init__(self, func, symbols, own, code, functions):
        self.symbols = symbols
        self.own = own
        self.code = code
        self.functions = functions
        self.numbers = {symbols[func]: 0}
        self.data = None

    def name(self, symbol, in_asm=False):
        address = self.symbols[symbol]
        if not self.own[0] <= address < self.own[1]:
            return "%s@%08X" % (symbol, address)
        if address in self.functions:
            if in_asm:
                self.numbers.setdefault(address, len(self.numbers))
            if address in self.numbers:
                return "@F%d" % self.numbers[address]
        elif any(start <= address < end for start, end in self.code):
            raise Differs("uses the overlay's own rodata at %s" % symbol)
        else:
            if in_asm and self.data is None:
                self.data = address
            if self.data is not None:
                return "@D%+d" % (address - self.data)
        return "%s@%08X" % (symbol, address)


ASM_LINE = re.compile(r"^[ \t]*/\* [0-9A-Fa-f]+ ([0-9A-Fa-f]{8}) [0-9A-Fa-f]{8} \*/[ \t]+(\S+)[ \t]*(.*?)[ \t]*(?:/\*.*)?$",
                      re.M)
ASM_SYMBOL = re.compile(r"%(hi|lo)\((\w+)(?:\s*([+-])\s*(\w+))?\)")


def asm_key(text, start, words, symbols):
    """The key of the original: its words as linked, at start, with each address the split asm
    names replaced by the symbol's name. Also returns the names of the functions it calls."""
    lines = {int(m.group(1), 16): (m.group(2), m.group(3)) for m in ASM_LINE.finditer(text)}
    if start not in lines:
        raise Differs("the split asm isn't at the function's address")
    key, calls = [], []
    for i, word in enumerate(words):
        mnemonic, operands = lines.get(start + 4 * i, ("", ""))
        ref = ASM_SYMBOL.search(operands)
        if ref:
            half, symbol, sign, offset = ref.groups()
            if symbol not in symbols.symbols:
                raise Differs("%s has no address" % symbol)
            offset = int(offset, 0) * (-1 if sign == "-" else 1) if offset else 0
            value = symbols.symbols[symbol] + offset
            if word & 0xFFFF != ((value + 0x8000) >> 16 if half == "hi" else value) & 0xFFFF:
                raise Differs("the split asm and the build differ")
            key.append((word >> 16, half, symbols.name(symbol, True), offset))
        elif mnemonic in ("j", "jal"):
            target = start & 0xF0000000 | (word & 0x3FFFFFF) << 2
            if start <= target < start + 4 * len(words):
                key.append((mnemonic, target - start))
                continue
            if symbols.symbols.get(operands) != target:
                raise Differs("the split asm and the build differ")
            calls.append(operands)
            key.append((mnemonic, symbols.name(operands, True)))
        elif word >> 26 in (2, 3):
            raise Differs("a jump the split asm doesn't name")
        else:
            key.append(word)
    return tuple(key), calls


TOKEN = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[A-Za-z_]\w*|\.?\d[\w.]*'
                   r'|<<=|>>=|\.\.\.|->|\+\+|--|<<|>>|&&|\|\||[-+*/%&|^=!<>]=|\S')
IDENTIFIER = re.compile(r"[A-Za-z_]\w*$")
KEYWORDS = set("auto break case char const continue default do double else enum extern float for goto if int "
               "long register return short signed sizeof static struct switch typedef union unsigned void "
               "volatile while".split())


def items(text):
    """The declarations and definitions at the top level of preprocessed C, each a list of tokens."""
    out, item, depth = [], [], 0
    for token in TOKEN.findall(re.sub(r"^#.*$", "", text, flags=re.M)):
        body = token == "{" and depth == 0 and item[-1:] == [")"]
        if body:
            in_function = True
        elif not item:
            in_function = False
        item.append(token)
        depth += (token in "({[") - (token in ")}]")
        if depth == 0 and (token == ";" or token == "}" and in_function):
            if item != [";"]:
                out.append(item)
            item = []
    if item:
        raise Differs("the preprocessed C doesn't end at the top level")
    return out


def declared(item):
    """The names an item declares: functions, variables, types, tags and enum constants."""
    out, stack = set(), []
    for i, token in enumerate(item):
        before, after = item[i - 1] if i else "", item[i + 1] if i + 1 < len(item) else ""
        if token in "({[":
            stack.append("enum" if token == "{" and "enum" in item[max(0, i - 2):i] else token)
        elif token in ")}]":
            stack.pop()
        elif IDENTIFIER.match(token) and token not in KEYWORDS:
            if before in ("struct", "union", "enum") and after in ("{", ";"):
                out.add(token)
            elif stack == ["enum"] and before in ("{", ","):
                out.add(token)
            elif not stack and after in (",", ";", "=", "[", "("):
                out.add(token)
            elif stack == ["("] and before == "*" and after in (")", "[", "("):
                k = i - 1
                while item[k] == "*":
                    k -= 1
                if item[k] == "(":  # (*name), a pointer to a function or an array
                    out.add(token)
    return out


def c_key(text, func, calls, symbols):
    """The key of the C: the function and everything it uses, from the preprocessed file: the types,
    globals and prototypes it names, the bodies of the functions it calls where the file has them,
    and whatever those use in turn. calls: the functions the original calls."""
    parsed = [(item, declared(item)) for item in items(text)]
    where = {}
    for i, (_, names) in enumerate(parsed):
        for name in names:
            where.setdefault(name, []).append(i)
    if func not in where:
        raise Differs("%s isn't in the preprocessed C" % func)
    used = {i for i, (_, names) in enumerate(parsed) if not names}  # what isn't understood goes in every key
    todo, done = [func] + list(calls), set()
    todo += [token for i in used for token in parsed[i][0]]
    while todo:
        name = todo.pop()
        if name in done:
            continue
        done.add(name)
        for i in where.get(name, []):
            used.add(i)
            todo += [token for token in parsed[i][0] if token in where]
    return tuple(symbols.name(token) if token in symbols.symbols else token
                 for i in sorted(used) for token in parsed[i][0])


INSTRUCTION = re.compile(r"^\s*([0-9a-f]+):\t([0-9a-f]{8}) ")
RELOCATION = re.compile(r"^\s*([0-9a-f]+): (R_MIPS_\w+)\t(\S+)$")


def object_key(listing, func, offsets, symbols):
    """The key of the C's compiled code, from `objdump -drz -j .text`. offsets: where each function
    of the object starts in its .text."""
    start = offsets[func]
    end = min((v for v in offsets.values() if v > start), default=1 << 32)
    words, relocations = {}, {}
    for line in listing.splitlines():
        m = INSTRUCTION.match(line)
        if m:
            words[int(m.group(1), 16)] = int(m.group(2), 16)
        m = RELOCATION.match(line)
        if m:
            relocations[int(m.group(1), 16)] = m.group(2), m.group(3)
    key = []
    for at in sorted(a for a in words if start <= a < end):
        word = words[at]
        if at not in relocations:
            key.append(word)
            continue
        kind, symbol = relocations[at]
        if symbol == ".text" and kind == "R_MIPS_26":
            target = (word & 0x3FFFFFF) << 2
            if start <= target < end:
                key.append((word >> 26, target - start))
                continue
            symbol = next((k for k, v in offsets.items() if v == target), None)
            word &= ~0x3FFFFFF
        if symbol not in symbols.symbols:
            raise Differs("the compiled C uses its file's own data or a symbol with no address")
        key.append((word, kind, symbols.name(symbol)))
    if not key:
        raise Differs("%s has no compiled code" % func)
    return tuple(key)
