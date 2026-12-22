# hx2's keystroke tests as data

`keys.jsonl` holds one case per line: the starting text, selections and files,
then each run of keys with what hx2 (4738a4e) did. It was recorded while hx2's
own 177 tests ran and passed. Selections are `[anchor, head]` in characters.
`{1}`, `{2}` stand for temporary files. One test never sends keys through the
shared helper, so 176 tests appear here.

This folder derives from Helix and stays under MPL-2.0.

To record again, from a clone of hx2 at 4738a4e:

    git apply record.patch
    HELIX_RUNTIME=$PWD/runtime BX_RECORD=/tmp/raw.jsonl \
      cargo test --profile integration --features integration --test integration
    python3 convert.py /tmp/raw.jsonl > keys.jsonl
