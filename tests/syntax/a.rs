//! A sample with the parts of Rust that need an external scanner.
use std::{collections::HashMap, fmt};

/* outer /* nested */ comment */
#[derive(Debug, Clone)]
pub struct Point<'a, T: Copy> { x: T, y: T, name: &'a str }

impl<'a, T: Copy + fmt::Display> fmt::Display for Point<'a, T> {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        write!(f, "{} ({}, {})", self.name, self.x, self.y)
    }
}

fn main() {
    let raw = r#"a "quoted" word"#;
    let mut seen: HashMap<&str, u32> = HashMap::new();
    for w in raw.split(' ').filter(|w| !w.is_empty()) { *seen.entry(w).or_default() += 1; }
    let n = match seen.len() { 0 => 1.5e3, 1..=3 => 2.0, _ => 'c' as u32 as f64 };
    println!("{n:?} {}", if n > 2.0 { "many" } else { "few" });
}
