fn main() {
    let count = 6_i32;
    let reference = &count;
    let mut copied = *reference;
    copied += 2;
    println!("owner={} reference={} copied={}", count, reference, copied);
}
