macro_rules! local { () => {{ let count = 1; count }}; }
macro_rules! increment { ($name:ident) => { $name += 1 }; }
fn main() {
    let mut count = 8;
    let inside = local!();
    increment!(count);
    println!("{inside} {count}");
}
