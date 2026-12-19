use std::time::{Duration, Instant};

fn main() {
    let start = Instant::now();
    let later = start.checked_add(Duration::from_millis(25)).expect("small offset");
    println!("forward_ms={}", later.duration_since(start).as_millis());
    println!("reverse_missing={}", start.checked_duration_since(later).is_none());
    println!("measured_nonnegative={}", start.elapsed() >= Duration::ZERO);
}
