"""Encode the V1 graph and exact binary32 weights in UTF-8 CJK literals."""
import argparse
import base64
from pathlib import Path
import re
import struct

ROOT = Path(__file__).resolve().parents[1]
BASE = 0x4E00


def literal(values, width):
    buffer = bits = 0
    chars = []
    for value in values:
        if not 0 <= value < 1 << width:
            raise ValueError("Value does not fit the packed word")
        buffer |= value << bits
        bits += width
        while bits >= 14:
            chars.append(chr(BASE + (buffer & 16383)))
            buffer >>= 14
            bits -= 14
    if bits:
        chars.append(chr(BASE + buffer))
    return "\n".join('    u"' + "".join(chars[i:i+128]) + '"' for i in range(0,len(chars),128))


READER = """// A UTF-16 code unit here is one CJK ideograph containing fourteen payload bits.
struct Packed14Reader {
    const char16_t* next;
    std::uint64_t buffer = 0;
    unsigned available = 0;
    std::uint32_t read(unsigned width) {
        while (available < width) {
            buffer |= std::uint64_t(*next++ - 0x4e00u) << available;
            available += 14;
        }
        auto result = std::uint32_t(buffer & ((std::uint64_t(1) << width)-1));
        buffer >>= width;
        available -= width;
        return result;
    }
};"""


def replace_once(text, regex, value):
    new_text, count = re.subn(regex, lambda _:value, text, flags=re.S)
    if count != 1:
        raise ValueError(f"Expected a unique match for {regex[:60]}, got {count}")
    return new_text


def pack(text):
    graph_pattern = r'inline constexpr char kPackedSynapses\[\] =\s*((?:"[0-9a-f]+"\s*)+);'
    graph = re.search(graph_pattern,text)
    hex_data = "".join(re.findall(r'"([0-9a-f]+)"',graph[1]))
    edge_count = int(re.search(r'kSynapses = (\d+);',text)[1])
    if len(hex_data) != 6*edge_count:
        raise ValueError("Incomplete source graph")
    edges = (int(hex_data[i:i+6],16) for i in range(0,len(hex_data),6))
    text = replace_once(text, graph_pattern, "inline constexpr char16_t kPackedSynapses[] =\n"+literal(edges,21)+";")
    text = replace_once(text, r'inline constexpr int kPackedLength = .*?;\s*static_assert\(kPackedLength.*?;',
                        'static_assert(sizeof(kPackedSynapses)/sizeof(char16_t)-1 == (21*kSynapses+13)/14);')
    text = replace_once(text, r'inline int hexDigit\(char c\) \{[^}]+\}', READER)
    text = replace_once(text, r'for \(int index = 0; index < kSynapses; \+\+index\) \{\s*const char\* digits.*?hexDigit\(digits\[d\]\)\);',
                        'Packed14Reader reader{kPackedSynapses};\n        for (int index = 0; index < kSynapses; ++index) {\n            const auto packed = reader.read(21);')
    weights_pattern = r'constexpr char encoded\[\] =\s*((?:"[A-Za-z0-9+/=]+"\s*)+);'
    original = "".join(re.findall(r'"([^"]+)"',re.search(weights_pattern,text)[1]))
    payload = base64.b64decode(original,validate=True)
    count = int(re.search(r'inline const std::array<float,(\d+)>& weights',text)[1])
    if len(payload) != 4*count:
        raise ValueError("Incomplete weight data")
    words = (word for (word,) in struct.iter_unpack("<I",payload))
    text = replace_once(text, weights_pattern, "constexpr char16_t encoded[] =\n"+literal(words,32)
                        + f';\nstatic_assert(sizeof(encoded)/sizeof(char16_t)-1 == (32*{count}+13)/14);')
    text = replace_once(text,r'unsigned buffer = 0, bits = 0, byte_index = 0;.*?\n        return out;',
                        """fly::Packed14Reader reader{encoded};
        for (float& value : out) {
            const auto word = reader.read(32);
            std::memcpy(&value, &word, sizeof(value));
        }
        return out;""")
    return text


if __name__=="__main__":
    ap=argparse.ArgumentParser()
    ap.add_argument("--source",type=Path,default=ROOT/"player.cpp")
    ap.add_argument("--output",type=Path,default=ROOT/"player-packed.cpp")
    args=ap.parse_args()
    if args.source.resolve()==args.output.resolve():
        raise ValueError("Use a separate path for the packed source")
    source=pack(args.source.read_text(encoding="utf-8"))
    encoded=source.encode("utf-8")
    if len(source)>262144 or len(encoded)>1048576:
        raise ValueError("Official source limits exceeded")
    args.output.write_bytes(encoded)
    print(f"{len(source)} characters, {len(encoded)} UTF-8 bytes")
