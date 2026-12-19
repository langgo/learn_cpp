fn main() {
    let first = f64::NAN;
    let second = std::hint::black_box(first);
    println!("equal={} unequal={}", first == second, first != second);
    println!("less={} greater={}", first < 0.0, first > 0.0);
    println!("is_nan={}", first.is_nan());
}
