"""Submission-only compression for V5's three packed tables and repeated C++ tokens."""
from collections import Counter
import re
from string import ascii_letters

from v4.pack import LEX

TABLE = re.compile(r'char16_t (\w+)\[\] =\s*((?:u"[\u4e00-\u8dff]+"\s*)+);')
DECODER = """template<unsigned N> struct FwTable{
char16_t cells[N+1]{};
constexpr operator const char16_t*()const{return cells;}
};
template<unsigned N,unsigned K> constexpr FwTable<N> fwDecode(const char32_t* p,const char16_t* dict){
FwTable<N> out{};unsigned long long buf=0;unsigned bits=0;
auto read=[&](unsigned n){if(bits<n){unsigned c=*p++-65536;buf=(buf<<19)|((c>>16)*65534+(c&65535));bits+=19;}
bits-=n;return unsigned(buf>>bits)&((1u<<n)-1);};
for(unsigned i=0;i<N;++i){if(K && read(1))out.cells[i]=dict[read(K)];else out.cells[i]=char16_t(19968+read(14));}
return out;}
"""


def encode_table(match):
    name, parts = match.groups()
    values = "".join(re.findall(r'u"([^"]+)"', parts))
    frequent = Counter(values).most_common(128)
    candidates = []
    for k in range(8):
        alphabet = "".join(c for c, _ in frequent[:1 << k]) if k else ""
        if k and len(alphabet) < 1 << k:
            continue
        codes = {c: "1" + format(i, f"0{k}b") for i, c in enumerate(alphabet)}
        stream = "".join(codes.get(c, ("0" if k else "") + format(ord(c)-19968, "014b")) for c in values)
        packed = []
        for offset in range(0, len(stream), 19):
            word = int(stream[offset:offset+19].ljust(19, "0"), 2)
            plane, low = divmod(word, 65534)
            packed.append(chr(65536 + plane*65536 + low))
        candidates.append(f'auto {name}=fwDecode<{len(values)},{k}>(U"{"".join(packed)}",u"{alphabet}");')
    return min(candidates, key=len)


def pack_tables(source):
    source, count = TABLE.subn(encode_table, source)
    if count != 3:
        raise ValueError(f"Expected three model tables, found {count}")
    return DECODER + source


def pack_logic(source):
    # Expand aliases back to the original tokens before C++ parsing. Preserve literals,
    # directives and their line boundaries. Only emit definitions with a net saving.
    protected = []
    def hide(match):
        protected.append(match[0])
        return f"@{len(protected)-1}@"
    masked = LEX.sub(hide, source)
    masked = re.sub(r"(?m)^\s*#[^\n]*", hide, masked)
    words = re.compile(r"\b[A-Za-z_][A-Za-z_0-9]*\b")
    counts = Counter(words.findall(masked))
    aliases = {}
    definitions = []
    names = (f"Q{a}{b}" for a in ascii_letters for b in ascii_letters)
    for word, n in sorted(counts.items(), key=lambda item: -item[1]*(len(item[0])-3)):
        if n*(len(word)-3) <= len(word)+13:
            continue
        alias = next(names)
        if alias in source:
            continue
        aliases[word] = alias
        definitions.append(f"#define {alias} {word}\n")
    masked = words.sub(lambda m: aliases.get(m[0], m[0]), masked)
    # Directive placeholders may themselves contain previously protected literals.
    for _ in range(2):
        masked = re.sub(r"@(\d+)@", lambda m: protected[int(m[1])], masked)
    return "".join(definitions) + masked
