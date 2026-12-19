fn main() {
    let original = 12_i32;
    let mut copied = original;
    copied += 3;
    println!("original={} copied={}", original, copied);
}
