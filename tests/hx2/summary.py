"""Group build/hx2-differences.txt by test, with one example each. usage: summary.py [filter]"""
import collections, re, sys
want = sys.argv[1] if len(sys.argv) > 1 else ""
groups = collections.OrderedDict()
for block in re.split(r"^(?=test::)", open("build/hx2-differences.txt").read(), flags=re.M)[1:]:
    name = block.split(" [")[0][6:]
    if want in name: groups.setdefault(name, []).append(block.rstrip())
for name, blocks in sorted(groups.items(), key=lambda g: -len(g[1])):
    print(f"{len(blocks):3} {blocks[0][6:700]}" if want else f"{len(blocks):3} {name}")
print(sum(map(len, groups.values())), "differences")
