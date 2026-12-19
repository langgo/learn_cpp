fn main() {
    let value = f64::NAN;
    let order = value.partial_cmp(&value);
    println!("comparison={order:?}");
    match order {
        Some(std::cmp::Ordering::Equal) => println!("equal"),
        Some(_) => println!("ordered, different"),
        None => println!("unordered"),
    }
    let left = (0.0_f64, f64::NAN);
    let right = (1.0_f64, f64::NAN);
    println!("tuple={:?}", left.partial_cmp(&right));
}
