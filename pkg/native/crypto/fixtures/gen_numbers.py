#!/usr/bin/env python3
"""Writes numbers.txt: expected results from Python's own integers and hashlib, not from the door."""
import hashlib, random, subprocess

r = random.Random(20)
P = int("C71CAEB9C6B1C9048E6C522F70F13F73980D40238E3E21C14934D037563D930F48198A0AA7C14058229493D22530F4DB"
        "FA336F6E0AC925139543AED44CCE7C3720FD51F69458705AC68CD4FE6B6B13ABDC9746512969328454F18FAF8C595F64"
        "2477FE96BB2A941D5BCD1D4AC8CC49880708FA9B378E3C4F3A9060BEE67CF9A4A4A695811051907E162753B56B0F6B41"
        "0DBA74D8A84B2A14B3144E0EF1284754FD17ED950D5965B4B9DD46582DB1178D169C6BC465B0D6FF9CA3928FEF5B9AE4"
        "E418FC15E83EBEA0F87FA9FF5EED70050DED2849F47BF959D956850CE929851F0D8115F635B105EE2E4E15D04B2454BF"
        "6F4FADF034B10403119CD8E3B92FCC5B", 16)


def raw(n, size=None):
    return n.to_bytes(size or max(1, (n.bit_length() + 7) // 8), "big").hex()


def line(kind, *parts):
    print(kind, *parts)


for i in range(12):  # power: base above and below the modulus, long powers
    m = r.getrandbits(2048) | 1 << 2047 | 1
    base = [r.getrandbits(2048) % m, m + r.getrandbits(1500), 0, 1, m, m - 1][i % 6]
    power = [r.getrandbits(2048), r.getrandbits(2600), 0, 1][i % 4]
    line("P", raw(base), raw(power), raw(m), raw(pow(base, power, m), 256))

for i in range(12):  # the numbers of ComputeCheck in core_cloud_password.cpp
    g, a, x, u, k = r.choice([3, 4, 5, 7]), *(r.getrandbits(n) for n in (2048, 256, 256, 256))
    B, g_x = r.randrange(1, P), pow(g, x, P)
    g_b = (B - k * g_x) % P
    line("S", *(raw(v) for v in (B, k, g_x, P, g_b, a, u, x, pow(g_b, a + u * x, P))))

for i in range(4):  # the public key without padding, both directions
    n = r.getrandbits(2048) | 1 << 2047 | 1
    data = r.randrange(n)
    line("R", raw(n), raw(65537), raw(data, 256), raw(pow(data, 65537, n), 256))

for i in range(6):
    pw, salt = r.randbytes(i * 7), r.randbytes(8 + i * 5)
    line("K1", pw.hex() or "-", salt.hex(), 4 + i * 100, hashlib.pbkdf2_hmac("sha1", pw, salt, 4 + i * 100, 256).hex())
    line("K5", pw.hex() or "-", salt.hex(), 1 + i * 99, hashlib.pbkdf2_hmac("sha512", pw, salt, 1 + i * 99, 256).hex())

salt = bytes(range(16))  # the two costs of DefaultPasscodeKdf in storage_file_utilities.cpp
line("Y", b"hunter2".hex(), salt.hex(), 65536, 8, 1, hashlib.scrypt(b"hunter2", salt=salt, n=65536, r=8, p=1, maxmem=192 << 20, dklen=256).hex())
for memory, time, lanes in ((65536, 4, 1), (1024, 3, 4)):  # by the `openssl` command, 4.1.1 when written
    options = ("pass:hunter2", f"hexsalt:{salt.hex()}", f"memcost:{memory}", f"iter:{time}", f"lanes:{lanes}", "threads:1")
    out = subprocess.run(["openssl", "kdf", "-keylen", "256", *(v for o in options for v in ("-kdfopt", o)), "ARGON2ID"], capture_output=True, text=True, check=True).stdout
    line("A", b"hunter2".hex(), salt.hex(), memory, time, lanes, "".join(c for c in out.lower() if c in "0123456789abcdef"))
