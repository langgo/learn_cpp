const DEFAULT_LIMIT: usize = if cfg!(unix) { 2 } else { 3 };
fn label() -> &'static str {
    match cfg!(unix) { true => "unix", false => "other" }
}
fn main() {
    let limit = if cfg!(unix) { DEFAULT_LIMIT + 1 } else { DEFAULT_LIMIT };
    println!("label={}", label());
    println!("limit={limit}");
    println!("enabled={}", cfg!(unix));
}
