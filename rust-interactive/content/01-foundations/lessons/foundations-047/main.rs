fn main() {
    let fraction = -3.9f64;
    let large = 300.0f64;
    let missing = f64::NAN;
    println!("truncated={}", fraction as i32);
    println!("saturated={} nan={}", large as u8, missing as i32);

    println!("rounded={} {}", (-12.75_f64).round() as i16, 12.5_f64.round() as i16);
}
