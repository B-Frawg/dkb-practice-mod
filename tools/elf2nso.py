import struct, sys, hashlib

src, dst = sys.argv[1], sys.argv[2]
e = open(src, 'rb').read()
assert e[:4] == b'\x7fELF'
shoff, = struct.unpack_from('<Q', e, 0x28)
shentsize, shnum, shstrndx = struct.unpack_from('<HHH', e, 0x3A)
secs = []
for i in range(shnum):
    nm, typ, flags, addr, off, size, link, info, align, entsz = struct.unpack_from('<IIQQQQIIQQ', e, shoff + i * shentsize)
    secs.append(dict(nm=nm, typ=typ, flags=flags, addr=addr, off=off, size=size))
shstr = secs[shstrndx]
for s in secs:
    s['name'] = e[shstr['off'] + s['nm']: e.index(b'\0', shstr['off'] + s['nm'])].decode()

symtab = next(s for s in secs if s['typ'] == 2)
link = struct.unpack_from('<I', e, shoff + secs.index(symtab) * shentsize + 0x28)[0]
strtab = secs[link]
syms = {}
for i in range(symtab['size'] // 24):
    nm, info, other, shndx, val, size = struct.unpack_from('<IBBHQQ', e, symtab['off'] + i * 24)
    n = e[strtab['off'] + nm: e.index(b'\0', strtab['off'] + nm)].decode()
    syms[n] = val

text_lo, text_hi = syms['__text_start'], syms['__text_end']
ro_lo, ro_hi = syms['__ro_start'], syms['__ro_end']
data_lo, data_hi = syms['__data_start'], syms['__data_end']
bss_hi = syms['__bss_end__']

mem_end = max(s['addr'] + s['size'] for s in secs if s['flags'] & 2)
image = bytearray(mem_end)
for s in secs:
    if s['flags'] & 2 and s['typ'] != 8:
        image[s['addr']:s['addr'] + s['size']] = e[s['off']:s['off'] + s['size']]

def seg(lo, hi):
    return bytes(image[lo:hi])

text = seg(text_lo, text_hi)
ro = seg(ro_lo, ro_hi)
data = seg(data_lo, data_hi)
bss = bss_hi - data_hi
assert text_lo == 0 and ro_lo % 0x1000 == 0 and data_lo % 0x1000 == 0
assert text_hi <= ro_lo and ro_hi <= data_lo

build_id = hashlib.sha1(text + ro + data).digest() + b'\0' * 12
name = b'practone\0'
hdr = bytearray(0x100)
hdr[0:4] = b'NSO0'
struct.pack_into('<I', hdr, 0xC, 0)
file_off = 0x100 + len(name)
offs = []
for blob, mem in ((text, text_lo), (ro, ro_lo), (data, data_lo)):
    offs.append((file_off, mem, len(blob)))
    file_off += len(blob)
struct.pack_into('<III', hdr, 0x10, *offs[0])
struct.pack_into('<I', hdr, 0x1C, 0x100)
struct.pack_into('<III', hdr, 0x20, *offs[1])
struct.pack_into('<I', hdr, 0x2C, len(name))
struct.pack_into('<III', hdr, 0x30, *offs[2])
struct.pack_into('<I', hdr, 0x3C, bss)
hdr[0x40:0x60] = build_id
struct.pack_into('<III', hdr, 0x60, len(text), len(ro), len(data))
def secrel(n):
    s = next((s for s in secs if s['name'] == n), None)
    return (s['addr'] - ro_lo, s['size']) if s else (0, 0)
struct.pack_into('<II', hdr, 0x88, 0, 0)
struct.pack_into('<II', hdr, 0x90, *secrel('.dynstr'))
struct.pack_into('<II', hdr, 0x98, *secrel('.dynsym'))
for i, blob in enumerate((text, ro, data)):
    hdr[0xA0 + i * 0x20:0xC0 + i * 0x20] = hashlib.sha256(blob).digest()
open(dst, 'wb').write(bytes(hdr) + name + text + ro + data)
