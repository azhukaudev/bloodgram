"""Turns lines of {"id", "tex"} into the records the maths proof reads: tex_records.py <jsonl> <out>."""
import json
import sys

with open(sys.argv[2], "wb") as out:
    for line in open(sys.argv[1], encoding="utf-8"):
        case = json.loads(line)
        data = case["tex"].encode("utf-16-le", "surrogatepass")
        out.write(b"@ %s\n%d\n%s\n" % (case["id"].encode(), len(data), data))
