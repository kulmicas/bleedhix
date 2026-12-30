
         ██      ██                      ██  ██      ██
         ██▄▄▄   ██   ▄▄▄▄    ▄▄▄▄    ▄▄▄██  ██▄▄▄   ▄▄  ▄▄  ▄▄
         ██▀ ██  ██  ██  ██  ██  ██  ██ ▀██  ██▀ ██  ██  ▀█▄▄█▀
         ██  ██  ██  ██▀▀▀▀  ██▀▀▀▀  ██  ██  ██  ██  ██   ▄██▄
         ███▄█▀  ██  ▀█▄▄█▀  ▀█▄▄█▀  ▀█▄███  ██  ██  ██  ██  ██
         ┃  ┃    ┃     ╵ ┃     ┃      ╵   ┃   ┃  ┃    ┃   ╵   ┃
         │  ╵    │       │     │          ╵   │  │    ╵       │
         │       ╵       ╵     │              ╵  │            ╵
         ╵                     ╵                 ╵

The most useful keys in bx, and what it adds to Helix. Change anything
in the shaded boxes and press `u` to undo. This page is never saved.

On a Mac, `Alt` is the Option key. If it types letters such as `ø`, set
your terminal to use Option as Alt.


# The best of Helix

## 1 Select by syntax
>  Select an argument, a call or a function without counting words.

`Alt-o`     grow to the syntax around the selection
`Alt-i`     shrink back
`Alt-n`     next piece on the same level, `Alt-p` the one before
`Alt-a`     every piece on the same level, each with its own cursor

Put the cursor on `scale` and press `Alt-o` three times.

```c
void draw(int id, float scale, bool lit);
```


## 2 Work by argument
>  After copying a call, go straight to the value you want to change.

`]a`        next argument, `[a` the one before
`mia`       select the argument under the cursor, `maa` with its comma
`Alt-)`     move the selected texts one place along

Put the cursor on `4`, press `Alt-a` to select every argument, then
`Alt-)`. The values move and the commas stay.

```c
draw(4, 1.0, true);
```


## 3 Select, then narrow it down
>  `/` searches the whole file. `s` searches only what you selected.

`s`         keep only what matches
`S`         split the selection on what matches
`Alt-s`     split it into lines
`_`         trim the space at both ends
`,`         back to one cursor

To move each line down one, put the cursor on `radius` and press `mi{`,
`Alt-s`, `_`, then `Alt-)`.

```c
typedef struct {
    vec3 pos;
    float radius;
    bool alive;
} Ball;
```


## 4 Line things up
>  `&` adds spaces until every cursor is in the same column.

`C`         add a cursor on the line below, `3C` adds three
`&`         align the cursors
`;`         shrink each selection to its cursor
`Alt-;`     put the cursor at the other end of the selection

Put the cursor on `x`, press `C` twice, then `f=`, `;` and `&`.

```c
x = 1;
width = 40;
is_open = true;
```


## 5 Jump between two places
>  When you edit two functions together, save both and switch by key.

`Ctrl-s`    save this place
`Ctrl-o`    go back through the saved places, `Ctrl-i` forward
`gw`        show two letters on every word, type them to go there
`g.`        go to your last change


## 6 Keep what you copied
>  `d` and `c` copy what they remove, which replaces your last copy.

`R`         replace the selection with your copy, and keep the copy
`Alt-d`     delete without copying, `Alt-c` change without copying

Select `good` and press `y`, then select each `bad` and press `R`.

```c
int good = 1, a = bad, b = bad;
```


## 7 Short ones

`x`         after `v` and moving, selects whole lines at both ends
`i` `a`     write at the start or the end, whichever way you selected
`zz`        put the cursor's line in the middle of the screen
`|`         run the selection through a program, such as `sort`
`Alt-.`     repeat the last `f` or `t`
`]g`        next change since the last commit, `:diffget` takes it back


# What Bleedhix adds

## 8 Terminals in panes
>  Keep a build running beside the code and move there by key.

`Space v`   open a terminal on the right, `Space t` below
`Alt-hjkl`  move between panes, terminals included
`Ctrl-\`    stop typing and move through the output as in a file
`gf`        there, on an error such as `main.c:40`, open that line
`i`         type in the terminal again


## 9 Math in Markdown
>  bx draws formulas in the text. Type `:set math true` to see this one.

$$
f'(x) = \lim_{h \to 0} \frac{f(x+h) - f(x)}{h}
$$

A formula shows its source while the cursor is in it. Stay a moment, or
change it, and the result is drawn below until you leave. Commands
complete after a `\`, and what is wrong is underlined. `]d` goes to the
next mistake.

The selection keys work on the parts of a formula.

`Tab`       while typing, leave these braces and enter the next
`Alt-o`     grow: symbol, term, fraction, side, whole formula
`mia`       what is inside the braces, `mif` the whole formula
`Space h`   select every use of this symbol, then `c` renames it

Typst files show their formulas the same way.

This needs a terminal that shows pictures, such as Ghostty.


## 10 Files that other programs change
>  bx reloads an open file when a formatter, git or an agent edits it.

`u` takes their change back. If you have unsaved edits, bx keeps them
and tells you that the file changed.


`:bc` closes this page and `:guide` opens it again.
