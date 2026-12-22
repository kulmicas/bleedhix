"""Turn a BX_RECORD file into keys.jsonl: temp paths become {1}, {2}; repeats are dropped."""
import json, re, sys
seen, out = set(), []
for line in open(sys.argv[1]):
    names = {}
    def name(m):
        return names.setdefault(m.group(0).removeprefix("/private"), "{%d}" % (len(names) + 1))
    line = re.sub(r"/Users/[^\"\\ <>]*/hx2/(foo\.\w+)", r"\1", line)
    line = re.sub(r"(?:/private)?/var/folders/[^\"\\ <>]*?/T/(\w+\.js)", r"\1", line)
    line = re.sub(r"(?:/private)?/var/folders/[^\"\\ <>]*?/\.tmp\w+(?:\.\w+)?", name, line)
    case = json.loads(line)
    key = json.dumps(case, sort_keys=True)
    if key not in seen:
        seen.add(key); out.append(case)
out.sort(key=lambda c: c["test"])
for c in out: print(json.dumps(c, ensure_ascii=False))
