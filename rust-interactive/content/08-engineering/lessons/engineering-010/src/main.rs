#[cfg(feature = "verbose")]
fn mode() -> &'static str { "verbose" }
#[cfg(not(feature = "verbose"))]
fn mode() -> &'static str { "quiet" }
fn main() { println!("{}",mode()); }
