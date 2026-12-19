fn main() {
    let value = 250u8;
    let increment = 10u8;
    let result = value.wrapping_add(increment);
    println!("wrapped={result} saturated={}", value.saturating_add(increment));
    let wrapped = value.overflowing_add(increment);
    println!("overflowing={} overflowed={}", wrapped.0, wrapped.1);
}
