fn main() {
    let value = 1u8;
    let distance = std::hint::black_box(7u32);
    println!("wrapping={}", value.wrapping_shl(distance));
    println!("ordinary={}", value << distance);
}
