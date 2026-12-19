trait Clock {
    fn now(&self) -> u64;
}
struct DemoClock;
impl Clock for DemoClock {
    fn now(&self) -> u64 { 100 }
}
struct FixedClock(u64);
impl Clock for FixedClock {
    fn now(&self) -> u64 { self.0 }
}
fn is_expired<C: Clock>(clock: &C, deadline: u64) -> bool {
    clock.now() > deadline
}
fn main() {
    let demo = DemoClock;
    let fixed = FixedClock(150);
    println!("demo={} fixed={}", is_expired(&demo, 120), is_expired(&fixed, 120));
    assert!(is_expired(&FixedClock(150), 120));
    assert!(!is_expired(&FixedClock(100), 120));
    println!("assertions passed");
}
