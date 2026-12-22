# Blood 0.0.19 refuses a move after a closure borrow when a function value is near

`blood check` says `UseUninit: reading from an uninitialized or already-moved slot` at the
`take` call. Take the function field out of `E`, or the closure out of `go`, and it passes.

```blood
namespace bug
pub struct E { pub run: fn(mut E) -> () }
fn once(f: u64 -> u64) -> u64 { f(1) }
fn set(mut e: E) {}
fn take(mut e: E, move xs: Vec<u64>) {}
fn go(mut e: E) {
    let xs: Vec<u64> = []
    let n = once { r => xs.len() + r }
    take(mut e, move xs)
}
test "t" { let e = E { run: set }; go(mut e) }
```

Effect on Bleedhex: `Editor` holds no function values. Commands are numbers, and a generated
`match` runs them.
