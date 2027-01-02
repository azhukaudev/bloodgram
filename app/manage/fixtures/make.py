"""Makes the pictures of this folder: `python3 make.py`, on a Mac, for `sips`.
place.jpg: 400 x 300 pixels, lying on its side, with a place in the sea in its EXIF.
huge.png: 20,000 x 20,000 pixels."""
import os, struct, subprocess, zlib

HERE = os.path.dirname(os.path.abspath(__file__))

def png(path, w, h, depth, color, row):
    def piece(kind, data): return struct.pack('>I', len(data)) + kind + data + struct.pack('>I', zlib.crc32(kind + data))
    pack = zlib.compressobj(9)
    data = b''.join(pack.compress(b'\0' + row(y)) for y in range(h)) + pack.flush()
    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + piece(b'IHDR', struct.pack('>IIBBBBB', w, h, depth, color, 0, 0, 0)) + piece(b'IDAT', data) + piece(b'IEND', b''))

def exif():
    """TIFF, big end first: the orientation 6, the maker, and 12 degrees 30' south, 21 degrees 15' west."""
    def entry(tag, kind, count, value): return struct.pack('>HHI', tag, kind, count) + value
    maker = b'Maker\0'
    at_maker = 8 + 2 + 3 * 12 + 4
    at_gps = at_maker + len(maker)
    at_south = at_gps + 2 + 4 * 12 + 4
    first = struct.pack('>H', 3) + entry(0x010F, 2, 6, struct.pack('>I', at_maker)) + entry(0x0112, 3, 1, struct.pack('>HH', 6, 0)) + entry(0x8825, 4, 1, struct.pack('>I', at_gps)) + bytes(4)
    gps = struct.pack('>H', 4) + entry(1, 2, 2, b'S\0\0\0') + entry(2, 5, 3, struct.pack('>I', at_south)) + entry(3, 2, 2, b'W\0\0\0') + entry(4, 5, 3, struct.pack('>I', at_south + 24)) + bytes(4)
    return b'Exif\0\0MM\0*' + struct.pack('>I', 8) + first + maker + gps + struct.pack('>6I', 12, 1, 30, 1, 0, 1) + struct.pack('>6I', 21, 1, 15, 1, 0, 1)

plain = os.path.join(HERE, 'plain.png')
jpeg = os.path.join(HERE, 'place.jpg')
png(plain, 400, 300, 8, 2, lambda y: b''.join(bytes((x * 255 // 399, y * 255 // 299, 140)) for x in range(400)))
subprocess.run(['sips', '-s', 'format', 'jpeg', plain, '--out', jpeg], check=True, stdout=subprocess.DEVNULL)
os.remove(plain)
data, tag = open(jpeg, 'rb').read(), exif()
# What `sips` has written as EXIF goes.
at = 2
while data[at + 1] in (0xE0, 0xE1): at += 2 + struct.unpack('>H', data[at + 2:at + 4])[0]
open(jpeg, 'wb').write(data[:2] + b'\xff\xe1' + struct.pack('>H', len(tag) + 2) + tag + data[at:])
png(os.path.join(HERE, 'huge.png'), 20000, 20000, 1, 0, lambda y: bytes(2500))
