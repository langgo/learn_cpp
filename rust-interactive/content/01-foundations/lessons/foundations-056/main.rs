fn main() {
    let dividend = std::hint::black_box(12i32);
    let divisor = std::hint::black_box(3i32);
    println!("quotient={}", dividend / divisor);
    println!("remainder={}", dividend % divisor);
}
