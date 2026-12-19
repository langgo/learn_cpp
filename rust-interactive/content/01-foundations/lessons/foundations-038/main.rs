fn main() {
    let numerator = 1.0f64;
    let value = numerator / 0.0f64;
    println!("infinite={} nan={}", value.is_infinite(), value.is_nan());
}
