fn main() {
    let dividend = -7.5f64;
    let remainder = dividend % 2.0f64;
    let zero = dividend % 0.0f64;
    println!("remainder={remainder} zero_nan={}", zero.is_nan());
}
