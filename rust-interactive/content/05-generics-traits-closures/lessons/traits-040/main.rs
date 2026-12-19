fn reflexive<T: Eq>(value: T) -> bool {
    value == value
}
fn main() {
    println!("integer={}", reflexive(9_u32));
    let nan = f64::NAN;
    println!("nan_self_equal={}", nan == nan);
}
