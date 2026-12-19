struct Config {
    retries: u32,
    enabled: bool,
}

fn main() {
    let base = Config { retries: 2, enabled: true };
    let next = Config { retries: 5, ..base };
    println!("{} {}", next.retries, next.enabled);
}
