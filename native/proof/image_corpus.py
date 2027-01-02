"""Makes the pictures of the image proof: every kind of file, turned, with profiles, cut off and damaged.
  python3 native/proof/image_corpus.py <folder>
The pictures are made up. JPEG and WebP come from Homebrew's mozjpeg and libwebp, HEIC and AVIF from the Mac's sips.
JPEG XL and CMYK come from `native/proof/image.cpp make <folder>`, which must run first."""
import os, random, struct, subprocess, sys, zlib
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

folder = Path(sys.argv[1])
work = folder / "work"
work.mkdir(parents=True, exist_ok=True)
profiles = Path("/System/Library/ColorSync/Profiles")


def pixel(x, y, w, h):
    noise = (x * 7919 ^ y * 104729) & 31
    if (x // 9 + y // 7) % 5 == 0:
        return (255 - noise, x * 3 & 255, 10, 255)
    if y > h * 2 // 3:
        return (x * 255 // w, x * 255 // w, x * 255 // w, x * 255 // w)
    return (x * 255 // w, y * 255 // h, 128 + noise, 255 if x < w // 2 else (y * 5 & 255))


def png(w, h, alpha):
    channels = 4 if alpha else 3
    rows = b"".join(b"\0" + b"".join(bytes(pixel(x, y, w, h)[:channels]) for x in range(w)) for y in range(h))
    chunk = lambda name, data: struct.pack(">I", len(data)) + name + data + struct.pack(">I", zlib.crc32(name + data))
    head = struct.pack(">IIBBBBB", w, h, 8, 6 if alpha else 2, 0, 0, 0)
    return b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", head) + chunk(b"IDAT", zlib.compress(rows)) + chunk(b"IEND", b"")


def ppm(w, h):
    return b"P6 %d %d 255\n" % (w, h) + b"".join(bytes(pixel(x, y, w, h)[:3]) for y in range(h) for x in range(w))


def run(*command):
    subprocess.run([str(c) for c in command], check=True, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE)


def segment(marker, data):
    return bytes([0xFF, marker]) + struct.pack(">H", len(data) + 2) + data


def with_segments(jpeg, *segments):
    return jpeg[:2] + b"".join(segments) + jpeg[2:]


def exif(order, orientation, kind=3, count=1, directories=1):
    e = "<" if order == b"II" else ">"
    out = order + struct.pack(e + "HI", 42, 8)
    for i in range(directories):
        last = i == directories - 1
        tag = 0x0112 if last else 0x010F
        out += struct.pack(e + "HHHIHH", 1, tag, kind, count, orientation, 0)
        out += struct.pack(e + "I", 0 if last else len(out) + 4)
    return b"Exif\0\0" + out


def icc(data, part=65519):
    parts = [data[i:i + part] for i in range(0, len(data), part)]
    return [segment(0xE2, b"ICC_PROFILE\0" + bytes([i + 1, len(parts)]) + p) for i, p in enumerate(parts)]


sizes = [(64, 48), (61, 37), (320, 240), (1, 1), (17, 200)]
for w, h in sizes:
    (work / f"{w}x{h}.ppm").write_bytes(ppm(w, h))
    (work / f"{w}x{h}.png").write_bytes(png(w, h, False))
    (work / f"{w}x{h}a.png").write_bytes(png(w, h, True))

jobs = []
for w, h in sizes:
    base = f"{w}x{h}"
    for name, flags in {
        "base": ["-baseline", "-quality", 80], "progressive": ["-progressive", "-quality", 85],
        "444": ["-quality", 97, "-sample", "1x1"], "422": ["-baseline", "-sample", "2x1"], "440": ["-sample", "1x2"],
        "gray": ["-grayscale"], "restart": ["-baseline", "-restart", 1], "low": ["-quality", 5], "rgb": ["-rgb"],
        "smooth": ["-smooth", 40], "arithmetic": ["-arithmetic"],
    }.items():
        jobs.append(["cjpeg", *flags, "-outfile", folder / f"{base}-{name}.jpg", work / f"{base}.ppm"])
    for alpha in ("", "a"):
        source = work / f"{base}{alpha}.png"
        jobs.append(["cwebp", "-quiet", "-q", 70, source, "-o", folder / f"{base}{alpha}-lossy.webp"])
        jobs.append(["cwebp", "-quiet", "-lossless", source, "-o", folder / f"{base}{alpha}-lossless.webp"])
        jobs.append(["cwebp", "-quiet", "-q", 40, "-alpha_q", 30, "-sharp_yuv", source, "-o", folder / f"{base}{alpha}-low.webp"])
    if w >= 16 and h >= 16:
        for alpha in ("", "a"):
            for kind in ("heic", "avif"):
                jobs.append(["sips", "-s", "format", kind, work / f"{base}{alpha}.png", "--out", folder / f"{base}{alpha}.{kind}"])
for name in ("Display P3", "AdobeRGB1998", "Generic RGB Profile", "ROMM RGB", "Generic Gray Profile"):
    for kind in ("heic", "avif"):
        jobs.append(["sips", "-m", profiles / f"{name}.icc", "-s", "format", kind, work / "64x48.png", "--out", folder / f"profile-{name.replace(' ', '')}.{kind}"])


jobs.append(["sips", "-m", profiles / "Generic Gray Profile.icc", "-s", "format", "heic", work / "64x48a.png", "--out", folder / "profile-gray-alpha.heic"])


def tried(job):
    try:
        run(*job)
    except subprocess.CalledProcessError as e:
        return f"{' '.join(map(str, job))}: {e.stderr.decode(errors='replace').strip()[:200]}"


with ThreadPoolExecutor(os.cpu_count()) as pool:
    for failed in filter(None, pool.map(tried, jobs)):
        print("image_corpus: not made:", failed, file=sys.stderr)

base = (folder / "64x48-base.jpg").read_bytes()
for order in (b"II", b"MM"):
    for orientation in range(0, 10):
        (folder / f"turn-{order.decode()}-{orientation}.jpg").write_bytes(
            with_segments((folder / "61x37-base.jpg").read_bytes(), segment(0xE1, exif(order, orientation))))
odd = {
    "exif-long": [segment(0xE1, exif(b"II", 6, kind=4))],
    "exif-two": [segment(0xE1, exif(b"MM", 6, count=2))],
    "exif-third-directory": [segment(0xE1, exif(b"MM", 6, directories=3))],
    "exif-cut": [segment(0xE1, exif(b"MM", 6)[:20])],
    "exif-empty": [segment(0xE1, b"Exif\0\0")],
    "exif-after-xmp": [segment(0xE1, b"http://ns.adobe.com/xap/1.0/\0<x/>"), segment(0xE1, exif(b"II", 6))],
    "exif-before-xmp": [segment(0xE1, exif(b"II", 8)), segment(0xE1, b"http://ns.adobe.com/xap/1.0/\0<x/>")],
    "comments": [segment(0xFE, b"Title: a picture"), segment(0xFE, b"no key"), segment(0xFE, b""), segment(0xFE, b"\xff\xfe\0x")],
    "icc-broken": icc(bytes(range(256)) * 2),
    "icc-short": icc(b"abc"),
    "icc-parts": icc((profiles / "Generic RGB Profile.icc").read_bytes(), 500),
}
for name in ("Display P3", "AdobeRGB1998", "Generic RGB Profile", "ROMM RGB", "sRGB Profile", "ITU-2020", "Generic Gray Profile", "Generic Lab Profile"):
    odd["icc-" + name.replace(" ", "")] = icc((profiles / f"{name}.icc").read_bytes())
for name, segments in odd.items():
    (folder / f"{name}.jpg").write_bytes(with_segments(base, *segments))
gray = (folder / "64x48-gray.jpg").read_bytes()
(folder / "gray-icc.jpg").write_bytes(with_segments(gray, *icc((profiles / "Generic Gray Gamma 2.2 Profile.icc").read_bytes())))
cmyk = folder / "cmyk.jpg"
if cmyk.exists():
    (folder / "cmyk-icc.jpg").write_bytes(with_segments(cmyk.read_bytes(), *icc((profiles / "Generic CMYK Profile.icc").read_bytes())))
for unit, x, y in ((0, 1, 1), (1, 300, 300), (1, 72, 96), (2, 118, 118), (2, 65535, 1), (3, 5, 5)):
    at = base.index(b"JFIF\0")
    (folder / f"dots-{unit}-{x}-{y}.jpg").write_bytes(base[:at + 7] + struct.pack(">BHH", unit, x, y) + base[at + 12:])

# Animated WebP: whole frames, small frames with an offset, blended or not, with alpha or not.
for name, frames, options in (
    ("whole", ["64x48-lossy", "64x48-lossless"], ["+50+0+0+0-b", "+50+0+0+0-b"]),
    ("alpha", ["64x48a-lossy", "64x48a-lossless"], ["+50+0+0+0+b", "+50+0+0+1-b"]),
    ("placed", ["61x37-lossy", "64x48-lossy"], ["+50+2+4+1+b", "+50+0+0+0+b"]),
    ("placed-alpha", ["61x37a-lossless", "64x48a-lossy"], ["+50+2+4+0-b", "+50+0+0+0+b"]),
    ("one", ["64x48a-lossless"], ["+50+0+0+0+b"]),
):
    command = ["webpmux"]
    for frame, option in zip(frames, options):
        command += ["-frame", folder / f"{frame}.webp", option]
    for background in ("255,255,255,255", "0,10,200,30") if name != "one" else ("128,1,2,3",):
        run(*command, "-loop", 0, "-bgcolor", background, "-o", folder / f"animated-{name}-{background[:3].strip(',')}.webp")
for name in ("Display P3", "Generic CMYK Profile"):
    for source in ("64x48a-lossy", "animated-whole-255"):
        run("webpmux", "-set", "icc", profiles / f"{name}.icc", folder / f"{source}.webp", "-o", folder / f"icc-{name[:7].strip()}-{source}.webp")

# Cut off and damaged, always the same way.
luck = random.Random(76)
for path in sorted(folder.iterdir()):
    if path.is_dir() or not path.name.startswith(("64x48", "61x37", "cmyk", "animated-alpha", "animated-placed-2", "profile-Display", "jxl-", "turn-II-6")):
        continue
    data = path.read_bytes()
    for percent in (3, 40, 80, 99):
        (folder / f"cut{percent}-{path.name}").write_bytes(data[:len(data) * percent // 100])
    for i in range(6):
        broken = bytearray(data)
        for _ in range(1 + i):
            at = luck.randrange(len(data) // 3 if i % 2 else len(data))
            broken[at] ^= 1 << luck.randrange(8)
        (folder / f"hurt{i}-{path.name}").write_bytes(broken)
