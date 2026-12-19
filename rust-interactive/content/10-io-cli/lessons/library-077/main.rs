use std::time::Duration;

fn main() {
    let short = Duration::from_millis(150);
    let long = Duration::from_millis(200);
    println!("checked={:?}", short.checked_sub(long));
    println!("saturated_ms={}", short.saturating_sub(long).as_millis());
    println!("forward_ms={}", (long - short).as_millis());
}
