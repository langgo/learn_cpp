fn main() {
    let sum = 0.1f64 + 0.2f64;
    let target = 0.3f64;
    println!("sum={sum:.17}");
    println!("target={target:.17}");
    println!("equal={}", sum == target);
}
