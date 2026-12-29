#import "@preview/tablex:0.0.8": tablex
#set page(paper: "a4", margin: 2cm)
#show heading: it => text(fill: blue)[#it.body]

= A title <intro>

Some *bold* and _italic_ text, a link https://typst.app and `raw`. See @intro.

/* A block
   comment */
== Numbers
- one
- two
+ first
/ Term: what it means

#let area(w, h: 2) = {
  // the area
  let total = w * h
  if total > 10 { "big" } else { total }
}
#for i in range(3) [ Item #i has #area(i, h: 3). ]

$ sum_(i=0)^n i = (n (n + 1)) / 2 $

```rust
fn main() { println!("hi"); }
```
