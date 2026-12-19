macro_rules! inner {
    (3) => { "literal-token" };
    ($value:expr) => { "expression" };
}
macro_rules! forward { ($value:expr) => { inner!($value) }; }
fn main() {
    println!("direct={} forwarded={}", inner!(3), forward!(3));
}
