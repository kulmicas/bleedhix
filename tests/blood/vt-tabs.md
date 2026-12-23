# Blood's vt package puts two tabs in the wrong place

Blood 0.0.19, package `vt`, a 20x4 terminal. tmux and libghostty-vt agree with each other.

```blood
let t = vt.Terminal.new(4, 20)
t.feed_str("\x1b[3g\x1b[?1049h\x1b[H\tX")   // 1
t.feed_str("\x1b[1;20HA\tB")                // 2, in a fresh terminal
```

1. Tab stops cleared on the main screen are still there on the alternate one: `X` lands in column 9,
   where tmux puts it in the last column.
2. A tab after a character in the last column forgets that the line is full: `B` replaces `A`, where
   tmux keeps `A` and starts the next line with `B`.

What it means here: nothing for vim, htop and a build log, which come out the same as in tmux.
The fix belongs in the package. Check again when Blood is updated.
