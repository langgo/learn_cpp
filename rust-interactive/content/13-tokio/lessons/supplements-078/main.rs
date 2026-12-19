use std::time::Duration;
use tokio::time::{self, MissedTickBehavior};
#[tokio::main(flavor = "current_thread")]
async fn main() {
    time::pause();
    let start = time::Instant::now();
    let period = Duration::from_millis(50);
    let mut burst = time::interval_at(start, period);
    let mut skip = time::interval_at(start, period);
    skip.set_missed_tick_behavior(MissedTickBehavior::Skip);
    let mut delay = time::interval_at(start, period);
    delay.set_missed_tick_behavior(MissedTickBehavior::Delay);
    let b0 = burst.tick().await;
    let s0 = skip.tick().await;
    let d0 = delay.tick().await;
    assert_eq!(b0, start); assert_eq!(s0, start); assert_eq!(d0, start);
    time::advance(Duration::from_millis(120)).await;
    let b1 = burst.tick().await;
    let s1 = skip.tick().await;
    let d1 = delay.tick().await;
    let b2 = burst.tick().await;
    let s2 = skip.tick().await;
    let d2 = delay.tick().await;
    assert_eq!(b1, start + period); assert_eq!(s1, start + period); assert_eq!(d1, start + period);
    assert_eq!(b2, start + period * 2);
    println!("first_at_start=true burst_second_grid={}", b2.duration_since(start).as_millis());
    println!("skip_second_after_missed={} delay_second_after_missed={}", s2 >= start + period * 3, d2 >= start + period * 3);
    println!("delay_later_than_skip={}", d2 > s2);
    println!("observed_skip_ms={} observed_delay_ms={}", s2.duration_since(start).as_millis(), d2.duration_since(start).as_millis());
}
