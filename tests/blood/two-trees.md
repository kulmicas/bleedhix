# Blood's tree-sitter grammar gives one text two trees

Grammar: anomalyco/tree-sitter-blood 5386830, tree-sitter's own C library, no Bleedhix code.

```blood
fn f() {
    let r = g() catch { R { .. } => { e.fail("x"); return true } }
    a.b(2)
}
```

Delete the `2` and let tree-sitter reuse the old tree: `e.fail` is a `path` of two segments. Parse
the same new text from nothing: `e.fail` is a `member_expr`. 92 of 445 single-character edits to
these four lines do this. Both rules match `a.b`, the grammar says so to neither, and which one
wins depends on what was parsed before. None of the 16 other languages does it.

What it means here: colours could change while typing, and `A-o` can stop at a different node. The
colour query now gives both trees the same look, and `random edits` in `src/syntax_tests.blood`
checks that. The fix belongs in the grammar, a `prec.dynamic` on one of the two rules; it needs
the tree-sitter generator, so it is not patched here.
