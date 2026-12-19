macro_rules! repeated { ($value:expr) => { $value + $value }; }
macro_rules! once { ($value:expr) => {{ let saved = $value; saved + saved }}; }
fn main() {
    let mut count = 0;
    let total = repeated!({ count += 1; count });
    println!("{total} {count}");
    let _ = repeated!(0);
    let other = once!(5);
    println!("{other}");
}
