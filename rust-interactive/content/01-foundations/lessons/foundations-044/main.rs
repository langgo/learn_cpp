fn main() {
    let a = 0b1100u8;
    let b = 0b1010u8;
    println!("and={} or={} xor={} not={}", a & b, a | b, a ^ b, !a);
    let eager = false & { println!("right evaluated"); true };
    println!("eager={eager}");
    println!("bool_xor={} equal_xor={}", true ^ false, true ^ true);
}
